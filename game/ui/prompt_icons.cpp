#include "ui/prompt_icons.h"

#include "core.h"
#include "host_input.h"
#include "input/controls.h"
#include "save/guest_text.h"
#include "title/guest.h"

#include <algorithm>

namespace crashbash::ui {
namespace {

using namespace psx::input;

// The system font's button pictures: SysFontLookUp's for the letters FCh to FFh, in both sizes of letters, and the two
// shoulder buttons of the how-to-play pages, whose pictures fill the left 36 texels. The games read the two buttons of
// a side as one, so the picture of either stands for the action of the side.
struct ButtonTexture {
  std::uint32_t number;
  std::uint16_t button;
  std::uint16_t width; // the picture's own, where it is less than the texture's
};
constexpr std::array kButtons{
    ButtonTexture{0x66u, kButtonCross, 0u},
    ButtonTexture{0x62u, kButtonCircle, 0u},
    ButtonTexture{0x65u, kButtonTriangle, 0u},
    ButtonTexture{0x64u, kButtonSquare, 0u},
    ButtonTexture{0x67u, input::kLeftSide, 36u},
    ButtonTexture{0x68u, input::kRightSide, 36u},
};

bool inRam(std::uint32_t address) {
  return address >= 0x80000000u && address < 0x80200000u && (address & 3u) == 0u;
}

constexpr std::array kHubWords{
    save::Rewording{0x800B3618u,
                    "YOU ALREADY HAVE A TROPHY\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS X BUTTON TO START",
                    "YOU ALREADY HAVE A TROPHY\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS \374 BUTTON TO START"},
    save::Rewording{0x800B3670u,
                    "YOU ALREADY HAVE A GEM\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS X BUTTON TO START",
                    "YOU ALREADY HAVE A GEM\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS \374 BUTTON TO START"},
    save::Rewording{0x800B36C4u,
                    "YOU ALREADY HAVE A CRYSTAL\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS X BUTTON TO START",
                    "YOU ALREADY HAVE A CRYSTAL\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS \374 BUTTON TO START"},
    save::Rewording{0x800B371Cu,
                    "YOU ALREADY HAVE ARELIC\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS X BUTTON TO START",
                    "YOU ALREADY HAVE ARELIC\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS \374 BUTTON TO START"},
    save::Rewording{0x800B3770u,
                    "YOU ALREADY HAVE A PLATINUM RELIC\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS X BUTTON TO START",
                    "YOU ALREADY HAVE A PLATINUM RELIC\nARE YOU SURE YOU WANT TO PLAY AGAIN\nPRESS \374 BUTTON TO "
                    "START"},
};
static_assert(save::rewordingsFit(kHubWords));

} // namespace

void PromptIcons::add(std::uint32_t texture, std::uint16_t button, std::uint16_t pictureWidth) {
  psx::gpu::TexPage page = psx::gpu::decodeTexPage(core_->mem_r16(texture + guest::kTexturePage));
  page.blend = 0;
  const std::uint16_t width = core_->mem_r16(texture + guest::kTextureWidth);
  const std::uint16_t height = core_->mem_r16(texture + guest::kTextureHeight);
  if (page.depth == psx::gpu::TexDepth::Direct15 || width == 0u || height == 0u || width > 256u || height > 256u) {
    return;
  }
  const auto at = std::ranges::find_if(fonts_, [&page](const psx::present::OutlineFont &font) {
    return font.page.x == page.x && font.page.y == page.y && font.page.depth == page.depth;
  });
  const auto font = static_cast<std::size_t>(at - fonts_.begin());
  if (font == glyphs_.size()) {
    return;
  }
  if (at == fonts_.end()) {
    fonts_.push_back({.page = page, .textFace = "FiraSans-Regular.ttf", .symbolFace = "FiraSans-Regular.ttf"});
  }
  const std::uint32_t texel = core_->mem_r16(texture + guest::kTextureCorner) |
                              std::uint32_t{core_->mem_r16(texture + guest::kTextureClut)} << 16;
  icons_.push_back({.texel = texel, .font = static_cast<std::uint8_t>(font)});
  glyphs_[font].push_back({.u = static_cast<std::uint8_t>(texel),
                           .v = static_cast<std::uint8_t>(texel >> 8),
                           .width = pictureWidth != 0u ? pictureWidth : width,
                           .height = height,
                           .face = psx::present::OutlineFace::Prompt,
                           .button = button,
                           .padArt = true});
}

std::span<const psx::present::OutlineFont> PromptIcons::fonts(Core &core) {
  core_ = &core;
  icons_.clear();
  fonts_.clear();
  for (std::vector<psx::present::OutlineGlyph> &glyphs : glyphs_) {
    glyphs.clear();
  }
  const std::uint32_t model = core.mem_r32(guest::kSysFontModel);
  if (!inRam(model)) {
    return {};
  }
  const std::uint32_t textures = core.mem_r32(model + guest::kModelTextures);
  if (!inRam(textures)) {
    return {};
  }
  for (const ButtonTexture &button : kButtons) {
    if (button.number < core.mem_r32(model + guest::kModelTextureCount)) {
      add(textures + button.number * guest::kTextureBytes, button.button, button.width);
    }
  }
  for (std::size_t font = 0; font < fonts_.size(); ++font) {
    fonts_[font].glyphs = glyphs_[font];
  }
  return fonts_;
}

// texture_draw draws a picture as a textured quad (GP0 2Ch), texture_draw_3d as a shaded one (3Ch); the first texel is
// the third word of either.
std::optional<std::uint8_t> PromptIcons::glyphFont(std::uint32_t packet) const {
  if (core_ == nullptr || (core_->mem_r8(packet + 7u) & 0xECu) != 0x2Cu) {
    return std::nullopt;
  }
  const auto at = std::ranges::find(icons_, core_->mem_r32(packet + 12u), &Icon::texel);
  return at == icons_.end() ? std::nullopt : std::optional(at->font);
}

void rewordHub(Core &core) {
  save::rewordTexts(core, kHubWords);
}

} // namespace crashbash::ui
