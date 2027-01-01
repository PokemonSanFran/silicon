#include "global.h"
#include "constants/battle.h"
#include "constants/battle_factory.h"
#include "constants/battle_frontier.h"
#include "constants/battle_move_effects.h"
#include "constants/characters.h"
#include "constants/rgb.h"
#include "constants/silicon_factory.h"
#include "constants/silicon_swap_screen.h"
#include "constants/songs.h"
#include "battle_frontier.h"
#include "bg.h"
#include "dma3.h"
#include "event_data.h"
#include "frontier_pass.h"
#include "line_break.h"
#include "nameplate.h"
#include "pokemon.h"
#include "frontier_util.h"
#include "malloc.h"
#include "menu.h"
#include "tv.h"
#include "menu_helpers.h"
#include "move.h"
#include "overworld.h"
#include "item.h" // DEBUG ONLY
#include "palette.h"
#include "pokemon_icon.h"
#include "random.h"
#include "scanline_effect.h"
#include "silicon_battle_frontier.h"
#include "silicon_factory.h"
#include "silicon_frontier_accessors.h"
#include "silicon_swap_screen.h"
#include "sound.h"
#include "string_util.h"
#include "text_window.h"

extern const struct TrainerMon gSiliconFrontierMons[SILICON_FRONTIER_MON_COUNT];

static void SiliconSwap_VBlankCB(void);
static void SiliconSwap_MainCB(void);
static bool8 SiliconSwap_InitalizeBackgrounds(void);
static void SiliconSwap_InitializeAndSaveCallback(MainCallback callback, enum SiliconSwapStates initalState);
static bool8 AllocZeroedTilemapBuffers(void);
static void FreeSpritePalettesResetSpriteData(void);
static void HandleAndShowBgs(void);
static void SetScheduleBgs(enum SiliconSwapBackgrounds backgroundId);
static bool8 AreTilesOrTilemapEmpty(enum SiliconSwapBackgrounds backgroundId);
static void LoadGraphics(void);
static void LoadSiliconSwapPalettes(void);
static void PlaySoundStartFadeQuitApp(u8 taskId);
static void Task_WaitFadeAndExitGracefully(u8 taskId);
void SiliconSwap_FadescreenAndExitGracefully(void);
static void ClearWindowCopyToVram(u32 windowId);
static void SiliconSwap_FreeStructs(void);
static void SiliconSwap_FreeResources(void);
static void SiliconSwap_SetCursorPosition(u32 value);
static u32 SiliconSwap_GetCursorPosition(void);
static void SiliconSwap_FreeBackgrounds(void);
void Task_SiliconSwap_Init(u8 taskId);
static bool8 SiliconSwap_AllocateStructs(void);
void SiliconSwap_SetupCallback(void);
static void SiliconSwap_InitializeBackgroundsAndLoadGraphics(void);
static void SiliconSwap_ResetAllSpriteIds(void);
static void SiliconSwap_SaveSpriteId(enum SiliconSwapSpriteIds spriteId, u32 id);
static u32 SiliconSwap_GetSpriteId(enum SiliconSwapSpriteIds spriteId);
static void SiliconSwap_InitWindows(void);
static void SiliconSwap_InitMsgboxWindow(void);
static void SiliconSwap_PrintMsgboxWindow(void);
static void Task_HandleInput_Generic(u8 taskId);
static void Task_HandleInput_Complete(u8 taskId);
static void Task_HandleInput_PreviewGoToReturnFrom(u8 taskId);
static void Task_HandleInput_Confirm(u8 taskId);
static void Task_HandleInput_MonMenu(u8 taskId);
static void Task_HandleInput_SelectMon(u8 taskId);
static void Task_HandleInput_Message(u8 taskId);
static void SiliconSwap_UpdateHandleTaskFromState(u8 taskId);
static void SiliconSwap_CreateHandleTaskFromState(void);
static void DisplayHelpBar(enum SiliconSwapWindows windowId);
static void SiliconSwap_PrintHelpBarText(enum SiliconSwapWindows windowId);
static void SiliconSwap_MoveCursor(s32 direction);
static void SiliconSwap_SetCurrentState(enum SiliconSwapStates state);
static enum SiliconSwapStates SiliconSwap_GetCurrentState(void);
static void SiliconSwap_ChangeCurrentState(enum SiliconSwapMovement direction);
static void SiliconSwap_ZeroChosenPokemon(void);
static void SiliconSwap_LoadChosenPokemon(void);
static void SiliconSwap_GeneratePokemonForReset(void);
static u32 SiliconSwap_GetCursorXYFromPosition(u32 position, u32 axis);
static enum BattleSide SiliconSwap_GetSideFromCursor(void);
static void SiliconSwap_CreatePlayerCursorSprite(void);
static void SiliconSwap_DisplayActualMon(u32 index);
static u32 SiliconSwap_GetMonXYFromPosition(u32 position, u32 axis);
static void SiliconSwap_DestroyMsgboxWindow(void);
static void SiliconSwap_DisplayAllActualMons(void);

