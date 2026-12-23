#include "global.h"
#include "event_data.h"
#include "string_util.h"
#include "move.h"
#include "menu_helpers.h"
#include "menu.h"
#include "palette.h"
#include "bg.h"
#include "constants/battle_move_effects.h"
#include "constants/battle.h"
#include "frontier_util.h"
#include "battle_frontier.h"
#include "constants/characters.h"
#include "constants/battle_frontier.h"
#include "constants/battle_factory.h"
#include "constants/silicon_factory.h"
#include "constants/silicon_swap_screen.h"
#include "silicon_swap_screen.h"
#include "silicon_battle_frontier.h"
#include "silicon_frontier_accessors.h"
#include "silicon_factory.h"

static void SiliconSwap_VBlankCB(void);
static void SiliconSwap_MainCB(void);
static bool8 SiliconSwap_InitalizeBackgrounds(void);
static bool8 AllocZeroedTilemapBuffers(void);
static void HandleAndShowBgs(void);
static void SetScheduleBgs(enum SiliconSwapBackgrounds backgroundId);
static bool8 AreTilesOrTilemapEmpty(enum SiliconSwapBackgrounds backgroundId);
static void LoadGraphics(void);
static void LoadSiliconSwapPalettes(void);
static void PlaySoundStartFadeQuitApp(u8 taskId);
static void Task_WaitFadeAndExitGracefully(u8 taskId);
void SiliconSwap_FadescreenAndExitGracefully(void);
static void SiliconSwap_FreeStructs(void);
static void SiliconSwap_FreeResources(void);
static void SiliconSwap_FreeBackgrounds(void);
void Task_SiliconSwap_Init(u8 taskId);
static bool8 SiliconSwap_AllocateStructs(void);
void SiliconSwap_SetupCallback(void);
static void SiliconSwap_InitializeBackgroundsAndLoadBackgroundGraphics(void);
static void SiliconSwap_CreateHandleTask(void);
static void SiliconSwap_ResetAllSpriteIds(void);
static void SiliconSwap_SaveSpriteId(enum SiliconSwapSpriteIds spriteId, u32 id);
static u32 SiliconSwap_GetSpriteId(enum SiliconSwapSpriteIds spriteId);
static void SiliconSwap_InitWindows(void);
static void SiliconSwap_InitMsgboxWindow(void);
static void Task_HandleInput(u8 taskId);
static void DisplayHelpBar(enum SiliconSwapWindows windowId);
static void SiliconSwap_PrintHelpBarText(enum SiliconSwapWindows windowId);
static void SiliconSwap_MoveCursor(s32 direction);

struct SiliconSwapState *sSiliconSwapState = NULL;
static u8 *sBgTilemapBuffer[BG_SILICONSWAP_COUNT] = {NULL};

static const u8 conventionMonIconCoordinates[NUM_BATTLE_SIDES][3][MAX_FRONTIER_PARTY_SIZE][AXIS_COUNT] = 
{
    [B_SIDE_PLAYER] =
    {
        [SILICON_FRONTIER_CHALLENGE_TYPE_SINGLE] =
        {
            [0]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [1]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [2]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
        },
        [SILICON_FRONTIER_CHALLENGE_TYPE_DOUBLE] =
        {
            [0]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [1]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [2]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [3]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
        },
    }
    [B_SIDE_OPPONENT] =
    {
        [SILICON_FRONTIER_CHALLENGE_TYPE_SINGLE] =
        {
            [0]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [1]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [2]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
        },
        [SILICON_FRONTIER_CHALLENGE_TYPE_DOUBLE] =
        {
            [0]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [1]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [2]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
            [3]  = {[AXIS_X] = 0,  [AXIS_Y] = 0},
        },
    }
};

