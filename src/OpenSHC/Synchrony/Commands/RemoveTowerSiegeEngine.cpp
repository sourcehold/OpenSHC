#include "../Commands.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/Synchrony/CommandsConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00484D40
    // FUNCTION: STRONGHOLDCRUSADER 0x00484B10
    void Commands::RemoveTowerSiegeEngine()
    {
        // what to remove (1 an entity, 2 a unit) and its ID
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        short readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int const id = readBuffer;
        DAT_GameSynchronyState.DAT_GameCommandParam1 = id;
        switch (DAT_GameSynchronyState.DAT_GameCommandParam0) {
        case 2: {
            // a unit is removed; a tower's mangonel or ballista also clears the tower's engine and refunds its cost
            OpenSHC::Map::Units::UnitTypeShort const unitType = DAT_UnitsState.units[id].unitType;
            int const buildingID = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[id].tile];
            if (unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                if (buildingID != 0) {
                    DAT_BuildingsState.buildings[buildingID].defensiveTowerEngineType = 0;
                }
                // -3 asks for a tower mangonel's cost
                DAT_BuildingsState.giveBackResourceForDestroyedBuilding(-3,
                    DAT_GameSynchronyState.protocolInvokerPlayerID,
                    OpenSHC::Synchrony::Commands::TERR_TOWER_MANGONEL_PERCENTAGE);
            } else if (unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                if (buildingID != 0) {
                    DAT_BuildingsState.buildings[buildingID].defensiveTowerEngineType = 0;
                }
                // -4 asks for a tower ballista's cost
                DAT_BuildingsState.giveBackResourceForDestroyedBuilding(-4,
                    DAT_GameSynchronyState.protocolInvokerPlayerID,
                    OpenSHC::Synchrony::Commands::TERR_TOWER_BALLISTA_PERCENTAGE);
            }
            DAT_UnitsState.units[id].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            break;
        }
        case 1:
            // 3 marks it destroyed, as markEntityDestroyed does
            DAT_EntityState.entityArray[id].logicalState = 3;
            break;
        }
    }

}
}