struct SiliconSwapState *sSiliconSwapState = NULL;
static u8 *sBgTilemapBuffer[BG_SILICONSWAP_COUNT] = {NULL};

static const u8 conventionSwapMonIconCoordinates[NUM_BATTLE_SIDES][3][MAX_FRONTIER_PARTY_SIZE][AXIS_COUNT] = 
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
    },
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

static const u8 conventionResetMonIconCoordinates[SILICONSWAP_RESET_MON_COUNT][AXIS_COUNT] =
{
    [0]  = {[AXIS_X] = 1+16,  [AXIS_Y] = 12+16},
    [1]  = {[AXIS_X] = 42+16,  [AXIS_Y] = 12+16},
    [2]  = {[AXIS_X] = 83+16,  [AXIS_Y] = 12+16},
    [3]  = {[AXIS_X] = 124+16,  [AXIS_Y] = 12+16},
    [4]  = {[AXIS_X] = 165+16,  [AXIS_Y] = 12+16},
    [5]  = {[AXIS_X] = 206+16,  [AXIS_Y] = 12+16},
    [6]  = {[AXIS_X] = 1+16,  [AXIS_Y] = 53+16},
    [7]  = {[AXIS_X] = 42+16,  [AXIS_Y] = 53+16},
    [8]  = {[AXIS_X] = 83+16,  [AXIS_Y] = 53+16},
    [9]  = {[AXIS_X] = 124+16,  [AXIS_Y] = 53+16},
    [10]  = {[AXIS_X] = 165+16,  [AXIS_Y] = 53+16},
    [11]  = {[AXIS_X] = 206+16,  [AXIS_Y] = 53+16},
    [12]  = {[AXIS_X] = 1+16,  [AXIS_Y] = 94+16},
    [13]  = {[AXIS_X] = 42+16,  [AXIS_Y] = 94+16},
    [14]  = {[AXIS_X] = 83+16,  [AXIS_Y] = 94+16},
    [15]  = {[AXIS_X] = 124+16,  [AXIS_Y] = 94+16},
    [16]  = {[AXIS_X] = 165+16,  [AXIS_Y] = 94+16},
    [17]  = {[AXIS_X] = 206+16,  [AXIS_Y] = 94+16},
};

