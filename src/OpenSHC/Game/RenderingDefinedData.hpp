/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/RenderingDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/Game/Skirmish/StartingResourceStructureInt.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/UI/MenuIDMenuElementAddressPair.hpp"
#include "OpenSHC/UI/MenuItem.hpp"
#include "OpenSHC/UI/TextMessageBLLookupStruct.hpp"
#include "OpenSHC/UI/UC.hpp"

namespace OpenSHC {
namespace Game {

    using OpenSHC::Game::Skirmish::StartingResourceStructureInt;
    using OpenSHC::Map::Units::UnitTypeInt;
    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::UI::MenuIDMenuElementAddressPair;
    using OpenSHC::UI::MenuItem;
    using OpenSHC::UI::TextMessageBLLookupStruct;
    using OpenSHC::UI::UC;

#pragma pack(push, 1)
    // SIZE: 0x00052780 in the original; the offsets below are its. Crusader Extreme has other numbers of items in five
    // menus, five more in all: 0x00052910.
    typedef struct RenderingDefinedData {

        char MalePeasantSFXNames[128][32]; // 0x00000000 length: 4096
        char FemalePeasantSFXNames[128][32]; // 0x00001000 length: 4096
        UC UCArray[292]; // 0x00002000 length: 144832
        MenuItem MenuItems_Unknown_ManyThings[1]; // 0x000255C0 length: 80
        MenuItem MenuItems_IntroLogos[2]; // 0x00025610 length: 160
        MenuItem MenuItems_IntroVideo[1]; // 0x000256B0 length: 80
        MenuItem MenuItems_StartEnterName[1]; // 0x00025700 length: 80
#ifdef OPENSHC_CJK
        // the notice the CJK versions show (MVT_UNKNOWN_60)
        MenuItem MenuItems_Unknown60[4];
#endif
#ifdef OPENSHC_EXTREME
        MenuItem MenuItems_MainMenu[10];
#else
        MenuItem MenuItems_MainMenu[13]; // 0x00025750 length: 1040
#endif
        MenuItem MenuItems_HistoricCampaignSelect[9]; // 0x00025B60 length: 720
        MenuItem MenuItems_UnusedEconomicGametypeSelect[8]; // 0x00025E30 length: 640
#ifdef OPENSHC_EXTREME
        MenuItem MenuItems_CustomScenarios[7];
#else
        MenuItem MenuItems_CustomScenarios[8]; // 0x000260B0 length: 640
#endif
        MenuItem MenuItems_UnusedSomeMissionStartUnk[4]; // 0x00026330 length: 320
        MenuItem MenuItems_HistoricMissionSelect[10]; // 0x00026470 length: 800
        MenuItem MenuItems_UnusedEconomicMissionSelect[11]; // 0x00026790 length: 880
        MenuItem MenuItems_UnusedSetName[5]; // 0x00026B00 length: 400
        MenuItem MenuItems_UnusedOldTitleMenu[4]; // 0x00026C90 length: 320
        MenuItem MenuItems_LobbyMenu[93]; // 0x00026DD0 length: 7440
        MenuItem MenuItems_SkirmishConnectionOptions[5]; // 0x00028AE0 length: 400
#ifdef OPENSHC_EXTREME
        MenuItem MenuItems_SkirmishPlayOptions[11];
#else
        MenuItem MenuItems_SkirmishPlayOptions[9]; // 0x00028C70 length: 720
#endif
        MenuItem MenuItems_SendMapTo[4]; // 0x00028F40 length: 320
        MenuItem MenuItems_ReceiveMapFrom[3]; // 0x00029080 length: 240
        MenuItem MenuItems_UnusedSelectRandomNumberOfEnemies[9]; // 0x00029170 length: 720
        MenuItem MenuItems_ChooseRandomNumberOfEnemies[11]; // 0x00029440 length: 880
#ifdef OPENSHC_EXTREME
        MenuItem MenuItems_SelectCrusade[5];
#else
        MenuItem MenuItems_SelectCrusade[6]; // 0x000297B0 length: 480
#endif
        MenuItem MenuItems_BasicAiLordSelect[11]; // 0x00029990 length: 880
        MenuItem MenuItems_ExtendedAiLordSelect[19]; // 0x00029D00 length: 1520
        MenuItem MenuItems_Roundtable[25]; // 0x0002A2F0 length: 2000
        MenuItem MenuItems_OverlaySlider[3]; // 0x0002AAC0 length: 240
        MenuItem MenuItems_UnusedWinCondition[13]; // 0x0002ABB0 length: 1040
        MenuItem MenuItems_SingleplayerMapChoice[46]; // 0x0002AFC0 length: 3680
        MenuItem MenuItems_MapEditorProperties[16]; // 0x0002BE20 length: 1280
        MenuItem MenuItems_NewMapMaptype[8]; // 0x0002C320 length: 640
        MenuItem MenuItems_NewMapMapsize[7]; // 0x0002C5A0 length: 560
        MenuItem MenuItems_UnusedChooseAvailableKeeps[14]; // 0x0002C7D0 length: 1120
        MenuItem MenuItems_UnusedChooseGameType[9]; // 0x0002CC30 length: 720
        MenuItem MenuItems_UnusedCreateSiege[10]; // 0x0002CF00 length: 800
        MenuItem MenuItems_Unknown26CampaignRelatedUnk[1]; // 0x0002D220 length: 80
        MenuItem MenuItems_Unknown27CampaignUnk[3]; // 0x0002D270 length: 240
        MenuItem MenuItems_UnusedExtremeAd[1]; // 0x0002D360 length: 80
        MenuItem MenuItems_HistoricCampaignIntroAndMissionPicture[1]; // 0x0002D3B0 length: 80
        MenuItem MenuItems_HistoricCampaignOutroAndMissionIntro[1]; // 0x0002D400 length: 80
        MenuItem MenuItems_ScenarioDescription[12]; // 0x0002D450 length: 960
        MenuItem MenuItems_CrusadeMissionIntro[4]; // 0x0002D810 length: 320
        MenuItem MenuItems_CrusadeMap[7]; // 0x0002D950 length: 560
        MenuItem MenuItems_RankingGames[28]; // 0x0002DB80 length: 2240
        MenuItem MenuItems_CrusadeEndscreen[3]; // 0x0002E440 length: 240
        MenuItem MenuItems_MissionFinishedTransition[61]; // 0x0002E530 length: 4880
        MenuItem MenuItems_GameLostUnk[61]; // 0x0002F840 length: 4880
#ifdef OPENSHC_CJK
        MenuItem MenuItems_ChooseNetworkServiceProvider[36];
#else
        MenuItem MenuItems_ChooseNetworkServiceProvider[37]; // 0x00030B50 length: 2960
#endif
        MenuItem MenuItems_FindingNetworkSessions[20]; // 0x000316E0 length: 1600
        MenuItem MenuItems_WaitingForHost[4]; // 0x00031D20 length: 320
        MenuItem MenuItems_BuildMenu[297]; // 0x00031E60 length: 23760
        MenuItem MenuItems_BuildingAndStatusMenu[295]; // 0x00037B30 length: 23600
        MenuItem MenuItems_PauseMenu[10]; // 0x0003D760 length: 800
        MenuItem MenuItems_PauseMenuOptions[6]; // 0x0003DA80 length: 480
        MenuItem MenuItems_MainMenuOptions[10]; // 0x0003DC60 length: 800
        MenuItem MenuItems_GameplayOptions[8]; // 0x0003DF80 length: 640
        MenuItem MenuItems_VideoOptions[10]; // 0x0003E200 length: 800
        MenuItem MenuItems_SoundOptions[16]; // 0x0003E520 length: 1280
        MenuItem MenuItems_IdentityOptions[11]; // 0x0003EA20 length: 880
        MenuItem MenuItems_EnterTitleOnGameStart[5]; // 0x0003ED90 length: 400
        MenuItem MenuItems_NetworkOptions[3]; // 0x0003EF20 length: 240
        MenuItem MenuItems_LoadMap[27]; // 0x0003F010 length: 2160
        MenuItem MenuItems_SaveMap[29]; // 0x0003F880 length: 2320
        MenuItem MenuItem_YesNoDialog[4]; // 0x00040190 length: 320
        MenuItem MenuItems_QuitDialog[4]; // 0x000402D0 length: 320
        MenuItem MenuItems_DeleteGameRecord[4]; // 0x00040410 length: 320
#ifdef OPENSHC_EXTREME
        MenuItem MenuItems_TacticalPowerBar[10];
#else
        MenuItem MenuItems_TacticalPowerBar[2]; // 0x00040550 length: 160
#endif
        MenuItem MenuItems_ProgressBarBox[2]; // 0x000405F0 length: 160
        MenuItem MenuItems_Chat[45]; // 0x00040690 length: 3600
        MenuItem MenuItems_Allies[17]; // 0x000414A0 length: 1360
        MenuItem MenuItem_AlliesOrder[12]; // 0x000419F0 length: 960
        MenuItem MenuItems_AlliesRequestGoods[32]; // 0x00041DB0 length: 2560
        MenuItem MenuItems_AlliesSendGoods[32]; // 0x000427B0 length: 2560
        MenuItem MenuItems_GreatestLord[7]; // 0x000431B0 length: 560
        MenuItem MenuItems_OnlineQuitGame[5]; // 0x000433E0 length: 400
        MenuItem MenuItems_OnlineVoteQuitGame[4]; // 0x00043570 length: 320
        MenuItem MenuItems_DebugModals[2]; // 0x000436B0 length: 160
        MenuItem MenuItems_DisplayAiLordMessage[1]; // 0x00043750 length: 80
        MenuItem MenuItems_TutorialBox[4]; // 0x000437A0 length: 320
        MenuItem MenuItems_TutorialBoxWithLeave[5]; // 0x000438E0 length: 400
        MenuItem MenuItems_UnusedHelpTextEditor[33]; // 0x00043A70 length: 2640
        MenuItem MenuItems_BuildingHelpText[9]; // 0x000444C0 length: 720
        MenuItem MenuItems_InGameHelpText[9]; // 0x00044790 length: 720
        MenuItem MenuItems_DisplayScenarioHelpText[8]; // 0x00044A60 length: 640
        MenuItem MenuItems_Credits[1]; // 0x00044CE0 length: 80
        MenuItem MenuItems_MapDescriptionEditor[12]; // 0x00044D30 length: 960
        MenuItem MenuItems_UnusedDemoBuyItScreen[6]; // 0x000450F0 length: 480
        MenuItem MenuItems_EditorMapTypeQuickChange[8]; // 0x000452D0 length: 640
        MenuItem MenuItems_Empty10[1]; // 0x00045550 length: 80
        MenuItem MenuItems_Empty11[1]; // 0x000455A0 length: 80
        MenuItem MenuItems_Menu_MapEditorLandscaping[100]; // 0x000455F0 length: 8000
        MenuItem MenuItems_EditScenario[44]; // 0x00047530 length: 3520
        MenuItem MenuItems_UnusedChooseMessageBox[21]; // 0x000482F0 length: 1680
        MenuItem MenuItems_TraderSettings[23]; // 0x00048980 length: 1840
        MenuItem MenuItems_StartGoods[23]; // 0x000490B0 length: 1840
        MenuItem MenuItems_UnusedSiegeAttackingForceUnk[21]; // 0x000497E0 length: 1680
        MenuItem MenuItems_NewInvasion[37]; // 0x00049E70 length: 2960
        MenuItem MenuItems_UnusedCreateTimedMessageEvent[36]; // 0x0004AA00 length: 2880
        MenuItem MenuItems_NewEvent[9]; // 0x0004B540 length: 720
        MenuItem MenuItems_NewEventCondition[50]; // 0x0004B810 length: 4000
        MenuItem MenuItems_NewEventAction[28]; // 0x0004C7B0 length: 2240
        MenuItem MenuItems_UnusedCreateMessageEvent[32]; // 0x0004D070 length: 2560
        MenuItem MenuItems_BuildingAvailability[66]; // 0x0004DA70 length: 5280
        MenuItem MenuItems_DisableEuroTroops[10]; // 0x0004EF10 length: 800
        MenuItem MenuItems_DisableArabTroops[10]; // 0x0004F230 length: 800
        MenuItem MenuItems_DisableWeapon[9]; // 0x0004F550 length: 720
        MenuItem MenuItems_TriggerInvasion[33]; // 0x0004F820 length: 2640
        MenuItem MenuItems_TriggerEventOrInvasion[5]; // 0x00050270 length: 400
        MenuItem MenuItems_TriggerEvent[13]; // 0x00050400 length: 1040
        MenuItem MenuItems_TriggerEventSlider[5]; // 0x00050810 length: 400
        MenuIDMenuElementAddressPair MenuViewIDMenuMapping[51]; // 0x000509A0 length: 408
        TextMessageBLLookupStruct TextMessageLookupTable[422]; // 0x00050B38 length: 6752
        int selectionSlotUnitTextOffsets[27]; // 0x00052598 length: 108
        uint ColorTable1[9]; // 0x00052604 length: 36
        int WeaponResourceFlags[25]; // 0x00052628 length: 100
        BGR24 ColorArray[9]; // 0x0005268C length: 36
        int FoodResourceFlags[25]; // 0x000526B0 length: 100
        undefined1 padding_0x52714[4]; // 0x00052714 length: 4
        int RawResourceFlags[25]; // 0x00052718 length: 100
        undefined1 padding_0x5277c[4]; // 0x0005277C length: 4

    } RenderingDefinedData;
#pragma pack(pop)

#if defined(OPENSHC_EXTREME) && defined(OPENSHC_CJK)
    static_assert_cpp98_obj(sizeof(RenderingDefinedData) == 337792 + 8 * sizeof(MenuItem), RenderingDefinedData);
#elif defined(OPENSHC_EXTREME)
    static_assert_cpp98_obj(sizeof(RenderingDefinedData) == 337792 + 5 * sizeof(MenuItem), RenderingDefinedData);
#elif defined(OPENSHC_CJK)
    // the CJK versions: the four items of the notice's menu, one item less in the network provider menu
    static_assert_cpp98_obj(sizeof(RenderingDefinedData) == 337792 + 3 * sizeof(MenuItem), RenderingDefinedData);
#else
    static_assert_cpp98_obj(sizeof(RenderingDefinedData) == 337792, RenderingDefinedData);
#endif
} // namespace Game
} // namespace OpenSHC