static const struct BgTemplate sSiliconSwapBgTemplates[] =
{
    [BG0_SILICONSWAP_MSGBOX] =
    {
        .bg = BG0_SILICONSWAP_TEXT,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    [BG1_SILICONSWAP_UI] =
    {
        .bg = BG1_SILICONSWAP_WHEEL,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .priority = 1,
    },
    [BG2_SILICONSWAP_UI] =
    {
        .bg = BG2_SILICONSWAP_UI,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .priority = 2,
    },
    [BG3_SILICONSWAP_BACKGROUNDS] =
    {
        .bg = BG3_SILICONSWAP_BACKGROUNDS,
        .charBaseIndex = 3,
        .mapBaseIndex = 28,
        .priority = 2,
    },
};

static const struct {
    const u32 *tiles;
    const u32 *tilemap;
} sSiliconSwap_BackgroundGraphics[BG_SILICONSWAP_COUNT] =
{
    [BG0_SILICONSWAP_MSGBOX] =
    {
        .tiles = NULL,
        .tilemap = NULL,
    },
    [BG1_SILICONSWAP_UI] =
    {
        .tiles = (const u32[])INCBIN_U32("graphics/ui_menus/silicon_frontier/convention/background.4bpp.smol"),
        .tilemap = (const u32[])INCBIN_U32("graphics/ui_menus/silicon_frontier/convention/background.bin.smolTM"),
    },
    [BG2_SILICONSWAP_UI] =
    {
        .tiles = (const u32[])INCBIN_U32("graphics/ui_menus/silicon_frontier/convention/background.4bpp.smol"),
        .tilemap = (const u32[])INCBIN_U32("graphics/ui_menus/silicon_frontier/convention/background.bin.smolTM"),
    },
    [BG3_SILICONSWAP_BACKGROUNDS] =
    {
        .tiles = (const u32[])INCBIN_U32("graphics/ui_menus/silicon_frontier/convention/background.4bpp.smol"),
        .tilemap = (const u32[])INCBIN_U32("graphics/ui_menus/silicon_frontier/convention/background.bin.smolTM"),
    },
};

static const struct WindowTemplate sSiliconSwapWindows[] =
{
    [WIN_SILICONSWAP_MON_AREA] =
    {
        .bg = BG0_SILICONSWAP_TEXT,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 18,
        .paletteNum = SILICONSWAP_PALETTE_TEXT_ID,
    },
    [WIN_SILICONSWAP_HELP_BAR] =
    {
        .bg = BG0_SILICONSWAP_TEXT,
        .tilemapLeft = 0,
        .tilemapTop = 18,
        .width = 30,
        .height = 2,
        .paletteNum = SILICONSWAP_PALETTE_TEXT_ID,
    },
    [WIN_SILICONSWAP_MSGBOX] =
    {
        .bg = BG0_SILICONSWAP_TEXT,
        .tilemapLeft = 1,
        .tilemapTop = 11,
        .width = DISPLAY_TILE_WIDTH - 2,
        .height = 6,
        .paletteNum = SILICONSWAP_PALETTE_MSGBOX_ID,
    },
    DUMMY_WIN_TEMPLATE
};

const u8 sSiliconSwapWindowFontColors[SILICONSWAP_FONT_COLOR_COUNT][3] =
{
    [SILICONSWAP_FONT_COLOR_BLACK]  = {TEXT_COLOR_TRANSPARENT,  TEXT_COLOR_DARK_GRAY, TEXT_COLOR_TRANSPARENT},
    [SILICONSWAP_FONT_COLOR_WHITE]  = {TEXT_COLOR_TRANSPARENT,  TEXT_COLOR_WHITE,  TEXT_COLOR_TRANSPARENT},
};

static void SiliconSwap_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void SiliconSwap_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static bool8 SiliconSwap_InitalizeBackgrounds(void)
{
    ResetAllBgsCoordinatesAndBgCntRegs();

    if (!AllocZeroedTilemapBuffers())
        return FALSE;

   HandleAndShowBgs();

    return TRUE;
}

static bool8 AllocZeroedTilemapBuffers(void)
{
    for (enum SiliconSwapBackgrounds backgroundId = 0; backgroundId < BG_SILICONSWAP_COUNT; backgroundId++)
    {
        sBgTilemapBuffer[backgroundId] = AllocZeroed(BG_SCREEN_SIZE);

        if (sBgTilemapBuffer[backgroundId] == NULL)
            return FALSE;

        memset(sBgTilemapBuffer[backgroundId],0,BG_SCREEN_SIZE);
    }
    return TRUE;
}

static void HandleAndShowBgs(void)
{
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sSiliconSwapBgTemplates, NELEMS(sSiliconSwapBgTemplates));

    for (enum SiliconSwapBackgrounds backgroundId = 0; backgroundId < BG_SILICONSWAP_COUNT; backgroundId++)
    {
        SetScheduleBgs(backgroundId);
        ShowBg(backgroundId);
    }
}