static const struct BgTemplate sSiliconSwapBgTemplates[] =
{
    [BG0_SILICONSWAP_MSGBOX] =
    {
        .bg = BG0_SILICONSWAP_MSGBOX,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .priority = 0,
    },
    [BG1_SILICONSWAP_UI] =
    {
        .bg = BG1_SILICONSWAP_UI,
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

static const struct SiliconSwapSpriteSheet sSiliconSwapSpriteSheets[SILICONSWAP_SPRITEID_COUNT] =
{
    [SILICONSWAP_SPRITEID_CURSOR_PLAYER] =
    {
        {
            .data = (const u16[])INCBIN_U16("graphics/ui_menus/glass/trainer/cursors/mon.4bpp"),
            .size = TILE_OFFSET_4BPP(16),
            .tag = SILICONSWAP_SPRITETAG_CURSOR,
        },
        {
            .data = (const u16[])INCBIN_U16("graphics/ui_menus/glass/trainer/cursors/mon.gbapal"),
            .tag = SILICONSWAP_PALTAG_CURSOR,
        },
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

static const u16 siliconSwapPalettesText[] = INCBIN_U16("graphics/ui_menus/silicon_frontier/convention/palettes/text.gbapal");

static const u16 siliconSwapPalettesInterface[] = INCGFX_U16("graphics/ui_menus/silicon_frontier/convention/background.png", ".gbapal");

static const struct WindowTemplate sSiliconSwapWindows[] =
{
    [WIN_SILICONSWAP_MON_AREA] =
    {
        .bg = BG0_SILICONSWAP_MSGBOX,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 18,
        .paletteNum = SILICONSWAP_PALETTE_TEXT_ID,
    },
    [WIN_SILICONSWAP_HELP_BAR] =
    {
        .bg = BG0_SILICONSWAP_MSGBOX,
        .tilemapLeft = 0,
        .tilemapTop = 18,
        .width = 30,
        .height = 2,
        .paletteNum = SILICONSWAP_PALETTE_TEXT_ID,
    },
    [WIN_SILICONSWAP_MSGBOX] =
    {
        .bg = BG0_SILICONSWAP_MSGBOX,
        .tilemapLeft = 1,
        .tilemapTop = 12,
        .width = DISPLAY_TILE_WIDTH - 2,
        .height = 5,
        .paletteNum = SILICONSWAP_PALETTE_MSGBOX_ID,
    },
    [WIN_SILICONSWAP_MSGBOX_TOP] =
    {
        .bg = BG0_SILICONSWAP_MSGBOX,
        .tilemapLeft = 0,
        .tilemapTop = 11,
        .width = DISPLAY_TILE_WIDTH,
        .height = 1,
        .paletteNum = SILICONSWAP_PALETTE_INTERFACE_ID,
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
    ResetGpuRegsAndBgs();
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

static bool8 AreTilesOrTilemapEmpty(enum SiliconSwapBackgrounds backgroundId)
{
    return (sSiliconSwap_BackgroundGraphics[backgroundId].tiles == NULL || sSiliconSwap_BackgroundGraphics[backgroundId].tilemap== NULL);
}

static void LoadGraphics(void)
{
    ResetTempTileDataBuffers();

    for (enum SiliconSwapBackgrounds backgroundId = BG0_SILICONSWAP_MSGBOX; backgroundId < BG_SILICONSWAP_COUNT; backgroundId++)
    {
        if (AreTilesOrTilemapEmpty(backgroundId))
            continue;

        DecompressAndLoadBgGfxUsingHeap(backgroundId, sSiliconSwap_BackgroundGraphics[backgroundId].tiles,0,0,0);
        CopyToBgTilemapBuffer(backgroundId, sSiliconSwap_BackgroundGraphics[backgroundId].tilemap,0,0);
    }

    LoadSiliconSwapPalettes();

    for (u32 spriteId = 0; spriteId < SILICONSWAP_SPRITEID_COUNT; spriteId++)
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
    LoadMonIconPalettes();
    LoadPalette(siliconSwapPalettesText, SILICONSWAP_PALETTE_TEXT_SLOT, PLTT_SIZE_4BPP);
    LoadPalette(siliconSwapPalettesInterface, SILICONSWAP_PALETTE_INTERFACE_SLOT, PLTT_SIZE_4BPP);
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

void SiliconSwap_Init(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    CreateTask(Task_SiliconSwap_Init, 0);
}

void Task_SiliconSwap_Init(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    CleanupOverworldWindowsAndTilemaps();

    enum SiliconSwapStates initalState = (SiliconFrontier_ShouldFactoryResetParty()) ? SILICONSWAP_STATE_RESET_MESSAGE_PLAYER : SILICONSWAP_STATE_BATTLE_MESSAGE_PLAYER;
    initalState = SILICONSWAP_STATE_RESET_MESSAGE_PLAYER;
    SiliconSwap_InitializeAndSaveCallback(CB2_StartMenu_ReturnToUI,initalState);
    DestroyTask(taskId);
}

static void SiliconSwap_InitializeAndSaveCallback(MainCallback callback, enum SiliconSwapStates initalState)
{
    if (SiliconSwap_AllocateStructs())
    {
        SetMainCallback2(callback);
        return;
    }
    SiliconSwap_SetCurrentState(initalState);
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
        case SILICONSWAP_SETUP_CALLBACK_GFX_1:
            ResetGpuRegsAndBgs();
            DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
            SetVBlankHBlankCallbacksToNull();
            ClearScheduledBgCopiesToVram();
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_GFX_2:
            ScanlineEffect_Stop();
            ResetPaletteFade();
            ResetTasks();
            FreeSpritePalettesResetSpriteData();
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_LOAD_INITAL_DATA:
            SiliconSwap_ResetAllSpriteIds();
            SiliconSwap_ZeroChosenPokemon();
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_LOAD_WIN_BG:
            SiliconSwap_InitializeBackgroundsAndLoadGraphics();
            SiliconSwap_InitWindows();
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_LOAD_TARGET_POKEMON:
            SiliconSwap_LoadChosenPokemon();
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_LOAD_PLAYER_POKEMON:
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_CURSOR:
            SiliconSwap_SetCursorPosition(0);
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_LOAD_SPRITES:
            SiliconSwap_CreatePlayerCursorSprite();
            SiliconSwap_DisplayAllActualMons();
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_PRINT_TEXT:
            SiliconSwap_PrintMsgboxWindow();
            DisplayHelpBar(WIN_SILICONSWAP_HELP_BAR);
            gMain.state++;
            break;
        case SILICONSWAP_SETUP_CALLBACK_START_CONTROL_TASK:
            SiliconSwap_CreateHandleTaskFromState();
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            SetVBlankCallback(SiliconSwap_VBlankCB);
            SetMainCallback2(SiliconSwap_MainCB);
            break;
    }
}

static void SiliconSwap_InitializeBackgroundsAndLoadGraphics(void)
{
    if (SiliconSwap_InitalizeBackgrounds())
        LoadGraphics();
    else
        SiliconSwap_FadescreenAndExitGracefully();
}

static void SiliconSwap_ResetAllSpriteIds(void)
{
    for (enum SiliconSwapSpriteIds spriteId = 0; spriteId < SILICONSWAP_SPRITEID_COUNT; spriteId++)
        SiliconSwap_SaveSpriteId(spriteId, SPRITE_NONE);
}

static void SiliconSwap_SaveSpriteId(enum SiliconSwapSpriteIds spriteId, u32 id)
{
    sSiliconSwapState->spriteId[spriteId] = id;
}

static u32 UNUSED SiliconSwap_GetSpriteId(enum SiliconSwapSpriteIds spriteId)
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
    LoadMessageBoxGfx(WIN_SILICONSWAP_MSGBOX,SILICONSWAP_MSGBOX_BASE_TILE,SILICONSWAP_PALETTE_MSGBOX_SLOT);
}

static void SiliconSwap_InitMsgboxWindow(void)
{
    return;
    u32 lastWindow = WIN_SILICONSWAP_HELP_BAR;
    AddWindow(&sSiliconSwapWindows[WIN_SILICONSWAP_MSGBOX]);
    u32 baseBlock = GetWindowAttribute(lastWindow,WINDOW_BASE_BLOCK);
    baseBlock += (sSiliconSwapWindows[lastWindow].width * sSiliconSwapWindows[lastWindow].height);
    SetWindowAttribute(WIN_SILICONSWAP_MSGBOX, WINDOW_BASE_BLOCK, baseBlock);
    ClearWindowCopyToVram(WIN_SILICONSWAP_MSGBOX);
}

static void SiliconSwap_BuildMsgboxString(u32 windowId, u32 fontId)
{
    u32 lineSpacing = GetFontAttribute(fontId, FONTATTR_LINE_SPACING);
    u32 oldHeight = GetWindowAttribute(windowId, WINDOW_HEIGHT);
    u32 oldWidth = GetWindowAttribute(windowId, WINDOW_WIDTH);
    u32 letterHeight = GetFontAttribute(fontId, FONTATTR_MAX_LETTER_HEIGHT);
    u32 maxLines = (TILE_TO_PIXELS(oldHeight)+ lineSpacing) / (letterHeight + lineSpacing);

    enum SiliconSwapStates state = SiliconSwap_GetCurrentState();
    enum PartnerIds partner = SiliconFrontier_GetCurrentPartner();

    switch (state)
    {
        default:
        case SILICONSWAP_STATE_RESET_MESSAGE_PLAYER:
            BufferPartySizeForChallenge();
            StringCopy(gStringVar1,COMPOUND_STRING("{PLAYER}"));
            ConvertIntToDecimalStringN(gStringVar3, SILICON_FRONTIER_FACTORY_RESET, STR_CONV_MODE_LEFT_ALIGN, CountDigits(SILICON_FRONTIER_FACTORY_RESET));
            break;
        case SILICONSWAP_STATE_RESET_MESSAGE_PARTNER:
            BufferPartySizeForChallenge();
            GetFrontierTrainerName(gStringVar1, partner);
            ConvertIntToDecimalStringN(gStringVar3, SILICON_FRONTIER_FACTORY_RESET, STR_CONV_MODE_LEFT_ALIGN, CountDigits(SILICON_FRONTIER_FACTORY_RESET));
            break;
    }
    StringExpandPlaceholders(gStringVar4,COMPOUND_STRING("Select {STR_VAR_2} Pokemon to be used by {STR_VAR_1} for the next {STR_VAR_3} battles."));
    StripLineBreaks(gStringVar4);
    BreakStringNaive(gStringVar4,TILE_TO_PIXELS(oldWidth),maxLines,fontId,HIDE_SCROLL_PROMPT);
}

static void SiliconSwap_PrintMsgboxWindow(void)
{
    u32 fontId = FONT_NORMAL;
    u32 windowId = WIN_SILICONSWAP_MSGBOX;
    u32 x = 0;
    u32 y = 0;
    u32 lineSpacing = GetFontAttribute(fontId, FONTATTR_LINE_SPACING);
    u32 letterSpacing = GetFontAttribute(fontId, FONTATTR_LETTER_SPACING);
    u32 letterHeight = GetFontAttribute(fontId, FONTATTR_MAX_LETTER_HEIGHT);

    SiliconSwap_InitMsgboxWindow();
    DrawDialogFrameWithCustomTileAndPalette(windowId, FALSE, SILICONSWAP_MSGBOX_BASE_TILE, SILICONSWAP_PALETTE_MSGBOX_ID);

    SiliconSwap_BuildMsgboxString(windowId,fontId);
    AddTextPrinterParameterized4(windowId, fontId, x, y, letterSpacing, lineSpacing, sSiliconSwapWindowFontColors[SILICONSWAP_FONT_COLOR_BLACK], TEXT_SKIP_DRAW, gStringVar4);
    CopyWindowToVram(windowId, COPYWIN_GFX);

    DrawTopMessageBoxTiles(WIN_SILICONSWAP_MSGBOX_TOP, SILICONSWAP_MSGBOX_TOP_BASE_TILE, SILICONSWAP_MSGBOX_TOP_BASE_TILE_MIDDLE ,SILICONSWAP_MSGBOX_TOP_BASE_TILE_END);
    PutWindowTilemap(WIN_SILICONSWAP_MSGBOX_TOP);
    CopyWindowToVram(WIN_SILICONSWAP_MSGBOX_TOP, COPYWIN_FULL);
}

static void Task_HandleInput_Message(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(JOY_EXCL_DPAD) || JOY_REPEAT(JOY_EXCL_DPAD))
    {
        SiliconSwap_DestroyMsgboxWindow();
        SiliconSwap_ChangeCurrentState(SILICONSWAP_INCREMENT);
        SiliconSwap_UpdateHandleTaskFromState(taskId);
        return;
    }
}

static void Task_HandleInput_SelectMon(u8 taskId)
{
    if (gPaletteFade.active)
        return;
}

static void Task_HandleInput_MonMenu(u8 taskId)
{
    if (gPaletteFade.active)
        return;
}

static void Task_HandleInput_Confirm(u8 taskId)
{
    if (gPaletteFade.active)
        return;
}

static void Task_HandleInput_Complete(u8 taskId)
{
    if (gPaletteFade.active)
        return;

}

static void Task_HandleInput_PreviewGoToReturnFrom(u8 taskId)
{
    if (gPaletteFade.active)
        return;
}

static void (* const siliconSwapInputTaskLUT[SILICONSWAP_STATE_COUNT])(u8 taskId) =
{
    [SILICONSWAP_STATE_RESET_MESSAGE_PLAYER] = Task_HandleInput_Message,
    [SILICONSWAP_STATE_RESET_SELECT_MON_PLAYER] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_RESET_MON_MENU_PLAYER] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_RESET_CONFIRM_PLAYER] = Task_HandleInput_Confirm,
    [SILICONSWAP_STATE_RESET_MESSAGE_PARTNER] = Task_HandleInput_Message,
    [SILICONSWAP_STATE_RESET_SELECT_MON_PARTNER] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_RESET_MON_MENU_PARTNER] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_RESET_CONFIRM_PARTNER] = Task_HandleInput_Confirm,
    [SILICONSWAP_STATE_RESET_COMPLETE] = Task_HandleInput_Complete,
    [SILICONSWAP_STATE_BATTLE_PREVIEW_GO_TO] = Task_HandleInput_PreviewGoToReturnFrom,
    [SILICONSWAP_STATE_BATTLE_PREVIEW_SELECT_MON] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_BATTLE_PREVIEW_MON_MENU] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_BATTLE_PREVIEW_RETURN_FROM] = Task_HandleInput_PreviewGoToReturnFrom,
    [SILICONSWAP_STATE_BATTLE_MESSAGE_PLAYER] = Task_HandleInput_Message,
    [SILICONSWAP_STATE_BATTLE_SELECT_MON_PLAYER] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_BATTLE_MON_MENU_PLAYER] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_BATTLE_CONFIRM_PLAYER] = Task_HandleInput_Confirm,
    [SILICONSWAP_STATE_BATTLE_MESSAGE_PARTNER] = Task_HandleInput_Message,
    [SILICONSWAP_STATE_BATTLE_SELECT_MON_PARTNER] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_BATTLE_MON_MENU_PARTNER] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_BATTLE_CONFIRM_PARTNER] = Task_HandleInput_Confirm,
    [SILICONSWAP_STATE_BATTLE_MESSAGE_ENEMY_A] = Task_HandleInput_Message,
    [SILICONSWAP_STATE_BATTLE_SELECT_MON_ENEMY_A] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_BATTLE_MON_MENU_ENEMY_A] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_BATTLE_CONFIRM_ENEMY_A] = Task_HandleInput_Confirm,
    [SILICONSWAP_STATE_BATTLE_MESSAGE_ENEMY_B] = Task_HandleInput_Message,
    [SILICONSWAP_STATE_BATTLE_SELECT_MON_ENEMY_B] = Task_HandleInput_SelectMon,
    [SILICONSWAP_STATE_BATTLE_MON_MENU_ENEMY_B] = Task_HandleInput_MonMenu,
    [SILICONSWAP_STATE_BATTLE_CONFIRM_ENEMY_B] = Task_HandleInput_Confirm,
    [SILICONSWAP_STATE_BATTLE_COMPLETE] = Task_HandleInput_Complete,
};

