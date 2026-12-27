#include "../AICState.func.hpp"

#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE220
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDFD0
    void AICState::setAttackPrimeInfo(int playerID, int attackedPlayerID)
    {
        int const tile = DAT_GameState.playerDataArray[playerID].shortestDistanceTile;
        DAT_TroopValueState.attackInfo.startZone = (char)DAT_TileMapState.AIZoneLayer[tile];
        DAT_TroopValueState.attackInfo.startCon = DAT_TileMapState.PathConnectionLayer[tile];
        DAT_TroopValueState.attackInfo.zoneSize
            = DAT_PathFindingState.zoneSizesArray[DAT_TroopValueState.attackInfo.startCon];
        DAT_TroopValueState.attackInfo.unknownOne_0x20f90 = 1;
        DAT_TroopValueState.attackInfo.keepCon
            = DAT_TileMapState.PathConnectionLayer[DAT_GameState.playerDataArray[attackedPlayerID]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .tileEntry];
    }
}
}
