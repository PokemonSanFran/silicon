#include "global.h"
#include "silicon_factory.h"
#include "event_data.h"
#include "string_util.h"
#include "move.h"
#include "constants/battle_move_effects.h"
#include "constants/battle.h"
#include "frontier_util.h"
#include "battle_frontier.h"
#include "constants/battle_frontier.h"
#include "constants/battle_factory.h"
#include "constants/silicon_factory.h"
#include "constants/silicon_swap_screen.h"
#include "silicon_swap_screen.h"
#include "silicon_battle_frontier.h"
#include "silicon_frontier_accessors.h"

static const u8 conventionMonIconCoordinates[NUM_BATTLE_SIDES][2][MAX_FRONTIER_PARTY_SIZE][AXIS_COUNT] = 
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
    [BG0_SILICONSWAP_TEXT] =
    {
        .bg = BG0_SILICONSWAP_TEXT,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    [BG1_SILICONSWAP_WHEEL] =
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
    [BG0_SILICONSWAP_TEXT] =
    {
        .tiles = NULL,
        .tilemap = NULL,
    },
    [BG1_SILICONSWAP_WHEEL] =
    {
        .tiles = (const u32[])INCBIN_U32("graphics/ui_menus/siliconSwap/wheel.4bpp.smol"),
        .tilemap = (const u32[])INCBIN_U32("graphics/ui_menus/siliconSwap/wheel.bin.smolTM"),
    },
    [BG2_SILICONSWAP_UI] =
    {
        .tiles = (const u32[])INCBIN_U32("graphics/ui_menus/siliconSwap/interface.4bpp.smol"),
        .tilemap = (const u32[])INCBIN_U32("graphics/ui_menus/siliconSwap/interface.bin.smolTM"),
    },
    [BG3_SILICONSWAP_BACKGROUNDS] =
    {
        .tiles = (const u32[])INCBIN_U32("graphics/ui_menus/siliconSwap/background.4bpp.smol"),
        .tilemap = (const u32[])INCBIN_U32("graphics/ui_menus/siliconSwap/background.bin.smolTM"),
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
    ResetAllBgsCoordinates();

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
    InitBgsFromTemplates(0, sSiliconSwapBgTemplates, NELEMS(sDexnavBgTemplates));

    for (enum SiliconSwapBackgrounds backgroundId = 0; backgroundId < BG_SILICONSWAP_COUNT; backgroundId++)
    {
        SetScheduleBgs(backgroundId);
        ShowBg(backgroundId);
    }
}

static void SetScheduleBgs(enum DexnavBackgrounds backgroundId)
{
    SetBgTilemapBuffer(backgroundId, sBgTilemapBuffer[backgroundId]);
    ScheduleBgCopyTilemapToVram(backgroundId);
}

static const u16 dexnavPalettesText[] = INCBIN_U16("graphics/ui_menus/dexnav/palettes/text.gbapal");

static bool8 AreTilesOrTilemapEmpty(enum DexnavBackgrounds backgroundId)
{
    return (sDexnav_BackgroundGraphics[backgroundId].tiles == NULL || sDexnav_BackgroundGraphics[backgroundId].tilemap== NULL);
}

static void LoadGraphics(void)
{
    ResetTempTileDataBuffers();

    for (enum DexnavBackgrounds backgroundId = BG0_DEXNAV_TEXT; backgroundId < BG_DEXNAV_COUNT; backgroundId++)
    {
        if (AreTilesOrTilemapEmpty(backgroundId))
            continue;

        DecompressAndLoadBgGfxUsingHeap(backgroundId, sDexnav_BackgroundGraphics[backgroundId].tiles,0,0,0);
        CopyToBgTilemapBuffer(backgroundId, sDexnav_BackgroundGraphics[backgroundId].tilemap,0,0);
    }

    LoadDexnavPalettes();

    for (u32 spriteId = 0; spriteId < DEXNAV_SPRITEIDS_COUNT; spriteId++)
    {
        if (sDexnavSpriteSheets[spriteId].spriteSheet.tag == 0)
            continue;

        LoadSpriteSheet(&sDexnavSpriteSheets[spriteId].spriteSheet);

        if (sDexnavSpriteSheets[spriteId].palette.tag == 0)
            continue;

        LoadSpritePalette(&sDexnavSpriteSheets[spriteId].palette);
    }
    CpuFill32(RGB_BLACK, gPlttBufferFaded, PLTT_SIZE);
}

static void LoadDexnavPalettes(void)
{
    FillPalette(RGB_DEXNAV_GRAY, DEXNAV_PALETTE_ALL_BLACK_SLOT, PLTT_SIZE_4BPP);
    LoadMonIconPalettes();
    LoadPalette(dexnavPalettesText, DEXNAV_PALETTE_TEXT_SLOT, PLTT_SIZE_4BPP);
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

    Dexnav_FreeResources();
    DestroyTask(taskId);
}

void Dexnav_FadescreenAndExitGracefully(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_WaitFadeAndExitGracefully,0);
    SetVBlankCallback(Dexnav_VBlankCB);
    SetMainCallback2(Dexnav_MainCB);
}