static void SiliconSwap_CreateHandleTaskFromState(void)
{
    enum SiliconSwapStates state = SiliconSwap_GetCurrentState();
    CreateTask(siliconSwapInputTaskLUT[state],0);
}

static void SiliconSwap_UpdateHandleTaskFromState(u8 taskId)
{
    enum SiliconSwapStates state = SiliconSwap_GetCurrentState();
    gTasks[taskId].func = siliconSwapInputTaskLUT[state];
}

static void Task_HandleInput_Generic(u8 taskId)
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
        return;
    }

    if (JOY_NEW(DPAD_DOWN) || JOY_REPEAT(DPAD_DOWN) || JOY_NEW(DPAD_UP) || JOY_REPEAT(DPAD_UP))
    {
        return;
    }

    if (JOY_NEW(DPAD_LEFT) || JOY_REPEAT(DPAD_LEFT))
    {
        SiliconSwap_MoveCursor(SILICONSWAP_DECREMENT);
    }

    if (JOY_NEW(DPAD_RIGHT) || JOY_REPEAT(DPAD_RIGHT))
    {
        SiliconSwap_MoveCursor(SILICONSWAP_INCREMENT);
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
    u32 maxPosition = 0;

    if (future >= maxPosition)
        future = 0;
    else if (future < 0)
        future = (maxPosition-1);

    SiliconSwap_SetCursorPosition(future);
}

