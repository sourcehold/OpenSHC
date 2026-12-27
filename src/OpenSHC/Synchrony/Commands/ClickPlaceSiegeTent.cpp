#include "../Commands.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WallAndPitchState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/CommandsConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004829B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004827E0
    void Commands::ClickPlaceSiegeTent()
    {
        // the unit's x, y and terrain height (two bytes each) and its type (one byte)
        DAT_GameSynchronyState.DAT_CommandSize = 7;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam3,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        // each parameter is cleared before its low bytes are received
        DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam2 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam3 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam3, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // outside single player the sender needs the resources for the engine
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            OpenSHC::Map::MappersEnum mapper = OpenSHC::Map::M_MAPPER_NULL;
            if (DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_MANGONEL) {
                mapper = OpenSHC::Map::M_MAPPER_MANGONEL;
            } else if (DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_BALLISTA) {
                mapper = OpenSHC::Map::M_MAPPER_BALLISTA;
            }
            if (mapper != OpenSHC::Map::M_MAPPER_NULL
                && !DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                    mapper, DAT_GameSynchronyState.protocolInvokerPlayerID, FALSE)) {
                return;
            }
        }
        // a tower that already carries an engine takes no second one
        if (DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_MANGONEL
            || DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_BALLISTA) {
            int const buildingID
                = DAT_TileMapState
                      .BuildingLayer[DAT_ViewportRenderState
                                         .translationMatrix[(int)DAT_GameSynchronyState.DAT_GameCommandParam1 / 8]
                                         .addXgetTile
                          + DAT_GameSynchronyState.DAT_GameCommandParam0 / 8];
            if (buildingID != 0 && DAT_BuildingsState.buildings[buildingID].defensiveTowerEngineType != 0) {
                return;
            }
        }
        int const unitID = DAT_UnitsState.spawnUnit(DAT_GameSynchronyState.protocolInvokerPlayerID,
            DAT_GameSynchronyState.protocolInvokerPlayerID, DAT_GameSynchronyState.DAT_GameCommandParam0,
            DAT_GameSynchronyState.DAT_GameCommandParam1, DAT_GameSynchronyState.DAT_GameCommandParam2,
            (OpenSHC::Map::Units::UnitType)DAT_GameSynchronyState.DAT_GameCommandParam3);
        // the tower mangonel's and tower ballista's prices are kept in the cost rows of the tower 1 and 2 ruins
        if (DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_MANGONEL) {
            DAT_BuildingsState.processPlacementResourceLossForBuildingType(
                DAT_GameSynchronyState.protocolInvokerPlayerID, OpenSHC::Map::Buildings::BT_TOWER1_DESTROYED, 0);
        } else if (DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_BALLISTA) {
            DAT_BuildingsState.processPlacementResourceLossForBuildingType(
                DAT_GameSynchronyState.protocolInvokerPlayerID, OpenSHC::Map::Buildings::BT_TOWER2_DESTROYED, 0);
        }
        // the tower under the new engine counts as occupied
        if (DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_MANGONEL
            || DAT_GameSynchronyState.DAT_GameCommandParam3 == OpenSHC::Map::Units::UT_S_BALLISTA) {
            int const buildingID
                = DAT_TileMapState
                      .BuildingLayer[DAT_ViewportRenderState
                                         .translationMatrix[(int)DAT_GameSynchronyState.DAT_GameCommandParam1 / 8]
                                         .addXgetTile
                          + DAT_GameSynchronyState.DAT_GameCommandParam0 / 8];
            if (buildingID != 0) {
                int const buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
                if (buildingType == OpenSHC::Map::Buildings::BT_TOWER1
                    || buildingType == OpenSHC::Map::Buildings::BT_TOWER4) {
                    DAT_BuildingsState.buildings[buildingID].hasUnitsOntop = 1;
                    DAT_BuildingsState.buildings[buildingID].tileScanCountdown
                        = OpenSHC::Synchrony::Commands::TESD_TICKS_AFTER_ENGINE_PLACED;
                }
            }
        }
        if (DAT_GameSynchronyState.protocolInvokerPlayerID == DAT_GameSynchronyState.currentPlayerSlotID) {
            DAT_WallAndPitchState.startUnitDestructionConfirmation(unitID);
        }
    }

}
}