static void Dexnav_FreeStructs(void)
{
    Dexnav_RemoveSelectedMonSprite();
    TRY_FREE_AND_SET_NULL(sDexnavState);
}

static void Dexnav_FreeResources(void)
{
    FreeSpritePalettesResetSpriteData();
    Dexnav_FreeStructs();
    Dexnav_FreeBackgrounds();
    FreeAllWindowBuffers();
    ResetSpriteData();
}

static void Dexnav_FreeBackgrounds(void)
{
    for (enum DexnavBackgrounds backgroundId = 0; backgroundId < BG_DEXNAV_COUNT; backgroundId++)
        if (sBgTilemapBuffer[backgroundId] != NULL)
            TRY_FREE_AND_SET_NULL(sBgTilemapBuffer[backgroundId]);
}

void Task_Dexnav_Init(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    CleanupOverworldWindowsAndTilemaps();
    struct DexnavSavedData savedData = {DEXNAV_HABITAT_NONE, 0, SPECIES_NONE};
    Dexnav_InitializeAndSaveCallback(CB2_StartMenu_ReturnToUI, savedData);
    DestroyTask(taskId);
}

static void Dexnav_InitializeAndSaveCallback(MainCallback callback, struct DexnavSavedData savedData)
{
    enum AdventureGuideList targetGuide = GUIDE_DEXNAV;

    if (!shouldSkipGuide(targetGuide))
    {
        VarSet(VAR_ADVENTURE_GUIDE_TO_OPEN,targetGuide);
        gMain.savedCallback = callback;
        Adventure_Guide_Init(Dexnav_ReturnFromAdventureGuide);
        return;
    }

    if (Dexnav_AllocateStructs())
    {
        SetMainCallback2(callback);
        return;
    }
    SaveCallbackToDexnav(callback);
    Dexnav_RestoreFromSave(savedData);
    SetMainCallback2(Dexnav_SetupCallback);
}

static bool8 Dexnav_AllocateStructs(void)
{
    sDexnavState = AllocZeroed(sizeof(struct DexnavState));

    return (sDexnavState == NULL
           );
}

void Dexnav_SetupCallback(void)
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
            Dexnav_ResetAllSpriteIds();
            gMain.state++;
            break;
        case 2:
            Dexnav_LoadEncounterData();
            Dexnav_SetHabitat(Dexnav_CalculateInitialHabitat());
            Dexnav_SetMode(Dexnav_CalculateInitialMode());
            Dexnav_SetCursorPosition(Dexnav_GetSavedCursorPosition());
            Dexnav_InitializeBackgroundsAndLoadBackgroundGraphics();
            Dexnav_CreateCompletionSprite();
            Dexnav_CreateRegisterSprite();
            gMain.state++;
            break;
        case 3:
            Dexnav_InitWindows();
            Dexnav_DisplayOverworldPokemon();
            Dexnav_DisplayAllHabitatPokemon();
            Dexnav_DisplayAllStatIndicator();
            Dexnav_DisplayMonInfo();
            Dexnav_PrintFloatingActionButton();
            Dexnav_HandleHabitatHeader();
            Dexnav_DisplayHeader(WIN_DEXNAV_HEADER);
            DisplayHelpBar(WIN_DEXNAV_HELP_BAR);
            Dexnav_DisplayInsight();
            Dexnav_DisplayStarsInsight();
            Dexnav_DisplayStreak();
            Dexnav_DisplayStarsStreak();
            Dexnav_DisplayCursors();
            Dexnav_ScanMode_DisplayAbility();
            Dexnav_ScanMode_DisplayFirstMove();
            Dexnav_PrintOverworldIndicators();
            gMain.state++;
            break;
        case 4:
            Dexnav_CreateHandleTask();
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            SetVBlankCallback(Dexnav_VBlankCB);
            SetMainCallback2(Dexnav_MainCB);
            break;
    }
}

static void Dexnav_InitializeBackgroundsAndLoadBackgroundGraphics(void)
{
    if (Dexnav_InitalizeBackgrounds())
        LoadGraphics();
    else
        Dexnav_FadescreenAndExitGracefully();
}
static void Dexnav_CreateHandleTask(void)
{
    if (Dexnav_IsCurrentModeScan())
        CreateTask(Task_HandleScanInput,0);
    else
        CreateTask(Task_HandleInput,0);
}

static void Dexnav_ResetAllSpriteIds(void)
{
    for (enum DexnavSpriteIds spriteId = 0; spriteId < DEXNAV_SPRITEIDS_COUNT; spriteId++)
        Dexnav_SaveSpriteId(spriteId, SPRITE_NONE);
}

static void Dexnav_SaveSpriteId(enum DexnavSpriteIds spriteId, u32 id)
{
    sDexnavState->spriteId[spriteId] = id;
}

static u32 Dexnav_GetSpriteId(enum DexnavSpriteIds spriteId)
{
    return sDexnavState->spriteId[spriteId];
}