static void FreeSpritePalettesResetSpriteData(void)
{
    ResetSpriteData();
    FreeSpriteTileRanges();
    FreeAllSpritePalettes();
    ClearDma3Requests();
}

static void SiliconSwap_SetCursorPosition(u32 value)
{
    sSiliconSwapState->position = value;
}

static u32 SiliconSwap_GetCursorPosition(void)
{
    return sSiliconSwapState->position;
}

static void ClearWindowCopyToVram(u32 windowId)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(TEXT_COLOR_TRANSPARENT));
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static enum SiliconSwapStates SiliconSwap_GetCurrentState(void)
{
    return sSiliconSwapState->currentState;
}

static void SiliconSwap_ChangeCurrentState(enum SiliconSwapMovement direction)
{
    enum SiliconSwapStates original = SiliconSwap_GetCurrentState();
    enum SiliconSwapStates proposedNew = original + direction;
    bool32 isIncrease = (direction > 0);
    bool32 isMulti = SiliconFroniter_IsCurrentChallengeTypeMulti();

    switch (original)
    {
        case SILICONSWAP_STATE_RESET_CONFIRM_PLAYER:
            if (isIncrease == FALSE || isMulti == FALSE)
                proposedNew = SILICONSWAP_STATE_RESET_COMPLETE;
            break;
        case SILICONSWAP_STATE_BATTLE_CONFIRM_ENEMY_A:
            if (isIncrease == FALSE || isMulti == FALSE)
                proposedNew = SILICONSWAP_STATE_BATTLE_COMPLETE;
            break;
        default:
            break;
    }

    if (proposedNew < SILICONSWAP_STATE_RESET_MESSAGE_PLAYER)
        proposedNew = SILICONSWAP_STATE_RESET_MESSAGE_PLAYER;
    else if (proposedNew > SILICONSWAP_STATE_BATTLE_COMPLETE)
        proposedNew = SILICONSWAP_STATE_BATTLE_COMPLETE;

    SiliconSwap_SetCurrentState(proposedNew);
}

