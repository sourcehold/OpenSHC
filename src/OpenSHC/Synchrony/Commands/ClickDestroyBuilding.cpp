#include "../Commands.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using namespace OpenSHC::Map::Buildings;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00482110
    // FUNCTION: STRONGHOLDCRUSADER 0x00481F40
    void Commands::ClickDestroyBuilding()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 7;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                1, GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2,
                4, GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != GCS_EXECUTE) {
            return;
        }
        short targetID;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            &targetID, 2, GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = targetID;
        DAT_GameSynchronyState.DAT_GameCommandParam1 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1, 1,
            GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2, 4,
            GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, GCPRW_DESERIALIZE_FROM_PARAM1);

        if (DAT_GameSynchronyState.DAT_GameCommandParam0 > 0) {
            int const buildingID = DAT_GameSynchronyState.DAT_GameCommandParam0;
            if (DAT_BuildingsState.buildings[buildingID].uid != DAT_GameSynchronyState.DAT_GameCommandParam2) {
                return;
            }
            int drawbridgeID = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                DAT_BuildingsState.buildings[buildingID].widthOrHeight, BT_DRAWBRIDGE, 0);
            if (drawbridgeID != 0) {
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.giveBackResourceForDestroyedBuilding(drawbridgeID,
                    DAT_GameSynchronyState.protocolInvokerPlayerID, DAT_GameSynchronyState.DAT_GameCommandParam1);
                DAT_BuildingsState.destroyBuilding(drawbridgeID);
                drawbridgeID = DAT_BuildingsState.findParticularBuilding(DAT_BuildingsState.buildings[buildingID].owner,
                    DAT_BuildingsState.buildings[buildingID].x, DAT_BuildingsState.buildings[buildingID].y,
                    DAT_BuildingsState.buildings[buildingID].widthOrHeight, BT_DRAWBRIDGE, drawbridgeID);
                if (drawbridgeID != 0) {
                    DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                    DAT_BuildingsState.giveBackResourceForDestroyedBuilding(drawbridgeID,
                        DAT_GameSynchronyState.protocolInvokerPlayerID, DAT_GameSynchronyState.DAT_GameCommandParam1);
                    DAT_BuildingsState.destroyBuilding(drawbridgeID);
                }
            }
            DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
            if (DAT_BuildingsState.buildings[buildingID].suppressDestroyRefund == 0) {
                DAT_BuildingsState.giveBackResourceForDestroyedBuilding(DAT_GameSynchronyState.DAT_GameCommandParam0,
                    DAT_GameSynchronyState.protocolInvokerPlayerID, DAT_GameSynchronyState.DAT_GameCommandParam1);
            }
            if (buildingID != 0
                && DAT_BuildingsState.buildings[buildingID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case BT_GATEHOUSELARGE:
                case BT_GATEHOUSESMALL:
                case BT_TOWER1:
                case BT_TOWER2:
                case BT_TOWER3:
                case BT_TOWER4:
                case BT_TOWER5:
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                        DAT_BuildingsState.buildings[buildingID].y, DE::SHCDE::FX_TOWER_SMASH);
                    break;
                default:
                    DAT_SFXState.playWAVSFX(s_buildingwreck_01_wav_005a4d78);
                    break;
                }
            }
            DAT_BuildingsState.destroyBuilding(DAT_GameSynchronyState.DAT_GameCommandParam0);
        } else {
            int const pitchDitchID = -DAT_GameSynchronyState.DAT_GameCommandParam0;
            if (DAT_TileMapState.pitchDitches[pitchDitchID].uid == DAT_GameSynchronyState.DAT_GameCommandParam2) {
                DAT_TileMapState.destroyPitchDitch(pitchDitchID);
            }
        }
    }

}
}