static void SetScheduleBgs(enum SiliconSwapBackgrounds backgroundId)
{
    SetBgTilemapBuffer(backgroundId, sBgTilemapBuffer[backgroundId]);
    ScheduleBgCopyTilemapToVram(backgroundId);
}

static const u16 dexnavPalettesText[] = INCBIN_U16("graphics/ui_menus/dexnav/palettes/text.gbapal");

static bool8 AreTilesOrTilemapEmpty(enum SiliconSwapBackgrounds backgroundId)
{
    return (sSiliconSwap_BackgroundGraphics[backgroundId].tiles == NULL || sSiliconSwap_BackgroundGraphics[backgroundId].tilemap== NULL);
}

static void LoadGraphics(void)
{
    ResetTempTileDataBuffers();

    for (enum SiliconSwapBackgrounds backgroundId = BG0_SILICONSWAP_TEXT; backgroundId < BG_SILICONSWAP_COUNT; backgroundId++)
    {
        if (AreTilesOrTilemapEmpty(backgroundId))
            continue;

        DecompressAndLoadBgGfxUsingHeap(backgroundId, sSiliconSwap_BackgroundGraphics[backgroundId].tiles,0,0,0);
        CopyToBgTilemapBuffer(backgroundId, sSiliconSwap_BackgroundGraphics[backgroundId].tilemap,0,0);
    }

    LoadSiliconSwapPalettes();

    for (u32 spriteId = 0; spriteId < SILICONSWAP_SPRITEIDS_COUNT; spriteId++)
    {
        if (sSiliconSwapSpriteSheets[spriteId].spriteSheet.tag == 0)
            continue;

        LoadSpriteSheet(&sSiliconSwapSpriteSheets[spriteId].spriteSheet);

        if (sSiliconSwapSpriteSheets[spriteId].palette.tag == 0)
            continue;

        LoadSpritePalette(&sSiliconSwapSpriteSheets[spriteId].palette);
    }
    CpuFill32(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
}

static void LoadSiliconSwapPalettes(void)
{
    FillPalette(RGB_SILICONSWAP_GRAY, SILICONSWAP_PALETTE_ALL_BLACK_SLOT, PLTT_SIZE_4BPP);
    LoadMonIconPalettes();
    LoadPalette(dexnavPalettesText, SILICONSWAP_PALETTE_TEXT_SLOT, PLTT_SIZE_4BPP);
}

static void PlaySoundStartFadeQuitApp(u8 taskId)
{
    PlaySE(SE_PC_OFF);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_WaitFadeAndExitGracefully;
}

static void Task_WaitFadeAndExitGracefully(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    SetMainCallback2(CB2_ReturnToFieldContinueScript);

    SiliconSwap_FreeResources();
    DestroyTask(taskId);
}

void SiliconSwap_FadescreenAndExitGracefully(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_WaitFadeAndExitGracefully,0);
    SetVBlankCallback(SiliconSwap_VBlankCB);
    SetMainCallback2(SiliconSwap_MainCB);
}

static void SiliconSwap_FreeStructs(void)
{
    SiliconSwap_RemoveSelectedMonSprite();
    TRY_FREE_AND_SET_NULL(sSiliconSwapState);
}

static void SiliconSwap_FreeResources(void)
{
    FreeSpritePalettesResetSpriteData();
    SiliconSwap_FreeStructs();
    SiliconSwap_FreeBackgrounds();
    FreeAllWindowBuffers();
    ResetSpriteData();
}

static void SiliconSwap_FreeBackgrounds(void)
{
    for (enum SiliconSwapBackgrounds backgroundId = 0; backgroundId < BG_SILICONSWAP_COUNT; backgroundId++)
        if (sBgTilemapBuffer[backgroundId] != NULL)
            TRY_FREE_AND_SET_NULL(sBgTilemapBuffer[backgroundId]);
}

void Task_SiliconSwap_Init(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    CleanupOverworldWindowsAndTilemaps();
    struct SiliconSwapSavedData savedData = {SILICONSWAP_HABITAT_NONE, 0, SPECIES_NONE};
    SiliconSwap_InitializeAndSaveCallback(CB2_StartMenu_ReturnToUI, savedData);
    DestroyTask(taskId);
}

