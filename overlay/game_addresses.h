#pragma once

#include <windows.h>

#include <cstddef>
#include <cstdint>

// Module-relative addresses for the updated x64 Steam build of th06nc.
inline constexpr uint32_t kSupportedGameTimestamp = 0x6B1910DB;
inline constexpr size_t kSupportedGameImageSize = 0xFCB000;

// Values here are RVAs, never preferred-base virtual addresses.
enum class GameAddress : uintptr_t {
    BulletManagerUpdate = 0x7DF10,       // Captures the active bullet-manager pointer.
    BulletGrazeDistanceCombine = 0x7E83B,// addss dx^2+dy^2; maxss selects square graze.
    CollisionTest = 0x866D0,             // Player-versus-bullet/laser collision test.
    LaserCollisionTest = 0x86910,        // Rotated laser-versus-player collision test.
    StageDrawHigh = 0x6F200,             // Upper stage-background draw layer.
    StageDrawLow = 0x6F380,              // Lower stage-background draw layer.
    ActionInputUpdate = 0x9A50,         // Builds the per-frame logical action bitfield.
    KeyboardActionMerge = 0x95A0,       // Receives keyboard actions, then merges controller input.
    KeyboardUpdate = 0xE7B20,            // Central 256-key polling/update routine.
    EnemyTimelineUpdate = 0x7FED0,       // Advances/dispatches the active ECL timeline.
    EnemyLocalTimerStore = 0x81DC1,     // Stores enemy-local age after its native increment.
    FinalSpellRage = 0x99CE0,            // QED 495 native phase-selection callback.
    GameUpdate = 0x75CD0,               // Main in-game update callback; owns Pause/state transitions.
    PlayerInitialize = 0x767C0,         // Final common player/resource initialization.
    PlayerUpdate = 0x846D0,              // Per-frame player update.
    HudDraw = 0x7AAD0,                   // Draws the native in-game HUD.
    AsciiPrintf = 0x5780,                // Queues formatted native ASCII text.
    AutoBombInputCheck = 0x848A0,        // Native Bomb input-edge check; auto-Bomb diverts here.
    AutoBombInputContinue = 0x848A6,     // Continuation after the overwritten input load.
    DeathBombBranch = 0x848BE,           // Native deathbomb path after the X-key edge checks.
    StageBgmLoadCall = 0x7721A,          // Loads the selected stage/Boss BGM during initialization.
    BgmLoad = 0x5DAD0,                   // Opens the named BGM and starts streaming playback.
    KeepBgm = 0xC455BF,                  // Native retry flag that preserves the active BGM stream.
    StageBackgroundPracticeCheck = 0x76FBF, // Gates the native background pre-advance call.
    StageBackgroundSpecialPracticeCheck = 0x770CF, // Gates the native Stage 6/Extra eff06/eff07 setup.
    SpellPracticeGuiCheck = 0x78E50,    // Enters the native spell-practice GUI initialization path.
    StageTitlePracticeCheck = 0x791C3,   // Native spell-practice check that skips the stage title.
    PlayerEntryPracticeCheck = 0x84348,  // Selects state 0/timer 0 instead of the 120-frame entry clear.
    PlayerDieStoreBullet = 0x86884,      // Bullet collision writes player state DIE (2).
    BombDecrement = 0x8490C,             // dec cl before CurrentBombs is stored.
    PowerLossFirstStore = 0x84A46,       // First death-path CurrentPower store.
    PowerLossClampStore = 0x84A55,       // Optional minimum-power store after death.
    PowerLossSecondStore = 0x84AD6,      // Alternate death-path CurrentPower store.
    LivesGameOverBranch = 0x84BDF,       // jg skips the game-over flag when lives remain.
    LivesDecrement = 0x84C00,            // dec al before CurrentLives is stored.

