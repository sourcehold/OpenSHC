#include "../EditScenario.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/ScenarioTextIndex.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Map::Buildings::BuildingTypeShort;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C18E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004C1770
        void EditScenario::MenuItemActionHandler_General_CreateEventCallbackFunction(int action)
        {
            // zeroed on entry as in the original, which keeps it in ebx for the whole function
            int unitSelectionIndex = 0;
            // The original keeps the archer tribe in the action parameter's slot and the monk tribe in a stack local.
            dword monkTribeSlot;
            switch (action) {
            case OpenSHC::UI::Enums::STI_EVENTS:
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT);
                return;
            default:
                return;
            case OpenSHC::UI::Enums::STI_INVASION:
                DAT_MenuTextInputState.activateModalDialogAndClearText(
                    OpenSHC::UI::Enums::MMT_CREATE_OR_TRIGGER_INVASION);
                return;
            case OpenSHC::UI::Enums::STI_INVADE_NOW:
                // spawn the invasion, then close the dialog like Cancel
                DAT_MapPropertiesState.spawnInvasionEventAttackWave();
            case OpenSHC::UI::Enums::STI_CANCEL:
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            // the invasion dialog's choice of invader (crusaderArabian: 0 to 4)
            case OpenSHC::UI::Enums::STI_RAT:
            case OpenSHC::UI::Enums::STI_CRUSADER:
                DAT_MapPropertiesState.invasionEventContent.crusaderArabian = 0;
                return;
            case OpenSHC::UI::Enums::STI_SNAKE:
            case OpenSHC::UI::Enums::STI_ARABIAN:
                DAT_MapPropertiesState.invasionEventContent.crusaderArabian = 1;
                return;
            case OpenSHC::UI::Enums::STI_PIG:
                DAT_MapPropertiesState.invasionEventContent.crusaderArabian = 2;
                return;
            case OpenSHC::UI::Enums::STI_WOLF:
                DAT_MapPropertiesState.invasionEventContent.crusaderArabian = 3;
                return;
            case OpenSHC::UI::Enums::STI_OTHER:
                DAT_MapPropertiesState.invasionEventContent.crusaderArabian = 4;
                return;
            case OpenSHC::UI::Enums::STI_TRAVELING_FAIR:
                // three jugglers and two fire eaters
                DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID, SEC_RNG.currentNumber2 % 9,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState
                            .HeightLayer[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .tileEntry]),
                    OpenSHC::Map::Units::UT_JUGGLER);
                DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID, (SEC_RNG.currentNumber2 >> 3) % 9,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState
                            .HeightLayer[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .tileEntry]),
                    OpenSHC::Map::Units::UT_JUGGLER);
                DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID, (SEC_RNG.currentNumber2 >> 6) % 9,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState
                            .HeightLayer[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .tileEntry]),
                    OpenSHC::Map::Units::UT_JUGGLER);
                DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID, (SEC_RNG.currentNumber2 >> 9) % 9,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState
                            .HeightLayer[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .tileEntry]),
                    OpenSHC::Map::Units::UT_FIREEATER);
                DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.currentPlayerSlotID, (SEC_RNG.currentNumber2 >> 12) % 9,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState
                            .HeightLayer[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                    .tileEntry]),
                    OpenSHC::Map::Units::UT_FIREEATER);
                // "A 'Traveling Fair' has come to town, my Lord."
                DAT_VideoBikQueue.playEventVideoBik(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 1),
                    DAT_MissionAestheticsDefinedData.RandomEvent1VideoName, S_RANDOM_EVENTS1_WAV_005AA8EC);
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            case OpenSHC::UI::Enums::STI_RABBIT_EXPLOSION:
                // only with a hops or wheat farm; the success path falls into the close that both paths share
                if (DAT_TribesState.hasAvailableSpawnSlotForWildlifeOrMercs()
                    && (DAT_BuildingsState.findBuildingOfTypeForPlayer(
                            DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_HOPFARM)
                        || DAT_BuildingsState.findBuildingOfTypeForPlayer(
                            DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_WHEATFARM))) {
                    DAT_GameState.mapAndTime.eventCountdownRabbitInfestation = 1200;
                    DAT_TribesState.spawnRabbitAtFirstFreeSpawnPoint();
                    DAT_MinimapViewState.setSpawnMoment(
                        DAT_TribesState.lastRabbitSpawnX, DAT_TribesState.lastRabbitSpawnY);
                    // "Rabbits are breeding at an alarming rate Liege.  Our crops are threatened."
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 7),
                        DAT_MissionAestheticsDefinedData.RandomEvent7VideoName, (char*)s_Random_Events7_wav_005aa8d8);
                }
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            case OpenSHC::UI::Enums::STI_TREE_FUNGUS:
                DAT_LandscapeState.ageFourFifthsOfGrowingTrees();
                // "Sire, woodcutters report that the recent drought has killed off many trees."
                DAT_VideoBikQueue.playEventVideoBik(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 6),
                    DAT_MissionAestheticsDefinedData.RandomEvent6VideoName, S_RANDOM_EVENTS6_WAV_005AA8C4);
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            case OpenSHC::UI::Enums::STI_MARRIAGE:
                DAT_GameState.mapAndTime.isLadyEnabled = 1;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].eventMarriageCountdown = 12;
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity > 10000) {
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity = 10000;
                }
                // "The people rejoice at your forthcoming marriage, Sire."
                DAT_VideoBikQueue.playEventVideoBik(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 12),
                    DAT_MissionAestheticsDefinedData.RandomEvent12VideoName, S_RANDOM_EVENTS12_WAV_005AA8B0);
                DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_CHAPEL_BELL);
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            case OpenSHC::UI::Enums::STI_JESTER:
                DAT_GameState.mapAndTime.isJesterEnabled = 1;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].eventJesterCountdown = 48;
                if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity > 10000) {
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity = 10000;
                }
                // "A Jester has arrived at the castle Liege.  I have taken the liberty of offering him employment."
                DAT_VideoBikQueue.playEventVideoBik(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 13),
                    DAT_MissionAestheticsDefinedData.RandomEvent13VideoName, S_RANDOM_EVENTS13_WAV_005AA89C);
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            // the events with a strength: open the slider dialog, the event happens on its OK button
            case OpenSHC::UI::Enums::STI_PLAGUE:
            case OpenSHC::UI::Enums::STI_LION_ATTACK:
            case OpenSHC::UI::Enums::STI_BANDITS:
            case OpenSHC::UI::Enums::STI_ARCHERS:
            case OpenSHC::UI::Enums::STI_FIRE:
                DAT_MapPropertiesState.invasionEventContent.triggeredEventType = action;
                DAT_MapPropertiesState.invasionEventContent.triggeredEventStrength = 1;
                switch (action) {
                case OpenSHC::UI::Enums::STI_BANDITS:
                case OpenSHC::UI::Enums::STI_ARCHERS:
                    DAT_MapPropertiesState.invasionEventContent.triggeredEventStrengthLimit = 50;
                    break;
                case OpenSHC::UI::Enums::STI_PLAGUE:
                case OpenSHC::UI::Enums::STI_LION_ATTACK:
                case OpenSHC::UI::Enums::STI_FIRE:
                    DAT_MapPropertiesState.invasionEventContent.triggeredEventStrengthLimit = 10;
                    break;
                }
                DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT_SLIDER);
                return;
            case OpenSHC::UI::Enums::STI_OK:
                // the slider dialog: trigger the chosen event with the slider's strength
                switch (DAT_MapPropertiesState.invasionEventContent.triggeredEventType) {
                case OpenSHC::UI::Enums::STI_PLAGUE: {
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].eventPlagueCountdown = 24;
                    int const popularity
                        = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity;
                    if (popularity > 6000) {
                        DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity
                            = (popularity - 6000) / 2 + 6000;
                    }
                    DAT_GameState.spawnPoisonCloudsAtRandomStorageOrArmyBuilding(
                        DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_MapPropertiesState.invasionEventContent.triggeredEventStrength);
                    // "Plague has descended on our castle your lordship."
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 2),
                        DAT_MissionAestheticsDefinedData.RandomEvent2VideoName, S_RANDOM_EVENTS2_WAV_005AA888);
                    break;
                }
                case OpenSHC::UI::Enums::STI_LION_ATTACK: {
                    dword spawnX;
                    uint spawnY;
                    if (!DAT_TribesState.findRecentOrSignpostSpawnLocation(&spawnX, &spawnY)
                        || !DAT_ViewportRenderState.xyAreValid(spawnX, spawnY)) {
                        break;
                    }
                    int const playerID = DAT_GameSynchronyState.currentPlayerSlotID;
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].eventLionsCountdown = 12;
                    int const popularity = DAT_GameState.playerDataArray[playerID].popularity;
                    if (popularity > 6000) {
                        DAT_GameState.playerDataArray[playerID].popularity = (popularity - 6000) / 2 + 6000;
                    }
                    for (int lion = 0; lion < DAT_MapPropertiesState.invasionEventContent.triggeredEventStrength;
                        ++lion) {
                        DAT_TribesState.findRecentOrSignpostSpawnLocation(&spawnX, &spawnY);
                        dword const lionTribe = DAT_TribesState.createAnimal(OpenSHC::Map::M_MAPPER_LION, spawnX,
                            spawnY,
                            DAT_TileMapState
                                .HeightLayer[DAT_ViewportRenderState.translationMatrix[spawnY].addXgetTile + spawnX]);
                        DAT_MinimapViewState.setSpawnMoment(spawnX, spawnY);
                        DAT_TribesState.tribes[lionTribe].unknownBool02 = 0;
                        DAT_TribesState.tribes[lionTribe].isEnraged = 1;
                    }
                    // "I have alarming reports that lions are abroad in the land. People are scared my Lord."
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 8),
                        DAT_MissionAestheticsDefinedData.RandomEvent8VideoName, S_RANDOM_EVENTS8_WAV_005AA874);
                    break;
                }
                case OpenSHC::UI::Enums::STI_BANDITS: {
                    // the bandits attack as an invasion wave of player 8
                    if (!DAT_GameState.hasAnySignpost()) {
                        break;
                    }
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].eventBanditsCountdown
                        = 16;
                    ++DAT_TroopValueState.attackInfo.inv_count;
                    if (DAT_TroopValueState.attackInfo.inv_count >= 50) {
                        DAT_TroopValueState.attackInfo.inv_count = 1;
                    }
                    DAT_TroopValueState.initializeAttackWaveSlot(DAT_TroopValueState.attackInfo.inv_count, 0);
                    DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[DAT_TroopValueState.attackInfo.inv_count]
                        = 8;
                    int const signpost = DAT_GameState.pickRandomAccessibleSignpostEntry();
                    dword const tribeID = DAT_TribesState.createTribeWithSpawnedUnit(0,
                        OpenSHC::AI::Tribes::AITT_MACEMEN, DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState.mapAndTime.signpostEntryData[signpost].y, 8, OpenSHC::Map::Units::UT_E_MACE,
                        DAT_MapPropertiesState.invasionEventContent.triggeredEventStrength + 1);
                    DAT_MinimapViewState.setSpawnMoment(DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState.mapAndTime.signpostEntryData[signpost].y);
                    // a for-loop over the tribe's size changes the registers (the original keeps ULS_NORMAL in ebx)
                    if (DAT_TribesState.tribes[tribeID].size > 0) {
                        short tribeSize;
                        do {
                            int const unitID = DAT_TribesState.getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                            tribeSize = DAT_TribesState.tribes[tribeID].size;
                            ++unitSelectionIndex;
                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 5;
                            DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (unitSelectionIndex < tribeSize);
                    }
                    // "Bandits are operating near the castle Lordship."
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 9),
                        DAT_MissionAestheticsDefinedData.RandomEvent9VideoName, S_RANDOM_EVENTS9_WAV_005AA860);
                    break;
                }
                case OpenSHC::UI::Enums::STI_ARCHERS: {
                    // outlaw archers and a monk join the player and walk to the keep
                    if (!DAT_GameState.hasAnySignpost()) {
                        break;
                    }
                    int const signpost = DAT_GameState.pickRandomAccessibleSignpostEntry();
                    dword const archerTribe = DAT_TribesState.spawnUnitsAroundLocation(
                        OpenSHC::AI::Tribes::AITT_ARCHERS, DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState.mapAndTime.signpostEntryData[signpost].y,
                        DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Map::Units::UT_E_ARCHER,
                        DAT_MapPropertiesState.invasionEventContent.triggeredEventStrength);
                    action = archerTribe;
                    dword const monkTribe
                        = DAT_TribesState.spawnUnitsAroundLocation(OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                            DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                            DAT_GameState.mapAndTime.signpostEntryData[signpost].y,
                            DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Map::Units::UT_E_MONK, 1);
                    monkTribeSlot = monkTribe;
                    DAT_MinimapViewState.setSpawnMoment(DAT_GameState.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState.mapAndTime.signpostEntryData[signpost].y);
                    DAT_TribesState.tribes[archerTribe].pendingScatterMove = 0;
                    int i = 0;
                    DAT_TribesState.tribes[monkTribe].pendingScatterMove = 0;
                    short tribeSize;
                    // a for-loop over the tribe's size changes the registers (the original keeps ULS_NORMAL in ebx)
                    if (DAT_TribesState.tribes[archerTribe].size > 0) {
                        do {
                            int const unitID = DAT_TribesState.getUnitIDForIndexInTribe(action, i);
                            tribeSize = DAT_TribesState.tribes[archerTribe].size;
                            ++i;
                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 8;
                            DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (i < tribeSize);
                    }
                    i = 0;
                    if (DAT_TribesState.tribes[monkTribe].size > 0) {
                        do {
                            int const unitID = DAT_TribesState.getUnitIDForIndexInTribe(monkTribeSlot, i);
                            tribeSize = DAT_TribesState.tribes[monkTribe].size;
                            ++i;
                            DAT_UnitsState.units[unitID].calculatedOwnerPlayerIndex = 8;
                            DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (i < tribeSize);
                    }
                    int const keepID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                                           .id;
                    if (keepID > 0) {
                        // the tile in front of the keep's entrance
                        BuildingTypeShort const keepType = DAT_BuildingsState.buildings[keepID].buildingType;
                        uint targetX = 0;
                        uint targetY = 0;
                        if (keepType == OpenSHC::Map::Buildings::BT_MANORHOUSE) {
                            targetX = DAT_BuildingsState.buildings[keepID].x + 3;
                            targetY = DAT_BuildingsState.buildings[keepID].y + 8;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_STONEKEEP) {
                            targetX = DAT_BuildingsState.buildings[keepID].x + 3;
                            targetY = DAT_BuildingsState.buildings[keepID].y + 3;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_STRONGHOLD) {
                            targetX = DAT_BuildingsState.buildings[keepID].x + 3;
                            targetY = DAT_BuildingsState.buildings[keepID].y + 3;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_KEEPFOUR) {
                            targetX = DAT_BuildingsState.buildings[keepID].x + 4;
                            targetY = DAT_BuildingsState.buildings[keepID].y + 4;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                            targetX = DAT_BuildingsState.buildings[keepID].x + 5;
                            targetY = DAT_BuildingsState.buildings[keepID].y + 5;
                        }
                        DAT_TribesState.giveTribeMoveInstruction(
                            action, targetX, targetY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                        DAT_TribesState.giveTribeMoveInstruction(
                            monkTribeSlot, targetX, targetY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                    }
                    // "Some outlaws from the woods have returned to our cause, my lord."
                    DAT_VideoBikQueue.playEventVideoBik(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 11),
                        DAT_MissionAestheticsDefinedData.RandomEvent11VideoName, S_RANDOM_EVENTS11_WAV_005AA84C);
                    break;
                }
                case OpenSHC::UI::Enums::STI_FIRE:
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].eventFireCountdown = 8;
                    DAT_BuildingsState.spreadFireRandomlyToBuildings(DAT_GameSynchronyState.currentPlayerSlotID,
                        DAT_MapPropertiesState.invasionEventContent.triggeredEventStrength);
                    if (DAT_BuildingsState.findFirstBuildingOfType(
                            DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_WELL)) {
                        // "A fire has broken out in the castle!"
                        DAT_VideoBikQueue.playEventVideoBik(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 15),
                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName, S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    } else if (DAT_BuildingsState.findFirstBuildingOfType(
                                   DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_WATERPOT)) {
                        // "A fire has broken out in the castle!"
                        DAT_VideoBikQueue.playEventVideoBik(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 15),
                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName, S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    } else {
                        // "There is fire in the castle and we have not built any wells   my Liege!"
                        DAT_VideoBikQueue.playEventVideoBik(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_ACTION, 17),
                            DAT_MissionAestheticsDefinedData.RandomEvent15VideoName, S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    }
                    break;
                default:
                    break;
                }
                DAT_MenuTextInputState.clearAnyOtherModalDialogs();
                return;
            }
        }

    }
}
}