static void SiliconSwap_DecrementCurrentState(void)
{
    enum SiliconSwapStates old = SiliconSwap_GetCurrentState();

    if (old <= SILICONSWAP_STATE_RESET_MESSAGE_PLAYER)
        return;

    old--;

    SiliconSwap_SetCurrentState(old);
}

static void SiliconSwap_SetCurrentState(enum SiliconSwapStates state)
{
    sSiliconSwapState->currentState = state;
}

static void SiliconSwap_LoadChosenPokemon(void)
{
    enum SiliconSwapStates state = SiliconSwap_GetCurrentState();

    if (state == SILICONSWAP_STATE_RESET_MESSAGE_PLAYER)
        SiliconSwap_GeneratePokemonForReset();
}

static void SiliconSwap_ZeroChosenPokemon(void)
{
    for (u32 position = 0; position < SILICONSWAP_RESET_MON_COUNT; position++)
        ZeroMonData(&sSiliconSwapState->actualMons[position]);
}

static void SiliconSwap_GeneratePokemonForReset(void)
{
    u32 completeMons = 0, oldMonIndex = 0;
    u32 otID = Random32();

    while (completeMons != SILICONSWAP_RESET_MON_COUNT)
    {
        enum SiliconFrontierMonIds monId = RandomUniform(RNG_RANDOM_SILICON_FRONTIER_MON,0,SILICON_FRONTIER_MON_COUNT);
        enum Species potentialSpecies = gSiliconFrontierMons[monId].species;
        enum Item potentialItem = gSiliconFrontierMons[monId].heldItem;
        //DebugPrintf("monId %d | %S (%d) | %S (%d)",monId,GetSpeciesName(potentialSpecies),potentialSpecies,GetItemName(potentialItem),potentialItem);

        for (oldMonIndex = 0; oldMonIndex < SILICONSWAP_RESET_MON_COUNT; oldMonIndex++)
        {
            enum Species checkSpecies = GetMonData(&sSiliconSwapState->actualMons[oldMonIndex],MON_DATA_SPECIES);
            enum Item checkItem = GetMonData(&sSiliconSwapState->actualMons[oldMonIndex],MON_DATA_HELD_ITEM);

            //DebugPrintf("oldMonIndex %d | %S (%d) | %S (%d)",oldMonIndex,GetSpeciesName(checkSpecies),checkSpecies,GetItemName(checkItem),checkItem);
            //DebugPrintf("species compare potential %d vs check %d",potentialSpecies,checkSpecies);

            if (checkSpecies == potentialSpecies)
                break;

            if (checkItem == potentialItem)
                break;
        }

        if (oldMonIndex != SILICONSWAP_RESET_MON_COUNT)
            continue;

        //DebugPrintf("create Mon %d in slot %d",monId,completeMons);
        CreateFacilityMon(&gSiliconFrontierMons[monId], SILICON_FRONTIER_LEVEL, MAX_PER_STAT_IVS, otID, 0, &sSiliconSwapState->actualMons[completeMons]);
        completeMons++;
    }
}