    SpellAttemptAfterIncrement = 0x8D94E,// Branch after the native normal-play attempt increment.
    SpellAttemptContinuation = 0x8AF37,  // Common continuation after the attempt update.
    SpellCaptureStore = 0x8DAC3,         // Native normal-play captured-count store.
    SpellCaptureContinuation = 0x8DACC,  // Continuation after the captured-count store.
    SpellListRateRead = 0x366C2,         // Reads the native attempt count in the spell list.
    SpellListRateReadContinuation = 0x366C7,
    SpellListRateFormatCall = 0x367AB,   // Formats the spell-list capture rate.
    SpellResultRateRead = 0x55B94,       // Reads the native attempt count on the result screen.
    SpellResultRateReadContinuation = 0x55B9C,
    SpellResultRateDrawCall = 0x55BD9,   // Draws the result-screen capture rate.

    PracticeStageSelectorCall = 0x309A5, // CALL used by the native Practice stage menu.
    PracticeStageSelector = 0x31CB0,     // Native up/down stage selector routine.
    PracticeConfirmTransitionCall = 0x30C25, // Enters the native two-step confirmation screen.
    PracticeMenuTransition = 0x324A0,    // Native menu transition used outside enhanced Practice.
    PracticeStageScoreDrawCall = 0x397E9, // Draws the upper-right STAGE/high-score rows.
    ReplayWrite = 0x1F880,              // Serializes a complete native .rpy buffer to disk.
    ResultInitialize = 0x56960,         // Initializes result/replay-save menu assets and state.
    MenuStartFade = 0x58C60,             // Starts the 30-frame transition into gameplay.
    MenuFlushSounds = 0x5AB30,           // Flushes queued menu sounds before gameplay.
    MenuStopBgm = 0x5DEE0,             // Fades the title BGM on gameplay entry.
    BgmAudioState = 0x48DFC0,          // Audio state passed to the BGM loader.
    GameplayInputCurrent = 0xC15C88,   // Action bits after replay/active game processing.
    MenuDifficulty = 0xC159D4,         // Difficulty selected before gameplay initialization.
    MenuCharacter = 0xC159D8,
    MenuShotType = 0xC159DC,
    MenuQueueSound = 0x5ABF0,            // Queues a native menu sound by id.

    CurrentCharacter = 0x48F310,         // 0 = Reimu, 1 = Marisa.
    CurrentShotType = 0x48F311,          // 0 = A, 1 = B.
    CurrentStage = 0x48F314,             // Zero-based on init entry, one-based during gameplay.
    CurrentPower = 0x48F318,             // Current power, stored as a 16-bit value.
    MissCount = 0x48F2F0,                // Misses accumulated in the current run.
    BombUseCount = 0x48F2F4,             // Bombs used in the current run.
    ReplayModeFlag = 0x48F31A,           // Set to 1 when native replay playback starts.
    PracticeModeFlag = 0x48F344,         // Nonzero while a native Practice run is active.
    NativeSpellPracticeFlag = 0x48F345,  // Nonzero only for the game's own spell practice.
    CurrentSpellId = 0x48F348,           // Native spell-practice target ID.
    CurrentPointItems = 0x48F34A,        // Current point items, stored as a 16-bit value.
    CurrentDifficulty = 0x48F350,        // Active difficulty index; Extra is 4.
    InfiniteLivesModeFlag = 0x48F354,    // Nonzero in the game's native infinite-lives mode.
    CurrentRenderScore = 0x48F320,       //
    CurrentScore = 0x48F328,             // Current score, stored as a 64-bit value.
    CurrentGraze = 0x48F35C,             // Current graze, stored as a 32-bit value.
    CurrentLives = 0x48F37C,             // Current lives byte.
    CurrentBombs = 0x48F37D,             // Current bombs byte.
    PlayerObject = 0x594840,             // Static player object base.
    PlayerPosition = 0x59BF70,           // Current player stage position, two floats.
    PlayerHitboxRadius = 0x59BF8C,       // Current player collision radius, float.
    CurrentPlayerState = 0x59C0D8,       // Player state byte: normal 0, entry 1, DIE 2, respawn 3.
    KeyboardState = 0x6C646C,            // Raw 256-byte keyboard state.
    KeyboardMetadata = 0x6C8570,         // Cached valid/modifier keyboard fields.
    MenuInputRepeat = 0xC15B28,          // Nonzero on the native held-direction repeat frame.
    MenuInputCurrent = 0xC15B40,         // Current menu action bitfield.
    MenuInputPrevious = 0xC15B44,        // Previous menu action bitfield.
    TimelineFrame = 0xD5365C,            // Current ECL timeline frame.
    LoadedEclFile = 0xC15D00,            // Pointer to the writable loaded ecldataN buffer.
    MenuSoundState = 0x48DB80,           // Native menu sound queue/state object.
    MenuSoundPendingFlag = 0x48DB88,     // Pending sound transition flag.
    MenuSoundSpecialFlag = 0x48DB9C,     // Selects the alternate sound transition path.
    BgmHandle = 0x48DB8C,                // Active BGM audio handle, or -1.
    ReplayPath = 0x48F37F,               // Native replay path selected by the replay menu.
    AsciiManager = 0x47F5A0,              // Native ASCII renderer object (not a pointer).
    AsciiIntegerFormat = 0x39E78C,        // Native "%d" format string.

