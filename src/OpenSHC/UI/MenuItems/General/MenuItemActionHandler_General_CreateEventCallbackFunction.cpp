#include "../General.func.hpp"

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
#include "OpenSHC/Commands/MappersEnum.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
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

        using OpenSHC::Audio::SFX::SoundEffectID;
        using OpenSHC::Commands::MappersEnum;
        using OpenSHC::DE::SHCDE::eTextSections;
        using OpenSHC::Map::Buildings::BuildingType;
        using OpenSHC::Map::Buildings::BuildingTypeShort;
        using OpenSHC::Map::Units::UnitLogicState;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::Map::Units::Instructions::UnitMatchSpeedEnum;
        using OpenSHC::UI::Enums::MenuModalType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004C1770
        void General::MenuItemActionHandler_General_CreateEventCallbackFunction(int param_1, ...)
        {
            short tribeSize;
            BOOLEnum hasSignpost;
            int popularity;
            int found;
            int playerID;
            int count;
            int i;
            int signpost;
            int unitID;
            int keepID;
            dword lionTribe;
            dword tribeID;
            dword archerTribe;
            dword monkTribe;
            uint targetX;
            int unitSelectionIndex = 0;
            uint targetY;
            // The original keeps the archer tribe in the param_1 slot and the monk tribe in a stack local.
            dword monkTribeSlot;
            switch (param_1) {
            case 0x17:
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                    DAT_MenuTextInputState::ptr)(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT);
                return;
            default:
                return;
            case 0x2e:
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                    DAT_MenuTextInputState::ptr)(OpenSHC::UI::Enums::MMT_CREATE_OR_TRIGGER_INVASION);
                return;
            case 0xd4:
                // Invasion
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::MapPropertiesState_Func::spawnInvasionEventAttackWave, DAT_MapPropertiesState::ptr)();
            case 0x24:
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case 9:
            case 0xdd:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 0;
                return;
            case 10:
            case 0xde:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 1;
                return;
            case 0xb:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 2;
                return;
            case 0xc:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 3;
                return;
            case 0x57:
                DAT_MapPropertiesState::instance.invasionEventContent.crusaderArabian = 4;
                return;
            case 0x85:
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, (int)(SEC_RNG::instance.currentNumber2 % 9),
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
                    (UnitType)((int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry])),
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
                    (UnitType)((int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry])),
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
                    (UnitType)((int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry])),
                    OpenSHC::Map::Units::UT_FIREEATER);
                MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, (SEC_RNG::instance.currentNumber2 >> 0xc) % 9,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .xEntry
                        * 8,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .yEntry
                        * 8,
                    (UnitType)((int)(DAT_TileMapState::instance.HeightLayer[DAT_GameState::instance
                            .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                            .tileEntry])),
                    OpenSHC::Map::Units::UT_FIREEATER);
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 1),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent1VideoName, S_RANDOM_EVENTS1_WAV_005AA8EC);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case 0x90:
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
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 7),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent7VideoName, S_RANDOM_EVENTS7_WAV_005AA8D8);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case 0x8f:
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::LandscapeState_Func::ageFourFifthsOfGrowingTrees, DAT_LandscapeState::ptr)();
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 6),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent6VideoName, S_RANDOM_EVENTS6_WAV_005AA8C4);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case 0x95:
                DAT_GameState::instance.mapAndTime.unitLadyRelated = 1;
                DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                    .eventMarriageCountdown = 0xc;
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
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 0xc),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent12VideoName, S_RANDOM_EVENTS12_WAV_005AA8B0);
                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk, DAT_SFXState::ptr)(
                    OpenSHC::Audio::SFX::SEID_CHAPEL_BELL);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case 0x96:
                DAT_GameState::instance.mapAndTime.unitJesterRelated = 1;
                DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                    .eventJesterCountdown = 0x30;
                if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .popularity
                    > 10000) {
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .popularity = 10000;
                }
                MACRO_CALL_MEMBER(
                    OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 0xd),
                    DAT_MissionAestheticsDefinedData::instance.RandomEvent13VideoName, S_RANDOM_EVENTS13_WAV_005AA89C);
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::MenuTextInputState_Func::clearAnyOtherModalDialogs, DAT_MenuTextInputState::ptr)();
                return;
            case 0x8b:
            case 0x91:
            case 0x92:
            case 0x94:
            case 0xb3:
                DAT_MapPropertiesState::instance.invasionEventContent.field_0xa0 = param_1;
                DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8 = 1;
                switch (param_1) {
                case 0x92:
                case 0x94:
                    DAT_MapPropertiesState::instance.invasionEventContent.field_0xa4 = 0x32;
                    break;
                case 0x8b:
                case 0x91:
                case 0xb3:
                    DAT_MapPropertiesState::instance.invasionEventContent.field_0xa4 = 10;
                    break;
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::MenuTextInputState_Func::activateModalDialogAndClearText,
                    DAT_MenuTextInputState::ptr)(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT_SLIDER);
                return;
            case 0x25:
                switch (DAT_MapPropertiesState::instance.invasionEventContent.field_0xa0) {
                case 0x8b:
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventPlagueCountdown = 0x18;
                    popularity
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .popularity;
                    if (6000 < popularity) {
                        DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .popularity = (popularity - 6000) / 2 + 6000;
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Game::GameStateStructures_Func::spawnPoisonCloudsAtRandomStorageOrArmyBuilding,
                        DAT_GameState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                        DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 2),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent2VideoName,
                        S_RANDOM_EVENTS2_WAV_005AA888);
                    break;
                case 0x91: {
                    dword spawnX;
                    uint spawnY;
                    found = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                        DAT_TribesState::ptr)(&spawnX, &spawnY);
                    if (found == 0
                        || !MACRO_CALL_MEMBER(OpenSHC::Rendering::ViewportRenderState_Func::xyAreValid,
                            DAT_ViewportRenderState::ptr)(spawnX, spawnY))
                        break;
                    playerID = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventLionsCountdown = 0xc;
                    popularity = DAT_GameState::instance.playerDataArray[playerID].popularity;
                    if (6000 < popularity) {
                        DAT_GameState::instance.playerDataArray[playerID].popularity = (popularity - 6000) / 2 + 6000;
                    }
                    i = 0;
                    if (0 < DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8) {
                        do {
                            MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::findRecentOrSignpostSpawnLocation,
                                DAT_TribesState::ptr)(&spawnX, &spawnY);
                            lionTribe = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::createAnimal,
                                DAT_TribesState::ptr)(OpenSHC::Commands::M_MAPPER_LION, (uint)(spawnX), spawnY,
                                (int)((uint)
                                    * (byte*)(DAT_ViewportRenderState::instance.translationMatrix[spawnY].addXgetTile
                                        + 0x1d32c38 + spawnX)));
                            MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment,
                                DAT_MinimapViewState::ptr)(spawnX, spawnY);
                            count = DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8;
                            i = i + 1;
                            DAT_TribesState::instance.tribes[lionTribe].unknownBool02 = 0;
                            DAT_TribesState::instance.tribes[lionTribe].unknownBool01 = 1;
                        } while (i < count);
                    }
                }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 8),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent8VideoName,
                        S_RANDOM_EVENTS8_WAV_005AA874);
                    break;

                case 0x92:
                    hasSignpost = MACRO_CALL_MEMBER(
                        OpenSHC::Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)();
                    if (hasSignpost == FALSE)
                        break;
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventBanditsCountdown = 0x10;
                    DAT_TroopValueState::instance.attackInfo.inv_count
                        = DAT_TroopValueState::instance.attackInfo.inv_count + 1;
                    if (0x32 <= DAT_TroopValueState::instance.attackInfo.inv_count) {
                        DAT_TroopValueState::instance.attackInfo.inv_count = 1;
                    }
                    MACRO_CALL_MEMBER(OpenSHC::Map::Units::TroopValueState_Func::initializeAttackWaveSlot,
                        DAT_TroopValueState::ptr)(DAT_TroopValueState::instance.attackInfo.inv_count, 0);
                    DAT_TroopValueState::instance.attackInfo
                        .attackWavePlayerIDArray[DAT_TroopValueState::instance.attackInfo.inv_count] = 8;
                    signpost
                        = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                            DAT_GameState::ptr)();
                    tribeID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                        DAT_TribesState::ptr)(0, OpenSHC::AI::Tribes::AITT_MACEMEN,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y, 8,
                        OpenSHC::Map::Units::UT_E_MACE,
                        DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8 + 1);
                    MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y);
                    if (0 < DAT_TribesState::instance.tribes[tribeID].size) {
                        do {
                            unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                DAT_TribesState::ptr)(tribeID, unitSelectionIndex);
                            tribeSize = DAT_TribesState::instance.tribes[tribeID].size;
                            unitSelectionIndex = unitSelectionIndex + 1;
                            DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex = 5;
                            DAT_UnitsState::instance.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (unitSelectionIndex < tribeSize);
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 9),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent9VideoName,
                        S_RANDOM_EVENTS9_WAV_005AA860);
                    break;
                case 0x94:
                    hasSignpost = MACRO_CALL_MEMBER(
                        OpenSHC::Game::GameStateStructures_Func::hasAnySignpost, DAT_GameState::ptr)();
                    if (hasSignpost == FALSE)
                        break;
                    signpost
                        = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::pickRandomAccessibleSignpostEntry,
                            DAT_GameState::ptr)();
                    archerTribe = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::spawnUnitsAroundLocation,
                        DAT_TribesState::ptr)(OpenSHC::AI::Tribes::AITT_ARCHERS,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y,
                        (int)(DAT_GameSynchronyState::instance.currentPlayerSlotID), OpenSHC::Map::Units::UT_E_ARCHER,
                        DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8);
                    param_1 = archerTribe;
                    monkTribe = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::spawnUnitsAroundLocation,
                        DAT_TribesState::ptr)(OpenSHC::AI::Tribes::AITT_HOPS_FARMER_UNK,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y,
                        (int)(DAT_GameSynchronyState::instance.currentPlayerSlotID), OpenSHC::Map::Units::UT_E_MONK, 1);
                    monkTribeSlot = monkTribe;
                    MACRO_CALL_MEMBER(OpenSHC::UI::MinimapViewState_Func::setSpawnMoment, DAT_MinimapViewState::ptr)(
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].x,
                        DAT_GameState::instance.mapAndTime.signpostEntryData[signpost].y);
                    DAT_TribesState::instance.tribes[archerTribe].pendingScatterMove = 0;
                    i = 0;
                    DAT_TribesState::instance.tribes[monkTribe].pendingScatterMove = 0;
                    if (0 < DAT_TribesState::instance.tribes[archerTribe].size) {
                        do {
                            unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                DAT_TribesState::ptr)(param_1, i);
                            tribeSize = DAT_TribesState::instance.tribes[archerTribe].size;
                            i = i + 1;
                            DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex = 8;
                            DAT_UnitsState::instance.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (i < tribeSize);
                    }
                    i = 0;
                    if (0 < DAT_TribesState::instance.tribes[monkTribe].size) {
                        do {
                            unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::getUnitIDForIndexInTribe,
                                DAT_TribesState::ptr)(monkTribeSlot, i);
                            tribeSize = DAT_TribesState::instance.tribes[monkTribe].size;
                            i = i + 1;
                            DAT_UnitsState::instance.units[unitID].calculatedOwnerPlayerIndex = 8;
                            DAT_UnitsState::instance.units[unitID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                        } while (i < tribeSize);
                    }
                    keepID
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP]
                              .id;
                    if (0 < keepID) {
                        BuildingTypeShort keepType = DAT_BuildingsState::instance.buildings[keepID].buildingType;
                        targetX = 0;
                        targetY = 0;
                        if (keepType == OpenSHC::Map::Buildings::BT_MANORHOUSE) {
                            targetX = (int)(short)DAT_BuildingsState::instance.buildings[keepID].x + 3;
                            targetY = (int)(short)DAT_BuildingsState::instance.buildings[keepID].y + 8;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_STONEKEEP) {
                            targetX = (int)(short)DAT_BuildingsState::instance.buildings[keepID].x + 3;
                            targetY = (int)(short)DAT_BuildingsState::instance.buildings[keepID].y + 3;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_STRONGHOLD) {
                            targetX = (int)(short)DAT_BuildingsState::instance.buildings[keepID].x + 3;
                            targetY = (int)(short)DAT_BuildingsState::instance.buildings[keepID].y + 3;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_KEEPFOUR) {
                            targetX = (int)(short)DAT_BuildingsState::instance.buildings[keepID].x + 4;
                            targetY = (int)(short)DAT_BuildingsState::instance.buildings[keepID].y + 4;
                        } else if (keepType == OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                            targetX = (int)(short)DAT_BuildingsState::instance.buildings[keepID].x + 5;
                            targetY = (int)(short)DAT_BuildingsState::instance.buildings[keepID].y + 5;
                        }
                        MACRO_CALL_MEMBER(
                            OpenSHC::Map::Units::TribesState_Func::giveTribeMoveInstruction, DAT_TribesState::ptr)(
                            param_1, targetX, targetY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Map::Units::TribesState_Func::giveTribeMoveInstruction, DAT_TribesState::ptr)(
                            monkTribeSlot, targetX, targetY, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 0xb),
                        DAT_MissionAestheticsDefinedData::instance.RandomEvent11VideoName,
                        S_RANDOM_EVENTS11_WAV_005AA84C);
                    break;
                case 0xb3:
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                        .eventFireCountdown = 8;
                    MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::spreadFireRandomlyToBuildings,
                        DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                        DAT_MapPropertiesState::instance.invasionEventContent.field_0xa8);
                    if (MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                            DAT_BuildingsState::ptr)(
                            DAT_GameSynchronyState::instance.currentPlayerSlotID, OpenSHC::Map::Buildings::BT_WELL)) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 0xf),
                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                            S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    } else if (MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::findFirstBuildingOfType,
                                   DAT_BuildingsState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                                   OpenSHC::Map::Buildings::BT_WATERPOT)) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 0xf),
                            DAT_MissionAestheticsDefinedData::instance.RandomEvent15VideoName,
                            S_GENERAL_MESSAGE3_WAV_005AA2C0);
                    } else {
                        // "There is fire in the castle and we have not built any wells   my Liege!"
                        MACRO_CALL_MEMBER(
                            OpenSHC::Rendering::Bink::AIMessageQueue_Func::playEventVideoBik, DAT_VideoBikQueue::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_ACTION, 0x11),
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
