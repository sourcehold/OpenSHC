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

        // FUNCTION: STRONGHOLDCRUSADER 0x004C1770
        void EditScenario::MenuItemActionHandler_General_CreateEventCallbackFunction(int action, ...)
        {
            // zeroed on entry as in the original, which keeps it in ebx for the whole function
            int unitSelectionIndex = 0;
            // The original keeps the archer tribe in the action parameter's slot and the monk tribe in a stack local.
            dword monkTribeSlot;
            switch (action) {
            case OpenSHC::UI::Enums::STI_EVENTS:
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                    DAT_MenuTextInputState::ptr)(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT);
                return;
            default:
                return;
            case OpenSHC::UI::Enums::STI_INVASION:
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                    DAT_MenuTextInputState::ptr)(OpenSHC::UI::Enums::MMT_CREATE_OR_TRIGGER_INVASION);
                return;
            case OpenSHC::UI::Enums::STI_INVADE_NOW:
                // spawn the invasion, then close the dialog like Cancel
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::MapPropertiesState_Func::spawnInvasionEventAttackWave, DAT_MapPropertiesState::ptr)();
            case OpenSHC::UI::Enums::STI_CANCEL:
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            // the invasion dialog's choice of invader (crusaderArabian: 0 to 4)
            case OpenSHC::UI::Enums::STI_RAT:
            case OpenSHC::UI::Enums::STI_CRUSADER:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 0;
                return;
            case OpenSHC::UI::Enums::STI_SNAKE:
            case OpenSHC::UI::Enums::STI_ARABIAN:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 1;
                return;
            case OpenSHC::UI::Enums::STI_PIG:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 2;
                return;
            case OpenSHC::UI::Enums::STI_WOLF:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 3;
                return;
            case OpenSHC::UI::Enums::STI_OTHER:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 4;
                return;
            case OpenSHC::UI::Enums::STI_TRAVELING_FAIR:
                // three jugglers and two fire eaters
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, SEC_RNG::instance.currentNumber2 % 9,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry]),
                    OpenSHC::Map::Units::UT_JUGGLER);
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, (SEC_RNG::instance.currentNumber2 >> 3) % 9,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry]),
                    OpenSHC::Map::Units::UT_JUGGLER);
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, (SEC_RNG::instance.currentNumber2 >> 6) % 9,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry]),
                    OpenSHC::Map::Units::UT_JUGGLER);
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, (SEC_RNG::instance.currentNumber2 >> 9) % 9,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry]),
                    OpenSHC::Map::Units::UT_FIREEATER);
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, (SEC_RNG::instance.currentNumber2 >> 12) % 9,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry]),
                    OpenSHC::Map::Units::UT_FIREEATER);
                // "A 'Traveling Fair' has come to town, my Lord."
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 1),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent1VideoName, S_RANDOM_EVENTS1_WAV_005AA8EC);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case OpenSHC::UI::Enums::STI_RABBIT_EXPLOSION:
                // only with a hops or wheat farm
                if (!MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::hasAvailableSpawnSlotForWildlifeOrMercs,
                        DAT_TribesState::ptr)()
                    || (!MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                            DAT_BuildingsState::ptr)(
                            DAT_GameSynchronyState::instance.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_HOPFARM)
                        && !MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::findBuildingOfTypeForPlayer,
                            DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            OpenSHC::Map::Buildings::BT_WHEATFARM))) {
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                    return;
                }
                DAT_GameState::instance.mapAndTime.eventCountdownRabbitInfestation = 1200;
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::Units::TribesState_Func::spawnRabbitAtFirstFreeSpawnPoint, DAT_TribesState::ptr)();
                MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                    DAT_TribesState::instance.unknownX_01, DAT_TribesState::instance.unknownY_01);
                // "Rabbits are breeding at an alarming rate Liege.  Our crops are threatened."
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 7),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent7VideoName, S_RANDOM_EVENTS7_WAV_005AA8D8);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case OpenSHC::UI::Enums::STI_TREE_FUNGUS:
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::LandscapeState_Func::ageFourFifthsOfGrowingTrees, DAT_LandscapeState::ptr)();
                // "Sire, woodcutters report that the recent drought has killed off many trees."
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 6),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent6VideoName, S_RANDOM_EVENTS6_WAV_005AA8C4);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case OpenSHC::UI::Enums::STI_MARRIAGE:
                DAT_GameState::instance.mapAndTime.unitLadyRelated = 1;
                DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                    .eventMarriageCountdown = 12;
                if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .popularity
                    > 10000) {
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .popularity = 10000;
                }
                // "The people rejoice at your forthcoming marriage, Sire."
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 12),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent12VideoName, S_RANDOM_EVENTS12_WAV_005AA8B0);
                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk, DAT_SFXState::ptr)(
                    OpenSHC::Audio::SFX::SEID_CHAPEL_BELL);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case OpenSHC::UI::Enums::STI_JESTER:
                DAT_GameState::instance.mapAndTime.unitJesterRelated = 1;
                DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                    .eventJesterCountdown = 48;
                if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .popularity
                    > 10000) {
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .popularity = 10000;
                }
                // "A Jester has arrived at the castle Liege.  I have taken the liberty of offering him employment."
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 13),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent13VideoName, S_RANDOM_EVENTS13_WAV_005AA89C);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            // the events with a strength: open the slider dialog, the event happens on its OK button
            case OpenSHC::UI::Enums::STI_PLAGUE:
            case OpenSHC::UI::Enums::STI_LION_ATTACK:
            case OpenSHC::UI::Enums::STI_BANDITS:
            case OpenSHC::UI::Enums::STI_ARCHERS:
            case OpenSHC::UI::Enums::STI_FIRE:
                DAT_MapPropertiesState::instance.invasionEventContent.field_0xa0 = action;
                DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8 = 1;
                switch (action) {
                case OpenSHC::UI::Enums::STI_BANDITS:
                case OpenSHC::UI::Enums::STI_ARCHERS:
                    DAT_MapPropertiesState::instance.invasionEventContent.field_0xa4 = 50;
                    break;
                case OpenSHC::UI::Enums::STI_PLAGUE:
                case OpenSHC::UI::Enums::STI_LION_ATTACK:
                case OpenSHC::UI::Enums::STI_FIRE:
                    DAT_MapPropertiesState::instance.invasionEventContent.field_0xa4 = 10;
                    break;
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                    DAT_MenuTextInputState::ptr)(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT_SLIDER);
                return;
            case OpenSHC::UI::Enums::STI_OK:
                // the slider dialog: trigger the chosen event with the slider's strength
                switch (DAT_MapPropertiesState::instance.invasionEventContent.field_0xa0) {
                case OpenSHC::UI::Enums::STI_PLAGUE: {
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventPlagueCountdown = 24;
                    int const popularity
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .popularity;
                    if (popularity > 6000) {
                        DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .popularity = (popularity - 6000) / 2 + 6000;
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Game::GameStateStructures_Func::spawnPoisonCloudsAtRandomStorageOrArmyBuilding,
                        DAT_GameState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                        DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8);
                    // "Plague has descended on our castle your lordship."
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 2),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent2VideoName,
                        S_RANDOM_EVENTS2_WAV_005AA888);
                    break;
                }
                case OpenSHC::UI::Enums::STI_LION_ATTACK: {
                    dword spawnX;
                    uint spawnY;
                    if (!MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                            DAT_TribesState::ptr)(&spawnX, &spawnY)
                        || !MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                            DAT_ViewportRenderState::ptr)(spawnX, spawnY)) {
                        break;
                    }
                    int const playerID = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventLionsCountdown = 12;
                    int const popularity = DAT_GameState::instance.playerDataArray[playerID].popularity;
                    if (popularity > 6000) {
                        DAT_GameState::instance.playerDataArray[playerID].popularity = (popularity - 6000) / 2 + 6000;
                    }
                    for (int lion = 0; lion < DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8;
                        ++lion) {
                        MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                            DAT_TribesState::ptr)(&spawnX, &spawnY);
                        dword const lionTribe = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::createAnimal,
                            DAT_TribesState::ptr)(OpenSHC::Map::M_MAPPER_LION, spawnX, spawnY,
                            DAT_TileMapState::instance
                                .HeightLayer[DAT_ViewportRenderState::instance.translationMatrix[spawnY].addXgetTile
                                    + spawnX]);
                        MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment,
                            DAT_MinimapViewState::ptr)(spawnX, spawnY);
                        DAT_TribesState::instance.tribes[lionTribe].unknownBool02 = 0;
                        DAT_TribesState::instance.tribes[lionTribe].unknownBool01 = 1;
                    }
                    // "I have alarming reports that lions are abroad in the land. People are scared my Lord."
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 8),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent8VideoName,
                        S_RANDOM_EVENTS8_WAV_005AA874);
                    break;
                }
                case OpenSHC::UI::Enums::STI_BANDITS: {
                    // the bandits attack as an invasion wave of player 8
                    if (!MACRO_CALL_MEMBER(
                            OpenSHC::Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)()) {
                        break;
                    }
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventBanditsCountdown = 16;
                    ++DAT_TroopValueState::instance.attackInfo.inv_count;
                    if (DAT_TroopValueState::instance.attackInfo.inv_count >= 50) {
                        DAT_TroopValueState::instance.attackInfo.inv_count = 1;
                    }
                    MACRO_CALL_MEMBER(OpenSHC::Map::Units::TroopValueState_Func::initializeAttackWaveSlot,
                        DAT_TroopValueState::ptr)(DAT_TroopValueState::instance.attackInfo.inv_count, 0);
                    DAT_TroopValueState::instance.attackInfo
                        .attackWavePlayerIDArray[DAT_TroopValueState::instance.attackInfo.inv_count] = 8;
                    int const signpost
                        = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                            DAT_GameState::ptr)();
                    dword const tribeID
                        = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                            DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_MACEMEN,
                            DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                            DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y, 8,
                            OpenSHC::Map::Units::UT_E_MACE,
                            DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8 + 1);
                    MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y);
                    // a for-loop over the tribe's size changes the registers (the original keeps ULS_NORMAL in ebx)
                    if (DAT_TribesState::instance.tribes[tribeID].size > 0) {
                        short tribeSize;
                        do {
                            int const unitID
                                = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    DAT_TribesState::ptr)(tribeID, unitSelectionIndex);
                            tribeSize = DAT_TribesState::instance.tribes[tribeID].size;
                            ++unitSelectionIndex;
                            DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex = 5;
                            DAT_UnitsState::instance.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (unitSelectionIndex < tribeSize);
                    }
                    // "Bandits are operating near the castle Lordship."
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 9),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent9VideoName,
                        S_RANDOM_EVENTS9_WAV_005AA860);
                    break;
                }
                case OpenSHC::UI::Enums::STI_ARCHERS: {
                    // outlaw archers and a monk join the player and walk to the keep
                    if (!MACRO_CALL_MEMBER(
                            OpenSHC::Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)()) {
                        break;
                    }
                    int const signpost
                        = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                            DAT_GameState::ptr)();
                    dword const archerTribe
                        = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::spawnUnitsAroundLocation,
                            DAT_TribesState::ptr)(OpenSHC::AI::Tribes::AITT_ARCHERS,
                            DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                            DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y,
                            DAT_GameSynchronyState::instance.currentPlayerSlotID, OpenSHC::Map::Units::UT_E_ARCHER,
                            DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8);
                    action = archerTribe;
                    dword const monkTribe
                        = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::spawnUnitsAroundLocation,
                            DAT_TribesState::ptr)(OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                            DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                            DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y,
                            DAT_GameSynchronyState::instance.currentPlayerSlotID, OpenSHC::Map::Units::UT_E_MONK, 1);
                    monkTribeSlot = monkTribe;
                    MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y);
                    DAT_TribesState::instance.tribes[archerTribe].pendingScatterMove = 0;
                    int i = 0;
                    DAT_TribesState::instance.tribes[monkTribe].pendingScatterMove = 0;
                    short tribeSize;
                    // a for-loop over the tribe's size changes the registers (the original keeps ULS_NORMAL in ebx)
                    if (DAT_TribesState::instance.tribes[archerTribe].size > 0) {
                        do {
                            int const unitID
                                = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    DAT_TribesState::ptr)(action, i);
                            tribeSize = DAT_TribesState::instance.tribes[archerTribe].size;
                            ++i;
                            DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex = 8;
                            DAT_UnitsState::instance.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (i < tribeSize);
                    }
                    i = 0;
                    if (DAT_TribesState::instance.tribes[monkTribe].size > 0) {
                        do {
                            int const unitID
                                = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                    DAT_TribesState::ptr)(monkTribeSlot, i);
                            tribeSize = DAT_TribesState::instance.tribes[monkTribe].size;
                            ++i;
                            DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex = 8;
                            DAT_UnitsState::instance.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (i < tribeSize);
                    }
                    int const keepID
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                              .id;
                    if (keepID > 0) {
                        // the tile in front of the keep's entrance
                        BuildingTypeShort const keepType = DAT_BuildingsState::instance.buildings[keepID].buildingType;
                        uint targetX = 0;
                        uint targetY = 0;
                        if (keepType == OpenSHC::Map::Buildings::BT_MANORHOUSE) {
                            targetX = DAT_BuildingsState::instance.buildings[keepID].x + 3;
                            targetY = DAT_BuildingsState::instance.buildings[keepID].y + 8;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_STONEKEEP) {
                            targetX = DAT_BuildingsState::instance.buildings[keepID].x + 3;
                            targetY = DAT_BuildingsState::instance.buildings[keepID].y + 3;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_STRONGHOLD) {
                            targetX = DAT_BuildingsState::instance.buildings[keepID].x + 3;
                            targetY = DAT_BuildingsState::instance.buildings[keepID].y + 3;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_KEEPFOUR) {
                            targetX = DAT_BuildingsState::instance.buildings[keepID].x + 4;
                            targetY = DAT_BuildingsState::instance.buildings[keepID].y + 4;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                            targetX = DAT_BuildingsState::instance.buildings[keepID].x + 5;
                            targetY = DAT_BuildingsState::instance.buildings[keepID].y + 5;
                        }
                        MACRO_CALL_MEMBER(
                            OpenSHC::Map::Units::TribesState_Func::giveTribeMoveInstruction, DAT_TribesState::ptr)(
                            action, targetX, targetY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Map::Units::TribesState_Func::giveTribeMoveInstruction, DAT_TribesState::ptr)(
                            monkTribeSlot, targetX, targetY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                    }
                    // "Some outlaws from the woods have returned to our cause, my lord."
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 11),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent11VideoName,
                        S_RANDOM_EVENTS11_WAV_005AA84C);
                    break;
                }
                case OpenSHC::UI::Enums::STI_FIRE:
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventFireCountdown = 8;
                    MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::spreadFireRandomlyToBuildings,
                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                        DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8);
                    if (MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                            DAT_BuildingsState::ptr)(
                            DAT_GameSynchronyState::instance.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_WELL)) {
                        // "A fire has broken out in the castle!"
                        MACRO_CALL_MEMBER(
                            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 15),
                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                            S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    } else if (MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                                   DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                   OpenSHC::Map::Buildings::BT_WATERPOT)) {
                        // "A fire has broken out in the castle!"
                        MACRO_CALL_MEMBER(
                            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 15),
                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                            S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    } else {
                        // "There is fire in the castle and we have not built any wells   my Liege!"
                        MACRO_CALL_MEMBER(
                            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 17),
                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                            S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    }
                    break;
                default:
                    break;
                }
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            }
        }

    }
}
}