static void Dexnav_InitWindows(void)
{
    const struct WindowTemplate *templates = sDexnavWindows;

    InitWindows(templates);

    u32 baseBlock = 1;
    for (enum DexnavWindows windowId = 0; windowId < WIN_DEXNAV_STANDARD_COUNT; windowId++)
    {
        SetWindowAttribute(windowId, WINDOW_BASE_BLOCK, baseBlock);
        ClearWindowCopyToVram(windowId);
        baseBlock += (templates[windowId].width * templates[windowId].height);
    }
    DeactivateAllTextPrinters();
}

static void Dexnav_InitMsgboxWindow(void)
{
    AddWindow(&sDexnavWindows[WIN_DEXNAV_MSGBOX]);
    LoadMessageBoxGfx(WIN_DEXNAV_MSGBOX,DEXNAV_MSGBOX_BASE_TILE,DEXNAV_PALETTE_MSGBOX_SLOT);
    u32 baseBlock = GetWindowAttribute(WIN_DEXNAV_HABITAT_HEADER,WINDOW_BASE_BLOCK);
    baseBlock += (sDexnavWindows[WIN_DEXNAV_HABITAT_HEADER].width * sDexnavWindows[WIN_DEXNAV_HABITAT_HEADER].height);
    SetWindowAttribute(WIN_DEXNAV_MSGBOX, WINDOW_BASE_BLOCK, baseBlock);
    ClearWindowCopyToVram(WIN_DEXNAV_MSGBOX);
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
        Dexnav_StartOverworldSearch(taskId);
        return;
    }

    if (JOY_NEW(DPAD_DOWN) || JOY_REPEAT(DPAD_DOWN) || JOY_NEW(DPAD_UP) || JOY_REPEAT(DPAD_UP))
    {
        if(Dexnav_SwitchHabitat())
        {
            if (Dexnav_GetCurrentlySelectedSpecies() == SPECIES_NONE)
                Dexnav_SetCursorPosition(0);
            Dexnav_DisplayMonInfo();
            Dexnav_DisplayAllHabitatPokemon();
            Dexnav_HandleHabitatHeader();
        }
        return;
    }

    if (JOY_NEW(DPAD_LEFT) || JOY_REPEAT(DPAD_LEFT))
    {
        Dexnav_MoveCursor(DEXNAV_DECREMENT_POSITION);
        Dexnav_DisplayMonInfo();
    }

    if (JOY_NEW(DPAD_RIGHT) || JOY_REPEAT(DPAD_RIGHT))
    {
        Dexnav_MoveCursor(DEXNAV_INCREMENT_POSITION);
        Dexnav_DisplayMonInfo();
    }

    if (JOY_NEW(L_BUTTON) || JOY_REPEAT(L_BUTTON))
    {
        Dexnav_LaunchPokedex(taskId);
        return;
    }

    if (JOY_NEW(R_BUTTON) || JOY_REPEAT(R_BUTTON))
    {
        Dexnav_RegisterCurrentlySelectedMon();
        return;
    }

    if (JOY_NEW(START_BUTTON) || JOY_REPEAT(START_BUTTON))
    {
        return;
    }
}

static void DisplayHelpBar(enum DexnavWindows windowId)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    Dexnav_PrintHelpBarText(windowId);
    CopyWindowToVram(windowId, COPYWIN_GFX);
}

static void Dexnav_PrintHelpBarText(enum DexnavWindows windowId)
{
    u32 x = 4;
    u32 y = 0;
    u32 fontId = FONT_DEXNAV_HELPBAR;
    u32 lineSpacing = GetFontAttribute(fontId, FONTATTR_LINE_SPACING);
    u32 letterSpacing = GetFontAttribute(fontId, FONTATTR_LETTER_SPACING);

    bool32 isScanMode = Dexnav_IsCurrentModeScan();

    if (isScanMode)
    {
        StringCopy(gStringVar4, COMPOUND_STRING("{B_BUTTON} Overworld {START_BUTTON} Start Menu"));
    }
    else
    {
        StringCopy(gStringVar4, COMPOUND_STRING("{L_BUTTON} Pokedex {R_BUTTON} Register"));

        if ((Dexnav_HasMultipleHabitats()) && (QuestMenu_GetSetQuestState(QUEST_HANG20,FLAG_GET_INACTIVE) == FALSE))
            StringAppend(gStringVar4,COMPOUND_STRING(" {DPAD_UPDOWN} Switch Habitat"));

        if ((Dexnav_GetNumberHabitatMons(DEXNAV_HABITAT_LAND) == 0) && (Dexnav_GetNumberHabitatMons(DEXNAV_HABITAT_WATER) == 0))
            StringCopy(gStringVar4, COMPOUND_STRING("No Pokemon found."));
    }

    AddTextPrinterParameterized4(windowId, fontId, x, y, letterSpacing, lineSpacing, sDexnavWindowFontColors[DEXNAV_FONT_COLOR_WHITE], TEXT_SKIP_DRAW, gStringVar4);
}
