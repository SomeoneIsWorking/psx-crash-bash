#pragma once

#include "guest_address_range.h"

#include <cstdint>

namespace crashbash::guest {

// SCUS_945.70 guest addresses; the executable identity is authenticated before they are used.
inline constexpr GuestAddressRange kVSync{0x800320ECu, 0x800320F0u};

inline constexpr std::uint32_t kGameMain = 0x8002718Cu;
inline constexpr std::uint32_t kApplicationMain = 0x80010158u;
inline constexpr std::uint32_t kCdFileRead = 0x80027790u;
inline constexpr std::uint32_t kCdLicenseStartup = 0x8002D4F4u;
inline constexpr std::uint32_t kDisplayFrame = 0x800272ACu;
inline constexpr std::uint32_t kGpuTimeoutArm = 0x8003126Cu;
inline constexpr std::uint32_t kGpuTimeoutCheck = 0x800312A0u;
inline constexpr std::uint32_t kGpuTransfer = 0x8003165Cu;
// The GPU driver's ClearOTagR body (reached through ClearOTagR 0x8002F254's driver table): the OTC DMA.
inline constexpr std::uint32_t kGpuClearTable = 0x80030220u;
inline constexpr std::uint32_t kGteInitialization = 0x80033494u;
inline constexpr std::uint32_t kCdDriveReady = 0x800349ACu;
inline constexpr std::uint32_t kCdInitHandshake = 0x80034B8Cu;
inline constexpr std::uint32_t kCdSearchFile = 0x80034C6Cu;
inline constexpr std::uint32_t kCdSync = 0x8003E6B0u;
inline constexpr std::uint32_t kCdCommand = 0x8003EBF8u;
inline constexpr std::uint32_t kMemoryCardStartup = 0x800486DCu;

// The two ordering tables DisplayFrame alternates between (pointer at 0x8005B68C): 0x1000 buckets of one
// word, cleared by ClearOTagR so each bucket links to the one below it, and walked from the last bucket
// down. The packet pool cursor of the table in use is at +0x4008.
inline constexpr std::uint32_t kOrderingTablePointer = 0x8005B68Cu;
inline constexpr std::uint32_t kOrderingTableA = 0x8005B790u;
inline constexpr std::uint32_t kOrderingTableB = 0x8005F79Cu;
inline constexpr std::uint32_t kOrderingTableBuckets = 0x1000u;
inline constexpr std::uint32_t kOrderingTablePoolCursor = 0x4008u;
// DrawOTag walks the table from its last bucket.
inline constexpr std::uint32_t kOrderingTableWalkHead = (kOrderingTableBuckets - 1u) * 4u;

// FUN_80028F28(scroller, owner): scrolls a texture strip with two DR_MOVEs linked at the last bucket's head, in the
// update (the Polar Push aurora).
inline constexpr std::uint32_t kTextureScroll = 0x80028F28u;

// The ordering-table bucket the current draw slice links from.
inline constexpr std::uint32_t kDrawOtBase = 0x800569D8u;

// Model draw: FUN_80019A60(frame code, model data, flags, component), reached from the standard
// (0x80019F1C) and alternate (0x8001DD50) object draw callbacks.
inline constexpr std::uint32_t kModelDraw = 0x80019A60u;
// Its draw_verts, which projects a mesh's strips and links their triangles, and bbox_visible, whether a mesh's box is
// in the picture.
inline constexpr std::uint32_t kDrawVertices = 0x800193A8u;
inline constexpr std::uint32_t kBoxVisible = 0x8001AF2Cu;
// RenderState: the picture's right column (halfword), what a draw adds to its depth before it takes a slot (halfword)
// and the draw context in use; the context of the game world.
inline constexpr std::uint32_t kRenderStateClipRight = 0x800569B4u;
inline constexpr std::uint32_t kRenderStateDepthBias = 0x800569DCu;
inline constexpr std::uint32_t kRenderStateContext = 0x800569E0u;
inline constexpr std::uint32_t kMainCamera = 0x80051640u;
// A component's flag (+0x00): placed on the screen, not in the world.
inline constexpr std::uint32_t kComponentScreenSpace = 0x10000000u;

// A render component (0x80019A60's a3) is 0xA8 bytes, chained through +0x5C. It begins a new life
// when one of these copies the template 0x8005A830 into it; they are the template's only copiers.
inline constexpr std::uint32_t kRenderComponentBytes = 0xA8u;
inline constexpr std::uint32_t kRenderComponentNext = 0x5Cu;
// Pool allocators (entity, count) / (head, tail, count): take the first v0 components of this pool.
inline constexpr std::uint32_t kRenderComponentPool = 0x80058ACCu;
inline constexpr std::uint32_t kEntityComponentAlloc = 0x80018F3Cu;
inline constexpr std::uint32_t kListComponentAlloc = 0x8001D48Cu;
// (entity, count, buffer): fills `count` consecutive components of the caller's buffer.
inline constexpr std::uint32_t kBufferComponentInit = 0x8001D3B0u;
// (descriptor): fills descriptor+0x18 consecutive components at descriptor+0x1C; the first
// allocates that array, the second reuses it.
inline constexpr std::uint32_t kPlacedComponentAlloc = 0x8001D6B4u;
inline constexpr std::uint32_t kPlacedComponentInit = 0x8001E0A8u;
inline constexpr std::uint32_t kPlacedComponentCount = 0x18u;
inline constexpr std::uint32_t kPlacedComponentArray = 0x1Cu;
// FreeExtension(extension): gives back an object's extension, an engine component or its own components among them,
// for the next AllocExtension to lay out as something else. Its byte size is 8 bytes before it, over two flag bits.
inline constexpr std::uint32_t kFreeExtension = 0x80023404u;
// It leaves any other address alone: the heap's bounds are these two words.
inline constexpr std::uint32_t kExtensionHeapFirst = 0x8005A7B8u;
inline constexpr std::uint32_t kExtensionHeapEnd = 0x8005A7BCu;
inline constexpr std::uint32_t kExtensionSizeBefore = 8u;
inline constexpr std::uint32_t kExtensionSize = ~3u;
// Animation node creators for node types 0, 3 and 5: pop a node off this list; its component is at +8.
inline constexpr std::uint32_t kAnimationNodeFreeList = 0x80058B70u;
inline constexpr std::uint32_t kAnimationNodeComponent = 8u;
inline constexpr std::uint32_t kAnimationNodeCreateType0 = 0x80021A1Cu;
inline constexpr std::uint32_t kAnimationNodeCreateType3 = 0x80021798u;
inline constexpr std::uint32_t kAnimationNodeCreateType5 = 0x8002128Cu;
// BOOT: 0x8007EB68 initialises the static component 0x8009AD94; 0x8009440C re-initialises its scratch
// component 0x800A0C74 for each entry it draws.
inline constexpr std::uint32_t kBootStaticComponentInit = 0x8007EB68u;
inline constexpr std::uint32_t kBootStaticComponent = 0x8009AD94u;
inline constexpr std::uint32_t kBootScratchComponent = 0x800A0C74u;
// Render component draw callbacks (+0x54), the component in a0: text (FUN_8001A82C, the string at +0x6C placed by the
// position), panel (FUN_8001A6D4 over its +0x6C record) and quad (the shaded quad 0x8001A0D8 over it), each under the
// component's transform unless flag 0x10000000 is set.
inline constexpr std::uint32_t kTextComponentDraw = 0x8001C448u;
inline constexpr std::uint32_t kPanelComponentDraw = 0x8001C690u;
inline constexpr std::uint32_t kQuadComponentDraw = 0x8001C7FCu;

// FUN_8001ACC0(component): the matrix 0x80056A44 a root component's children draw by (entity draws, animation trees).
inline constexpr std::uint32_t kRootTransform = 0x8001ACC0u;

// Load queue pacing pump: one queue step per call. Retail pending counter 0x80012FFC is zero exactly
// when the three words below are zero; the swap path 0x8001E610 loops the pump while it is nonzero.
inline constexpr std::uint32_t kLoadPump = 0x8001231Cu;
inline constexpr std::uint32_t kLoadCooldownWord = 0x80050628u;
inline constexpr std::uint32_t kLoadReadActiveWord = 0x8005062Cu;
inline constexpr std::uint32_t kLoadQueueHeadWord = 0x80050634u;

// BOOT logo controller; on completion it requests kBootLogoHandoffState with kBootLogoHandoffFlags.
inline constexpr std::uint32_t kBootLogoUpdate = 0x8008E5BCu;
inline constexpr std::uint32_t kSceneTransitionRequest = 0x8001E588u;
inline constexpr std::uint32_t kBootLogoHandoffState = 0x800A00DCu;
inline constexpr std::uint32_t kBootLogoHandoffFlags = 0x00000012u;

inline constexpr std::uint32_t kInitialProcessState = 0x8004E0B8u;
inline constexpr std::uint32_t kCurrentProcessState = 0x8005B648u;
inline constexpr std::uint32_t kInitialStateEnter = 0x80010410u;
inline constexpr std::uint32_t kInitialStateUpdate = 0x80010394u;
inline constexpr std::uint32_t kInitialStatePresent = 0x80010278u;

// Pointer to the shell's root scene {enter, update, present} (+0/+4/+8), arena at +0x10. Written once
// at 0x800101CC with BOOT's load address; it is not a mode selector (see kSceneTransition).
inline constexpr std::uint32_t kAppModeVtable = 0x8004E0DCu;

// The mode-selecting scene record {current, target, previous, flags}: 0x8001E610 reads it,
// 0x8001E588 writes target (+4) and flags (+0xC). The clock is {value, step, age, flags}.
inline constexpr std::uint32_t kSceneTransition = 0x8009F658u;
inline constexpr std::uint32_t kSceneTransitionClock = 0x8009F644u;
// A scene is {enter, update, present, arena}; a scene record is {current, target, previous, flags}.
inline constexpr std::uint32_t kSceneTransitionEnterSlot = 0u;
inline constexpr std::uint32_t kSceneTransitionUpdateSlot = 4u;
inline constexpr std::uint32_t kSceneTransitionPresentSlot = 8u;
inline constexpr std::uint32_t kSceneCurrentSlot = 0u;
inline constexpr std::uint32_t kSceneTargetSlot = 4u;
inline constexpr std::uint32_t kScenePreviousSlot = 8u;
inline constexpr std::uint32_t kSceneFlagsSlot = 12u;
inline constexpr std::uint32_t kSceneClockAgeSlot = 8u;

// BOOT's mode scene {enter 0x80092CAC, update 0x80092EDC, present 0x80092E94}: its update runs the pause
// dispatcher FUN_8007F314 first. The dispatcher's state word is 0x8005A624; bit 0 is "pause page open".
inline constexpr std::uint32_t kModeScene = 0x8009F720u;
inline constexpr std::uint32_t kPauseFlags = 0x8005A624u;
inline constexpr std::uint32_t kPauseOpenBit = 0x1u;
// UpdatePause's page bits: none of them is the menu's rows, where Start resumes; a page goes back with Triangle.
inline constexpr std::uint32_t kPausePageBits = 0x023F8FE4u;
// The rules, before a game and from the pause menu, in panels: PauseRecIndex counts them from 0.
inline constexpr std::uint32_t kPauseRulesBit = 0x40u;
inline constexpr std::uint32_t kRulesPanel = 0x8009BD14u;

// process_interrupt(control, screen): puts a screen over the current one. SELECT GAME TYPE's OPTIONS calls it with the
// menu record below and OptionsScreen of the titles overlay.
inline constexpr std::uint32_t kProcessInterrupt = 0x8001E838u;
inline constexpr std::uint32_t kTitlesOptionsScreen = 0x800B9510u;
// BOOT UpdatePause, the pause dispatcher, and the chosen row; the bit it sets when OPTIONS is taken.
inline constexpr std::uint32_t kUpdatePause = 0x8007F314u;
inline constexpr std::uint32_t kPauseChoice = 0x8009AEECu;
inline constexpr std::uint32_t kPauseOptionsBit = 0x100u;
// Frames without a button, after which the titles start the demo.
inline constexpr std::uint32_t kJoypadIdleCount = 0x80051604u;

// GameOptions, saved with the game: music and effects in percent, stereo, a vibration byte for each pad.
inline constexpr std::uint32_t kOptionMusic = 0x8005A604u;
inline constexpr std::uint32_t kOptionEffects = kOptionMusic + 4u;
inline constexpr std::uint32_t kOptionStereo = kOptionMusic + 8u;
inline constexpr std::uint32_t kSoundSetStereo = 0x800222BCu;
inline constexpr std::uint32_t kSoundSetMono = 0x800222DCu;

// Nonzero in the credits, which fade the effects by lowering their option and put it back.
inline constexpr std::uint32_t kCreditsActive = 0x80098714u;

// Second scene record for the menu world, run by 0x8001E610 from FUN_80092EDC. Current is the active
// menu screen struct (SELECT GAME TYPE is 0x800B8E28).
inline constexpr std::uint32_t kMenuSceneTransition = 0x8009F8A4u;

// FUN_80018B08(viewport, context): makes `context` the current draw context (0x800569E0), derives its view
// (FUN_80014540) and links the viewport's draw environment (decomp gfx_set_viewport).
inline constexpr std::uint32_t kSelectDrawContext = 0x80018B08u;
// BOOT DrawLevelHud [0x800798A4, LevelRequirementMet): the match HUD after the game scene, through eng_render(engine)
// (the countdown, the big scores, each player's portrait) and eng_render_subs(engine) (the HUD engines of slot 5).
inline constexpr std::uint32_t kDrawLevelHud = 0x800798A4u;
inline constexpr std::uint32_t kDrawLevelHudEnd = 0x8007A164u;
inline constexpr std::uint32_t kEngineRender = 0x8001C298u;
inline constexpr std::uint32_t kEngineRenderSubs = 0x8001C2C0u;
// RenderState.modelDp: the depth cue model draws fade by.
inline constexpr std::uint32_t kRenderStateModelDepthCue = 0x800569ACu;

// BOOT level load (decomp levelload.c): its stage word, and LoadingProcess's render, which draws the LOADING card.
inline constexpr std::uint32_t kLevelLoadStage = 0x800A0158u;
inline constexpr std::uint32_t kRenderLoadingScreen = 0x8009421Cu;
// FUN_80014540(context): the view of `context` from its translation, eye, H and angles; called from 0x80018B08 and
// FUN_8002AEE0.
inline constexpr std::uint32_t kDeriveView = 0x80014540u;

// The level the game loads next (decomp NextGameMode) once a level is left with kExitToNextMode.
inline constexpr std::uint32_t kNextGameMode = 0x8009E5DCu;
// Six-byte arena records: level type FUN_800793e8 switches on (0x104 Crate Crush, 0x106..0x10E arena
// families), per-family slot, the game's arena id.
inline constexpr std::uint32_t kArenaTable = 0x8004DDD0u;
inline constexpr std::uint32_t kArenaRecordBytes = 6u;
inline constexpr std::uint32_t kArenaCount = 45u;
// The record of the level being played (GameInfo +0x34), and the level types, by the overlay each one's ArenaDef names.
inline constexpr std::uint32_t kGameMode = 0x8005A648u;
inline constexpr std::uint16_t kLevelTitles = 0x101u;
inline constexpr std::uint16_t kLevelMedieval = 0x103u;  // spin
inline constexpr std::uint16_t kLevelTanks = 0x106u;     // tank
inline constexpr std::uint16_t kLevelPogo = 0x107u;      // pogo
inline constexpr std::uint16_t kLevelCrashball = 0x108u; // arkenoid
inline constexpr std::uint16_t kLevelRace = 0x10Au;      // race

// SELECT BATTLE TYPE: MENU LevelSelectUpdate.
inline constexpr std::uint32_t kSelectBattleTypeUpdate = 0x800B7458u;

inline constexpr std::uint32_t kDisplayFieldsPerFrame = 0x8004E0E0u;
inline constexpr std::uint32_t kVblankCounter = 0x8006D8DCu;
inline constexpr std::uint32_t kCdReadActive = 0x800637B4u;
inline constexpr std::uint32_t kCdBaseLba = 0x800637B8u;
inline constexpr std::uint32_t kCdLicenseState = 0x80067894u;
inline constexpr std::uint32_t kDiscExecutableLba = 0x00000017u;
inline constexpr std::uint32_t kDiscExecutableSize = 0x00069800u;
inline constexpr std::uint32_t kDiscSystemCnfLba = 0x000000EAu;
inline constexpr std::uint32_t kDiscSystemCnfSize = 0x00000045u;
inline constexpr std::uint32_t kDiscDataLba = 0x000000ECu;
inline constexpr std::uint32_t kDiscDataSize = 0x045D4000u;
inline constexpr std::uint32_t kDiscTrackSectors = 0x000127FEu;

// The save file in memory (decomp main/card.c): a one-block card file, its four slots at +0x200 and summed,
// kCardSaveRest at +0x860 written and read with it and otherwise unused. A slot is empty while its first word is 0.
inline constexpr std::uint32_t kCardStatus = 0x800655C0u;
inline constexpr std::uint32_t kCardSlots = 0x800657C8u;
inline constexpr std::uint32_t kCardSlotBytes = 0x194u;
inline constexpr std::uint32_t kCardSaveRest = 0x80065E28u;
inline constexpr std::uint32_t kCardClearSlots = 0x8002D294u;
// CardStatus bits.
inline constexpr std::uint32_t kCardPresent = 0x2u;
inline constexpr std::uint32_t kCardDamaged = 0x8u;
inline constexpr std::uint32_t kCardHasSaves = 0x10u;
inline constexpr std::uint32_t kCardChecking = 0x40u;

// BOOT's save and load screens (decomp engine/gameflow.c). A Text is a string, a Table the pointer that shows one.
inline constexpr std::uint32_t kCountSavedWins = 0x8008F248u; // (1) opens the cups the saves' trophies unlock
inline constexpr std::uint32_t kUpdateCupMenu = 0x8008F554u;
inline constexpr std::uint32_t kUpdateCardPrompt = 0x80090A10u;
inline constexpr std::uint32_t kUpdateSaveMenu = 0x80090E20u;
inline constexpr std::uint32_t kUpdateCardSlots = 0x8009196Cu;
inline constexpr std::uint32_t kShowCardSlots = 0x80091E58u;
inline constexpr std::uint32_t kShowCardSlotStats = 0x80090564u;
inline constexpr std::uint32_t kInitSaveMenu = 0x80091F54u;
inline constexpr std::uint32_t kInitCardPromptMenu = 0x8009201Cu;
inline constexpr std::uint32_t kGotoProcess = 0x80092AF4u;
inline constexpr std::uint32_t kCardSlotIndex = 0x8009F3B8u;
inline constexpr std::uint32_t kSaveMenuState = 0x8009F640u;
inline constexpr std::uint32_t kNoSavedGamesTable = 0x8009EFD4u;
inline constexpr std::uint32_t kTextCupLocked = 0x800AE4B4u;
inline constexpr std::uint32_t kTextSavesDamaged = 0x800AE6ECu;
inline constexpr std::uint32_t kTextNoSavedGames = 0x800AE760u;
// MENU: UnlockCardLevels(1) opens the battle levels the saves' trophies unlock.
inline constexpr std::uint32_t kUnlockCardLevels = 0x800B6C04u;
inline constexpr std::uint32_t kTextLevelLocked = 0x800B3608u;

// SELECT GAME TYPE (decomp titles.c): its page, the row chosen, the frames its hint stays, and its nine PlaceRecs.
inline constexpr std::uint32_t kMainMenuInit = 0x800B5614u;
inline constexpr std::uint32_t kMainMenuUpdate = 0x800B3CA8u;
inline constexpr std::uint32_t kMainMenuPlaces = 0x800B8518u;
inline constexpr std::uint32_t kMainMenuCursor = 0x800B95F0u;
inline constexpr std::uint32_t kMainMenuHintTimer = 0x800B9624u;
// "PRESS TO CHECK MEMORY CARD FOR SAVED GAME", 44 bytes, emptied by save_words.
inline constexpr std::uint32_t kTextCheckCardForSave = 0x800B36C8u;
// The pause menu's "CONTINUE", in the resident image.
inline constexpr std::uint32_t kTextContinue = 0x8004C910u;
// PlaceEngineSlot(slot, PlaceRecs); PlaySfx(sound, 0, 0, volume, pitch, 0); music_request(-1) ends the music.
inline constexpr std::uint32_t kPlaceEngineSlot = 0x80095BECu;
inline constexpr std::uint32_t kPlaySfx = 0x80022660u;
inline constexpr std::uint32_t kMusicRequest = 0x8002C284u;
// The process that loads the level GameInfo names, and its enter.
inline constexpr std::uint32_t kLevelLoadProcess = 0x800A00DCu;
inline constexpr std::uint32_t kInitLevelLoad = 0x800936C4u;
// The five warp rooms among the levels.
inline constexpr std::uint16_t kFirstWarpRoom = 0x21u;
inline constexpr std::uint16_t kLastWarpRoom = 0x25u;

// The game's state (decomp GameState at GameInfo 0x8005A614): who plays, and how the level being played is left.
inline constexpr std::uint32_t kGameInfo = 0x8005A614u;
inline constexpr std::uint32_t kGameExitDelay = kGameInfo + 0x24u;  // halfword
inline constexpr std::uint32_t kGamePlayers = kGameInfo + 0x26u;    // byte
inline constexpr std::uint32_t kGameExitFlags = kGameInfo + 0x30u;  // halfword
inline constexpr std::uint32_t kGameLevelFlags = kGameInfo + 0x32u; // halfword
inline constexpr std::uint32_t kGameHeroChoice = kGameInfo + 0x4Cu; // a byte for each player, as the next two
inline constexpr std::uint32_t kGameTeammateChoice = kGameInfo + 0x54u;
inline constexpr std::uint32_t kGameHeroCpu = kGameInfo + 0x5Cu;
inline constexpr std::uint32_t kGameDemo = kGameInfo + 0x68u;
inline constexpr std::uint32_t kGameTeams = kGameInfo + 0x6Cu;
inline constexpr std::uint32_t kGameCredits = kGameInfo + 0x74u; // byte: the end credits run
inline constexpr std::uint16_t kExitRequested = 0x8000u;
inline constexpr std::uint16_t kExitToReplay = 0x0200u;
inline constexpr std::uint16_t kExitToNextMode = 0x0008u;
// A name for each level.
inline constexpr std::uint32_t kLevelNames = 0x8004DCBCu;
inline constexpr std::uint32_t kPadPressed = 0x80051380u; // the first pad's newly pressed buttons

// The placed panels: EnginePool's engines, each with its position and a run of subengines.
inline constexpr std::uint32_t kEnginePool = 0x800A0E78u;
inline constexpr std::uint32_t kEngineBytes = 0x9Cu;
inline constexpr std::uint32_t kEngineX = 0x10u;
inline constexpr std::uint32_t kEngineY = 0x14u;
inline constexpr std::uint32_t kEngineSubs = 0x6Cu;
inline constexpr std::uint32_t kSubBytes = 0xA8u;
inline constexpr std::uint32_t kSubTextColours = 0x70u;
inline constexpr std::uint32_t kSubTextFont = 0x78u;
// The records a panel is placed from (PlaceRec), and the save list's: a slot, the cursor, the rest of the screen.
inline constexpr std::uint32_t kPlaceBytes = 0x24u;
inline constexpr std::uint32_t kPlaceY = 0x6u;
inline constexpr std::uint32_t kPlaceBottom = 0xAu;
inline constexpr std::uint32_t kCardSlotPanel = 0x8009F298u;
inline constexpr std::uint32_t kSaveScreenPanel = 0x8009EF64u;
inline constexpr std::uint32_t kCardSlotsPanel = 0x8009F008u;
inline constexpr std::uint32_t kDrawSysText = 0x800243A0u;
inline constexpr std::uint32_t kFontPage = 0x8005B2B4u;
// The letters' model (sysfont_dbase, an obj_dbase) and its textures (obj_texture).
inline constexpr std::uint32_t kSysFontModel = 0x8005B63Cu;
inline constexpr std::uint32_t kModelTextureCount = 0x10u;
inline constexpr std::uint32_t kModelTextures = 0x18u;
inline constexpr std::uint32_t kTextureBytes = 0x38u;
inline constexpr std::uint32_t kTextureWidth = 0x8u;
inline constexpr std::uint32_t kTextureHeight = 0xAu;
inline constexpr std::uint32_t kTexturePage = 0x24u;
inline constexpr std::uint32_t kTextureClut = 0x26u;
inline constexpr std::uint32_t kTextureCorner = 0x28u; // u, v

} // namespace crashbash::guest
