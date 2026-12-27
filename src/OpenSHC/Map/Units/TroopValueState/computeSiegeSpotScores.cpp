#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00519D10
        // FUNCTION: STRONGHOLDCRUSADER 0x00519990
        void TroopValueState::computeSiegeSpotScores(int attackedPlayerID, int attackingPlayerID)
        {
            if (DAT_GameState.playerDataArray[attackedPlayerID]
                    .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                    .id
                == 0) {
                return;
            }
            DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minHackPathCost = 10000;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hack2; ++i) {
                int const cost
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                          [attackedPlayerID]
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].tile];
                if (cost < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minHackPathCost) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minHackPathCost = cost;
                }
            }
            DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hack3 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hack2; ++i) {
                int const tile
                    = DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].tile;
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                int const cost = DAT_TileMapState.SEC_PathfindingCostTileMap1105[attackedPlayerID][tile];
                if (DAT_UnitsState.ifAnyUnitOnSameTileIsLadderInRightDirection(tile, y)) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score = 9999;
                } else if (cost <= 0) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score = 9999;
                } else {
                    int const minimumDistance
                        = DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minHackPathCost;
                    if (minimumDistance >= SSPC_HACK_NEAREST) {
                        DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score
                            = 9999;
                    } else if (cost >= minimumDistance + SSPC_HACK_BEYOND_NEAREST) {
                        DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score
                            = 9999;
                    } else {
                        DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hack3++;
                        DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score
                            = cost;
                    }
                }
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].scale2; ++i) {
                // a local and an if as in the town loop: with the test inside the store, the later loops index the
                // cost map the other way round
                int const cost
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1]
                                  .currentPlayerID_OR_attackedPlayerID_OR_one]
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].scaleValuesArray[i].tile];
                if (cost > SSPC_SCALE) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].scaleValuesArray[i].score = 9999;
                } else {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].scaleValuesArray[i].score = 0;
                }
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].town2; ++i) {
                int const cost
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1]
                                  .currentPlayerID_OR_attackedPlayerID_OR_one]
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].townValuesArray[i].tile];
                if (cost <= 0) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].townValuesArray[i].score = 100;
                } else {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].townValuesArray[i].score = cost;
                }
            }
            DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minGatePathCost = 10000;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesCount; ++i) {
                int const cost
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1]
                                  .currentPlayerID_OR_attackedPlayerID_OR_one]
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesArray[i].tile];
                if (cost < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minGatePathCost) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minGatePathCost = cost;
                }
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesCount; ++i) {
                int const cost
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1]
                                  .currentPlayerID_OR_attackedPlayerID_OR_one]
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesArray[i].tile];
                if (DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].minGatePathCost > SSPC_GATE_NEAR) {
                    if (cost > SSPC_GATE_FAR) {
                        DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesArray[i].score
                            = 9999;
                    } else {
                        DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesArray[i].score = 0;
                    }
                } else if (cost > SSPC_GATE_NEAR) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesArray[i].score = 9999;
                } else {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].gateValuesArray[i].score = 0;
                }
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].wide2; ++i) {
                DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].wideValuesArray[i].score
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                            [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1]
                                    .currentPlayerID_OR_attackedPlayerID_OR_one]
                            [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].wideValuesArray[i].tile]
                        > SSPC_WIDE
                    ? 9999
                    : 0;
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moat2; ++i) {
                int const cost
                    = DAT_TileMapState.SEC_PathfindingCostTileMap1105
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1]
                                  .currentPlayerID_OR_attackedPlayerID_OR_one]
                          [DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].tile];
                if (cost <= 0) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score = 9999;
                } else if (cost <= MSCW_TIER_1_MAX_COST) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score = cost;
                } else if (cost <= MSCW_TIER_2_MAX_COST) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * MSCW_TIER_2_WEIGHT;
                } else if (cost <= MSCW_TIER_3_MAX_COST) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * MSCW_TIER_3_WEIGHT;
                } else if (cost <= MSCW_TIER_4_MAX_COST) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * MSCW_TIER_4_WEIGHT;
                } else if (cost <= MSCW_TIER_5_MAX_COST) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * MSCW_TIER_5_WEIGHT;
                } else if (cost <= MSCW_TIER_6_MAX_COST) {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * MSCW_TIER_6_WEIGHT;
                } else {
                    DAT_TroopValueState.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score = 9999;
                }
            }
        }

    }
}
}