static void SiliconSwap_InitializeAndSaveCallback(MainCallback callback, struct SiliconSwapSavedData savedData)
{
    enum AdventureGuideList targetGuide = GUIDE_SILICONSWAP;

    if (!shouldSkipGuide(targetGuide))
    {
        VarSet(VAR_ADVENTURE_GUIDE_TO_OPEN,targetGuide);
        gMain.savedCallback = callback;
        Adventure_Guide_Init(SiliconSwap_ReturnFromAdventureGuide);
        return;
    }

    if (SiliconSwap_AllocateStructs())
    {
        SetMainCallback2(callback);
        return;
    }
    SaveCallbackToSiliconSwap(callback);
    SiliconSwap_RestoreFromSave(savedData);
    SetMainCallback2(SiliconSwap_SetupCallback);
}

static bool8 SiliconSwap_AllocateStructs(void)
{
    sSiliconSwapState = AllocZeroed(sizeof(struct SiliconSwapState));

    return (sSiliconSwapState == NULL
           );
}

void SiliconSwap_SetupCallback(void)
{
    switch (gMain.state)
    {
        case 0:
            ResetGpuRegsAndBgs();
            DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
            SetVBlankHBlankCallbacksToNull();
            ClearScheduledBgCopiesToVram();
            gMain.state++;
            break;
        case 1:
            ScanlineEffect_Stop();
            ResetPaletteFade();
            ResetTasks();
            FreeSpritePalettesResetSpriteData();
            SiliconSwap_ResetAllSpriteIds();
            gMain.state++;
            break;
        case 2:
            SiliconSwap_LoadEncounterData();
            SiliconSwap_SetHabitat(SiliconSwap_CalculateInitialHabitat());
            SiliconSwap_SetMode(SiliconSwap_CalculateInitialMode());
            SiliconSwap_SetCursorPosition(SiliconSwap_GetSavedCursorPosition());
            SiliconSwap_InitializeBackgroundsAndLoadBackgroundGraphics();
            SiliconSwap_CreateCompletionSprite();
            SiliconSwap_CreateRegisterSprite();
            gMain.state++;
            break;
        case 3:
            SiliconSwap_InitWindows();
            SiliconSwap_DisplayOverworldPokemon();
            SiliconSwap_DisplayAllHabitatPokemon();
            SiliconSwap_DisplayAllStatIndicator();
            SiliconSwap_DisplayMonInfo();
            SiliconSwap_PrintFloatingActionButton();
            SiliconSwap_HandleHabitatHeader();
            SiliconSwap_DisplayHeader(WIN_SILICONSWAP_HEADER);
            DisplayHelpBar(WIN_SILICONSWAP_HELP_BAR);
            SiliconSwap_DisplayInsight();
            SiliconSwap_DisplayStarsInsight();
            SiliconSwap_DisplayStreak();
            SiliconSwap_DisplayStarsStreak();
            SiliconSwap_DisplayCursors();
            SiliconSwap_ScanMode_DisplayAbility();
            SiliconSwap_ScanMode_DisplayFirstMove();
            SiliconSwap_PrintOverworldIndicators();
            gMain.state++;
            break;
        case 4:
            SiliconSwap_CreateHandleTask();
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            SetVBlankCallback(SiliconSwap_VBlankCB);
            SetMainCallback2(SiliconSwap_MainCB);
            break;
    }
}

static void SiliconSwap_InitializeBackgroundsAndLoadBackgroundGraphics(void)
{
    if (SiliconSwap_InitalizeBackgrounds())
        LoadGraphics();
    else
        SiliconSwap_FadescreenAndExitGracefully();
}
static void SiliconSwap_CreateHandleTask(void)
{
    if (SiliconSwap_IsCurrentModeScan())
        CreateTask(Task_HandleScanInput,0);
    else
        CreateTask(Task_HandleInput,0);
}

static void SiliconSwap_ResetAllSpriteIds(void)
{
    for (enum SiliconSwapSpriteIds spriteId = 0; spriteId < SILICONSWAP_SPRITEIDS_COUNT; spriteId++)
        SiliconSwap_SaveSpriteId(spriteId, SPRITE_NONE);
}

static void SiliconSwap_SaveSpriteId(enum SiliconSwapSpriteIds spriteId, u32 id)
{
    sSiliconSwapState->spriteId[spriteId] = id;
}

static u32 SiliconSwap_GetSpriteId(enum SiliconSwapSpriteIds spriteId)
{
    return sSiliconSwapState->spriteId[spriteId];
}

