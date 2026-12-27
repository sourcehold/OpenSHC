#include "../BuildingsState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040E340
        // FUNCTION: STRONGHOLDCRUSADER 0x0040E330
        void BuildingsState::setupTunnelersGuildCampgroundPositions(int playerID)
        {
            int paradeGroundID = 0;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_GameState.playerDataArray[playerID].tunnelersGuildParadegroundLocations), 0,
                DAT_GameState.playerDataArray[playerID].tunnelersGuildParadegroundLocations);
            DAT_GameState.playerDataArray[playerID].tunnelersGuildParadegroundLocationsTotal = 0;
            if (DAT_GameState.playerDataArray[playerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                    .id
                <= 0) {
                return;
            }
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0
                    && this->buildings[buildingID].logicalState != BLS_REMOVE
                    && this->buildings[buildingID].owner == playerID
                    && this->buildings[buildingID].buildingType == BT_PARADEGROUND5) {
                    paradeGroundID = buildingID;
                }
            }
            if (paradeGroundID == 0) {
                return;
            }
            DAT_GameState.playerDataArray[playerID].tunnelersGuildParadegroundLocationsTotal = 25;
            int const x = this->buildings[paradeGroundID].x;
            int const y = this->buildings[paradeGroundID].y;
            for (int i = 0; i < 25; ++i) {
                DAT_GameState.playerDataArray[playerID].tunnelersGuildParadegroundLocations[i].x
                    = DAT_BuildingDefinedData.TunnelersGuildParadegroundLocationOffsets[i].x + x;
                DAT_GameState.playerDataArray[playerID].tunnelersGuildParadegroundLocations[i].y
                    = DAT_BuildingDefinedData.TunnelersGuildParadegroundLocationOffsets[i].y + y;
            }
        }

    }
}
}
