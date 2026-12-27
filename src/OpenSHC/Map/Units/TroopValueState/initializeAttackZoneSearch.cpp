#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00519BD0
        // FUNCTION: STRONGHOLDCRUSADER 0x00519850
        void TroopValueState::initializeAttackZoneSearch(int attackID)
        {
            DAT_TroopValueState.attackInfo.biggestZone = 0;
            int const tile = DAT_GameState.mapAndTime
                                 .signpostEntryData[DAT_TroopValueState.attackInfo.attackWaveSignposts[attackID]]
                                 .tile;
            DAT_TroopValueState.attackInfo.startZone = DAT_TileMapState.AIZoneLayer[tile];
            DAT_TroopValueState.attackInfo.startCon = DAT_TileMapState.PathConnectionLayer[tile];
            DAT_TroopValueState.attackInfo.zoneSize
                = DAT_PathFindingState.zoneSizesArray[DAT_TileMapState.PathConnectionLayer[tile]];
            DAT_TroopValueState.attackInfo.unknownOne_0x20f90 = 1;
            DAT_TroopValueState.attackInfo.keepCon
                = DAT_TileMapState
                      .PathConnectionLayer[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                              .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                              .tileEntry];
        }

    }
}
}