static void SpriteCB_Cursor(struct Sprite* sprite)
{
    u32 position = SiliconSwap_GetCursorPosition();
    sprite->x = SiliconSwap_GetCursorXYFromPosition(position,AXIS_X);
    sprite->y = SiliconSwap_GetCursorXYFromPosition(position,AXIS_Y);

    switch (SiliconSwap_GetCurrentState())
    {
        case SILICONSWAP_STATE_RESET_MESSAGE_PLAYER:
        case SILICONSWAP_STATE_RESET_MESSAGE_PARTNER:
        case SILICONSWAP_STATE_BATTLE_MESSAGE_PLAYER:
        case SILICONSWAP_STATE_BATTLE_MESSAGE_ENEMY_A:
        case SILICONSWAP_STATE_BATTLE_MESSAGE_PARTNER:
        case SILICONSWAP_STATE_BATTLE_MESSAGE_ENEMY_B:
            sprite->invisible = TRUE;
            break;
        default: 
            sprite->invisible = FALSE;
            break;
    }
}

static void SiliconSwap_CreatePlayerCursorSprite(void)
{
    struct SpriteTemplate TempSpriteTemplate = gDummySpriteTemplate;

    TempSpriteTemplate.tileTag = SILICONSWAP_SPRITETAG_CURSOR;
    TempSpriteTemplate.paletteTag = SILICONSWAP_PALTAG_CURSOR;
    TempSpriteTemplate.callback = SpriteCB_Cursor;

    u32 x = 0;
    u32 y = 0;
    u32 spriteId = CreateSprite(&TempSpriteTemplate, x, y, 0);

    gSprites[spriteId].oam.shape = SPRITE_SHAPE(32x32);
    gSprites[spriteId].oam.size = SPRITE_SIZE(32x32);
    gSprites[spriteId].oam.priority = 0;
    gSprites[spriteId].subpriority = 0;
    gSprites[spriteId].invisible = FALSE;
    SiliconSwap_SaveSpriteId(SILICONSWAP_SPRITEID_CURSOR_PLAYER,spriteId);
}

