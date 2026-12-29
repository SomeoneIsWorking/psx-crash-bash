#pragma once

#include "debug/dev_pause.h"
#include "debug/dev_warp.h"
#include "execution/guest_execution.h"
#include "frame/draw_replay.h"
#include "frame/frame_cut.h"
#include "game_runtime.h"
#include "gameplay/polar_push_contact.h"
#include "render/component_incarnation.h"
#include "render/hud_anchor.h"
#include "save/adventure_autosave.h"
#include "ui/prompt_icons.h"

class Core;

namespace crashbash {

// Everything one Core owns outside guest RAM, created with its Game.
class Session final : public psx::game::TitleSessionState {
public:
  explicit Session(Core &core) : execution(core) {}

  runtime::GuestExecution execution;
  // Developer requests the control channel arms and the frame driver applies.
  debug::DevWarp devWarp;
  debug::DevPause devPause;
  polar::ContactCensus polarContactCensus;
  // The render components' incarnations, which pair a component's samples across in-betweens.
  render::ComponentIncarnations componentIncarnations;
  FrameCut frameCut;
  render::HudAnchor hudAnchor;
  save::AdventureAutosave autosave;
  ui::PromptIcons promptIcons;
  DrawReplay drawReplay{componentIncarnations};
};

// The session of the Game `core` belongs to; aborts when it has none.
Session &session(Core &core);

} // namespace crashbash