    InitialLivesBackup = 0x48E1E4,       // Value later restored into CurrentLives.
    InitialBombsBackup = 0x48E1E5,       // Value later restored into CurrentBombs.
    SpellMetadataCount = 0xF788FC,       // Number of 0x28-byte native SpellMeta records.
    SpellMetadataTable = 0xF793E0,       // Pointer to the native SpellMeta array.
    MenuExitFlag = 0x48E00D,             // Cleared when leaving the menu for gameplay.

    GameTimerFrequency = 0xF78308,       // Source value used by the FPS limiter.
    GameTimerPeriod = 0xF78310,          // Effective FPS limiter period.
    CurrentGameState = 0x48E19C,         // Supervisor state currently being updated.
    NextGameState = 0x48E1A0,            // Requested supervisor state transition.
    PausedFlag = 0x48F340,               // Native gameplay pause flag.
    GameOverFlag = 0x48F341,             // Native game-over transition flag.

    IsInSpellCard           = 0xD53670,
    IsInSpellPracticeMode   = 0x48F345,
    SpellCardInfo           = 0xC16890,
    SpellCardId             = 0xD53678,

};

// Fields inside the native main-menu object passed at +0x309A5.
enum class PracticeMenuField : ptrdiff_t {
    SelectedStage = 0x28,                // Zero-based stage selected by the menu.
    TransitionFrame = 0x9DB8,            // Native menu fade/transition frame.
    State = 0x174C4,                     // Native main-menu state; 0x16 is stage select.
};

// Fields in runtime game objects rather than module-relative globals.
enum class GameObjectField : ptrdiff_t {
    PlayerPosition = 0x7730,              // Player stage position, two floats.
    PlayerCollisionRadius = 0x774C,       // Collision context's player radius, float.
};

constexpr uintptr_t GameRva(GameAddress address) noexcept
{
    return static_cast<uintptr_t>(address);
}

constexpr ptrdiff_t GameField(PracticeMenuField field) noexcept
{
    return static_cast<ptrdiff_t>(field);
}

constexpr ptrdiff_t GameField(GameObjectField field) noexcept
{
    return static_cast<ptrdiff_t>(field);
}

std::byte* GameModuleBase() noexcept;
size_t GameModuleImageSize() noexcept;
bool IsGameAddressRangeValid(GameAddress address, size_t size) noexcept;

template <typename T = void>
T* ResolveGameAddress(GameAddress address) noexcept
{
    std::byte* base = GameModuleBase();
    return base ? reinterpret_cast<T*>(base + GameRva(address)) : nullptr;
}