static enum BattleSide SiliconSwap_GetSideFromCursor(void)
{
    u32 position = SiliconSwap_GetCursorPosition();

    if (position < MAX_FRONTIER_PARTY_SIZE)
        return B_SIDE_PLAYER;
    else
        return B_SIDE_OPPONENT;
}

static u32 SiliconSwap_GetCursorXYFromPosition(u32 position, u32 axis)
{
    enum SiliconSwapStates initalState = (SiliconFrontier_ShouldFactoryResetParty()) ? SILICONSWAP_STATE_RESET_MESSAGE_PLAYER : SILICONSWAP_STATE_BATTLE_MESSAGE_PLAYER;

    if (initalState <= SILICONSWAP_STATE_RESET_COMPLETE)
        return conventionResetMonIconCoordinates[position][axis];

    enum BattleSide side = SiliconSwap_GetSideFromCursor();
    enum SiliconFrontierChallengeType challengeType = SiliconFrontier_GetLastChallengeTypeFromCurrentFacility();

    if (side == B_SIDE_OPPONENT)
        position -= 3;

    return conventionSwapMonIconCoordinates[side][challengeType][position][axis];
}

static void SiliconSwap_DisplayAllActualMons(void)
{
    for (u32 index = 0; index < SILICONSWAP_RESET_MON_COUNT; index++)
        SiliconSwap_DisplayActualMon(index);
}

static void SiliconSwap_DisplayActualMon(u32 index)
{
    u32 species = GetMonData(&sSiliconSwapState->actualMons[index], MON_DATA_SPECIES);
    u32 x = SiliconSwap_GetMonXYFromPosition(index, AXIS_X);
    u32 y = SiliconSwap_GetMonXYFromPosition(index, AXIS_Y);
    u32 spriteId = CreateMonIcon(species,SpriteCB_MonIcon,x,y,0,0);
    SiliconSwap_SaveSpriteId(SILICONSWAP_SPRITEID_MON_0 + index,spriteId);
}

static u32 SiliconSwap_GetMonXYFromPosition(u32 position, u32 axis)
{
    return conventionResetMonIconCoordinates[position][axis];
    return SiliconSwap_GetCursorXYFromPosition(position,axis);
}

static void SiliconSwap_DestroyMsgboxWindow(void)
{
    ClearDialogWindowAndFrameToTransparent(WIN_SILICONSWAP_MSGBOX,TRUE);
    ClearWindowCopyToVram(WIN_SILICONSWAP_MSGBOX_TOP);
}
