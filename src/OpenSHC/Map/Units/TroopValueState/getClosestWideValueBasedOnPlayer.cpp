#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A930
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A5B0
        int TroopValueState::getClosestWideValueBasedOnPlayer(int unitID)
        {
            int const owner = DAT_UnitsState.units[unitID].owner;
            int minDistance = 1000;
            int bestIndex = -1;
            int const attackedPlayerID
                = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].currentPlayerID_OR_attackedPlayerID_OR_one;
            int const destinationXPosition = DAT_GameState.playerDataArray[attackedPlayerID]
                                                 .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                 .xEntry;
            int const destinationYPosition = DAT_GameState.playerDataArray[attackedPlayerID]
                                                 .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                 .yEntry;
            int i = 0;
            if (0 < DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wide2) {
                for (; i < DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wide2; ++i) {
                    if (DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[i].score
                            >= Map::Enums::SSS_UNUSABLE_THRESHOLD
                        || DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[i].unitID) {
                        continue;
                    }
                    int const fromYPosition
                        = DAT_ViewportRenderState.tileTranslationMatrix_YComponent
                              [DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[i].tile2];
                    int const fromXPosition
                        = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[i].tile2
                        - DAT_ViewportRenderState.translationMatrix[fromYPosition].addXgetTile;
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, fromXPosition, fromYPosition);
                    int distance = DAT_DirectionAlgorithmState.distanceHigh;
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        destinationXPosition, destinationYPosition, fromXPosition, fromYPosition);
                    distance += DAT_DirectionAlgorithmState.distanceHigh;
                    if (distance < minDistance) {
                        this->y = fromYPosition;
                        this->x = fromXPosition;
                        this->tile = DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[i].tile;
                        minDistance = distance;
                        bestIndex = i;
                    }
                }
                if (bestIndex <= -1) {
                    return 0;
                }
                DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[bestIndex].unitID = unitID;
                return DAT_TroopValueState.attackInfo.playerInfo[owner - 1].wideValuesArray[bestIndex].tile2;
            }
            return 0;
        }

    }
}
}
