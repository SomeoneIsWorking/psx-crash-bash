#include "runtime/runtime.h"

#include "boot/boot_logo_skip.h"
#include "boot/boot_object_callbacks.h"
#include "boot/boot_prefix.h"
#include "boot/memory_card_startup.h"
#include "core.h"
#include "crashbash_menu_skin.h"
#include "crt0_boot.h"
#include "disc/cd_file_read.h"
#include "disc/cd_license_startup.h"
#include "disc/cd_startup.h"
#include "disc/loading_card_skip.h"
#include "execution/boot_image_identity.h"
#include "execution/guest_execution.h"
#include "execution/image_content_identity.h"
#include "frame/display_frame.h"
#include "frame/frame_driver.h"
#include "frame/gpu_timeout.h"
#include "game.h"
#include "gameplay/polar_push_contact.h"
#include "guest_packet_pool_windows.h"
#include "image_identity.h"
#include "input/controls.h"
#include "psx_exe_image.h"
#include "render/component_incarnation.h"
#include "render/component_motion.h"
#include "render/context_motion.h"
#include "render/hud_anchor.h"
#include "render/mesh_cull.h"
#include "render/ordering_table_slots.h"
#include "render/texture_scroll_motion.h"
#include "render/world_depth.h"
#include "runtime/session.h"
#include "save/save_screens.h"
#include "title/guest.h"
#include "ui/game_options.h"
#include "ui/options_menu.h"

#include <lucent/content.h>
#include <lucent/log.h>
#include <stdexcept>
#include <string>

namespace crashbash {
namespace {

constexpr psx::game::Crt0Image kCrt0{.entry = identity::kEntry};

// Packet pool bounds published by the renderer setup (0x800274FC, 0x800276C4): {base, end} per parity.
constexpr psx::gpu::GuestPacketPoolWindows kPacketPool{
    .representation = psx::gpu::GuestPacketPoolWindows::Representation::LiveBaseEndPointers,
    .basePointer = {0x8005F790u, 0x8006379Cu},
    .endPointer = {0x8005F794u, 0x800637A0u},
};

// The stock libcd command, sync and file search; reads go through the title's own CdFileRead owner.
constexpr psx::cd::StockLibcd::Entries kLibcd{
    .command = guest::kCdCommand,
    .sync = guest::kCdSync,
    .searchFile = guest::kCdSearchFile,
};

} // namespace

Runtime::Runtime() : libcd_(kLibcd, {}, 0), vsync_({.entry = guest::kVSync.begin}) {}

psx::cpu::PsxExeLoadResult Runtime::admitExecutable(Core &core, std::span<const std::uint8_t> bytes) {
  if (&core.runtime != this) {
    return {std::nullopt, {}, "Crash Bash executable admission requires this title's Core"};
  }
  runtime::GuestExecution &execution = session(core).execution;
  // The host authenticated these bytes against the catalog identity before the session admitted them.
  auto result = psx::cpu::loadPsxExeImage(core, bytes, "crashbash-usa-resident");
  if (result) {
    // The header text size includes BSS and heap tail; only the pre-BSS interval is code.
    runtime::retireAuthenticatedImagesForWrite(core, result.image.physicalText);
    if (!result.identity || !core.imageCatalog().deactivate(*result.identity)) {
      throw std::logic_error("Crash Bash resident loader lost its freshly published image");
    }
    const auto digest = lucent::content::sha256(std::as_bytes(bytes));
    const auto image =
        core.imageCatalog().activate("crashbash-usa-resident-code", kResidentCodeRange, imageContentIdentity(digest));
    result.identity = image;
    execution.bindAuthenticatedImage(runtime::GuestImage::Resident, image, kResidentCodeRange);
  }
  return result;
}

void Runtime::startProgram(Core &core) {
  psx::game::Crt0Boot{kCrt0}.run(core);
  lucent::info("boot", "executing finite Crash Bash boot prefix; native FrameDriver owns repetition");
  runBootPrefix(core);
}

void Runtime::registerOverrides(Game &game) {
  libcd_.bind(game);
  vsync_.bind(game);
  Core &core = game.core;
  registerCdFileReadOverride(core);
  registerLoadPumpDrainOverride(core);
  registerCdLicenseStartupOverride(core);
  registerCdStartupOverride(core);
  registerMemoryCardStartupOverride(core);
  registerGpuTimeoutOverrides(core);
  registerDisplayFrameOverride(core);
  registerBootObjectCallbackOverrides(core);
  registerBootLogoSkipOverride(core);
  polar::registerPolarPushContactOverride(core);
  render::registerDrawnComponentNotes(core);
  registerLoadingCardSkipOverride(core);
  render::registerContextViewNotes(core);
  render::registerComponentIncarnationOwners(core);
  render::registerTextureScrollNotes(core);
  render::registerHudAnchorOverrides(core);
  render::registerMeshCullOverride(core);
  render::installWorldDepth(core);
  render::nameOrderingTables(core);
  save::registerSaveScreenOverrides(core);
  save::AdventureAutosave::registerOverrides(core);
  ui::registerOptionsMenuOverrides(core);
}

std::unique_ptr<psx::game::TitleSessionState> Runtime::createSession(Game &game) {
  return std::make_unique<Session>(game.core);
}

std::unique_ptr<psx::game::FrameDriver> Runtime::createFrameDriver(Game &game) {
  return std::make_unique<FrameDriver>(game);
}

std::optional<psx::gpu::PacketPoolExtent> Runtime::packetPool(Core &core) const {
  return kPacketPool.extent(core);
}

psx::present::ReplayFrame *Runtime::replayFrame(Core &core) {
  return &session(core).drawReplay.frame();
}

bool Runtime::sealedFrameIsCut(Core &core) const {
  return session(core).frameCut.isCut();
}

bool Runtime::quickSaveReady(Core &core) const {
  return core.game->frameDriverAs<FrameDriver>().atRest(core);
}

const psx::ui::MenuSkin *Runtime::menuSkin() const {
  return &crashbash_menu::skin;
}

std::span<const psx::game::TitleIntSetting> Runtime::titleIntSettings() const {
  return ui::gameOptionSettings();
}

bool Runtime::keyboardPlaysAlone() const {
  return ui::keyboardPlaysAlone();
}

psx::input::KeyLayout Runtime::keyLayout() const {
  return input::keyLayout();
}

psx::input::TouchLayout Runtime::touchLayout() const {
  return input::touchLayout();
}

std::uint32_t Runtime::touchButtonsShown(Core &core) const {
  return input::touchButtonsShown(core);
}

psx::input::EscapeStep Runtime::escapeStep(Core &core) const {
  return input::escapeStep(core);
}

bool Runtime::skippable(Core &core) const {
  return input::skippable(core);
}

std::span<const psx::present::OutlineFont> Runtime::outlineFonts(Core &core) const {
  return session(core).promptIcons.fonts(core);
}

const psx::present::OutlineGlyphs *Runtime::outlineGlyphs(Core &core) const {
  return &session(core).promptIcons;
}

const psx::present::GuestWidescreenProjection *Runtime::guestWidescreenProjection() const {
  return &aspectPolicy_;
}

psx::state::NativeStatePort *Runtime::nativeState(Core &core) const {
  return &session(core).execution.statePort();
}

void Runtime::reportRun(Core &core) const {
  runtime::reportGuestCallTurnCap(core);
}

} // namespace crashbash