static void SiliconSwap_InitWindows(void)
{
    const struct WindowTemplate *templates = sSiliconSwapWindows;

    InitWindows(templates);

    u32 baseBlock = 1;
    for (enum SiliconSwapWindows windowId = 0; windowId < WIN_SILICONSWAP_STANDARD_COUNT; windowId++)
    {
        SetWindowAttribute(windowId, WINDOW_BASE_BLOCK, baseBlock);
        ClearWindowCopyToVram(windowId);
        baseBlock += (templates[windowId].width * templates[windowId].height);
    }
    DeactivateAllTextPrinters();
}

static void SiliconSwap_InitMsgboxWindow(void)
{
    AddWindow(&sSiliconSwapWindows[WIN_SILICONSWAP_MSGBOX]);
    LoadMessageBoxGfx(WIN_SILICONSWAP_MSGBOX,SILICONSWAP_MSGBOX_BASE_TILE,SILICONSWAP_PALETTE_MSGBOX_SLOT);
    u32 baseBlock = GetWindowAttribute(WIN_SILICONSWAP_HABITAT_HEADER,WINDOW_BASE_BLOCK);
    baseBlock += (sSiliconSwapWindows[WIN_SILICONSWAP_HABITAT_HEADER].width * sSiliconSwapWindows[WIN_SILICONSWAP_HABITAT_HEADER].height);
    SetWindowAttribute(WIN_SILICONSWAP_MSGBOX, WINDOW_BASE_BLOCK, baseBlock);
    ClearWindowCopyToVram(WIN_SILICONSWAP_MSGBOX);
}

static void Task_HandleInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(B_BUTTON) || JOY_REPEAT(B_BUTTON))
    {
        PlaySoundStartFadeQuitApp(taskId);
        return;
    }

    if (JOY_NEW(A_BUTTON) || JOY_REPEAT(A_BUTTON))
    {
        SiliconSwap_StartOverworldSearch(taskId);
        return;
    }

    if (JOY_NEW(DPAD_DOWN) || JOY_REPEAT(DPAD_DOWN) || JOY_NEW(DPAD_UP) || JOY_REPEAT(DPAD_UP))
    {
        if(SiliconSwap_SwitchHabitat())
        {
            if (SiliconSwap_GetCurrentlySelectedSpecies() == SPECIES_NONE)
                SiliconSwap_SetCursorPosition(0);
            SiliconSwap_DisplayMonInfo();
            SiliconSwap_DisplayAllHabitatPokemon();
            SiliconSwap_HandleHabitatHeader();
        }
        return;
    }

    if (JOY_NEW(DPAD_LEFT) || JOY_REPEAT(DPAD_LEFT))
    {
        SiliconSwap_MoveCursor(SILICONSWAP_DECREMENT_POSITION);
        SiliconSwap_DisplayMonInfo();
    }

    if (JOY_NEW(DPAD_RIGHT) || JOY_REPEAT(DPAD_RIGHT))
    {
        SiliconSwap_MoveCursor(SILICONSWAP_INCREMENT_POSITION);
        SiliconSwap_DisplayMonInfo();
    }

    if (JOY_NEW(START_BUTTON) || JOY_REPEAT(START_BUTTON))
    {
        return;
    }
}

static void DisplayHelpBar(enum SiliconSwapWindows windowId)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    SiliconSwap_PrintHelpBarText(windowId);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

static void SiliconSwap_PrintHelpBarText(enum SiliconSwapWindows windowId)
{
    u32 x = 4;
    u32 y = 0;
    u32 fontId = FONT_SILICONSWAP_HELPBAR;
    u32 lineSpacing = GetFontAttribute(fontId, FONTATTR_LINE_SPACING);
    u32 letterSpacing = GetFontAttribute(fontId, FONTATTR_LETTER_SPACING);

    StringCopy(gStringVar4, COMPOUND_STRING("No Pokemon found."));

    AddTextPrinterParameterized4(windowId, fontId, x, y, letterSpacing, lineSpacing, sSiliconSwapWindowFontColors[SILICONSWAP_FONT_COLOR_WHITE], TEXT_SKIP_DRAW, gStringVar4);
}

static void SiliconSwap_MoveCursor(s32 direction)
{
    s32 future = SiliconSwap_GetCursorPosition() + direction;
    u32 maxPosition;

    if (future >= maxPosition)
        future = 0;
    else if (future < 0)
        future = (maxPosition-1);

    SiliconSwap_SetCursorPosition(future);
}
