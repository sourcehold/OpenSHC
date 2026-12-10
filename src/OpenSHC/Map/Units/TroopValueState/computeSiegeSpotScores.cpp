#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00519990
        void TroopValueState::computeSiegeSpotScores(int attackedPlayerID, int attackingPlayerID)
        {
            if (DAT_GameState::instance.playerDataArray[attackedPlayerID]
                    .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                    .id
                == 0) {
                return;
            }
            DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].someMinimumDistance = 10000;
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].hack2; ++i) {
                int const cost
                    = DAT_TileMapState::instance
                          .SEC_PathfindingCostTileMap1105[attackedPlayerID][DAT_TroopValueState::instance.attackInfo
                                  .playerInfo[attackingPlayerID - 1]
                                  .hackValuesArray[i]
                                  .tile];
                if (cost
                    < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].someMinimumDistance) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].someMinimumDistance
                        = cost;
                }
            }
            DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].hack3 = 0;
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].hack2; ++i) {
                int const tile = DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                                     .hackValuesArray[i]
                                     .tile;
                int const y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
                int const cost = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[attackedPlayerID][tile];
                if (MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::ifAnyUnitOnSameTileIsLadderInRightDirection,
                        DAT_UnitsState::ptr)(tile, y)) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score
                        = Map::Enums::SSS_UNUSABLE;
                } else if (cost <= 0) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].hackValuesArray[i].score
                        = Map::Enums::SSS_UNUSABLE;
                } else {
                    int const minimumDistance
                        = DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                              .someMinimumDistance;
                    if (minimumDistance >= 50) {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .hackValuesArray[i]
                            .score = Map::Enums::SSS_UNUSABLE;
                    } else if (cost >= minimumDistance + 15) {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .hackValuesArray[i]
                            .score = Map::Enums::SSS_UNUSABLE;
                    } else {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].hack3++;
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .hackValuesArray[i]
                            .score = cost;
                    }
                }
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].scale2;
                ++i) {
                // as an if-else this changes the register allocation of the cost-map index
                DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].scaleValuesArray[i].score
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                              .playerInfo[attackingPlayerID - 1]
                              .currentPlayerID_OR_attackedPlayerID_OR_one][DAT_TroopValueState::instance.attackInfo
                              .playerInfo[attackingPlayerID - 1]
                              .scaleValuesArray[i]
                              .tile]
                        > 5
                    ? Map::Enums::SSS_UNUSABLE
                    : 0;
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].town2; ++i) {
                int const cost
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .currentPlayerID_OR_attackedPlayerID_OR_one][DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .townValuesArray[i]
                            .tile];
                if (cost <= 0) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].townValuesArray[i].score
                        = 100;
                } else {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].townValuesArray[i].score
                        = cost;
                }
            }
            DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].field22_0x3ea4 = 10000;
            for (int i = 0;
                i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].some1000ArrayIndex_2;
                ++i) {
                int const cost
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .currentPlayerID_OR_attackedPlayerID_OR_one][DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .gateValuesArray[i]
                            .tile];
                if (cost < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].field22_0x3ea4) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].field22_0x3ea4 = cost;
                }
            }
            for (int i = 0;
                i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].some1000ArrayIndex_2;
                ++i) {
                int const cost
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .currentPlayerID_OR_attackedPlayerID_OR_one][DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .gateValuesArray[i]
                            .tile];
                if (DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].field22_0x3ea4 > 10) {
                    if (cost > 20) {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .gateValuesArray[i]
                            .score = Map::Enums::SSS_UNUSABLE;
                    } else {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .gateValuesArray[i]
                            .score = 0;
                    }
                } else {
                    if (cost > 10) {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .gateValuesArray[i]
                            .score = Map::Enums::SSS_UNUSABLE;
                    } else {
                        DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1]
                            .gateValuesArray[i]
                            .score = 0;
                    }
                }
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].wide2; ++i) {
                // as an if-else this changes the register allocation of the cost-map index
                DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].wideValuesArray[i].score
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                              .playerInfo[attackingPlayerID - 1]
                              .currentPlayerID_OR_attackedPlayerID_OR_one][DAT_TroopValueState::instance.attackInfo
                              .playerInfo[attackingPlayerID - 1]
                              .wideValuesArray[i]
                              .tile]
                        > 5
                    ? Map::Enums::SSS_UNUSABLE
                    : 0;
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moat2; ++i) {
                int const cost
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .currentPlayerID_OR_attackedPlayerID_OR_one][DAT_TroopValueState::instance.attackInfo
                            .playerInfo[attackingPlayerID - 1]
                            .moatValuesArray[i]
                            .tile];
                if (cost <= 0) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = Map::Enums::SSS_UNUSABLE;
                } else if (cost <= 10) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost;
                } else if (cost <= 15) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * 2;
                } else if (cost <= 20) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * 3;
                } else if (cost <= 25) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * 4;
                } else if (cost <= 50) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * 5;
                } else if (cost <= 70) {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = cost * 6;
                } else {
                    DAT_TroopValueState::instance.attackInfo.playerInfo[attackingPlayerID - 1].moatValuesArray[i].score
                        = Map::Enums::SSS_UNUSABLE;
                }
            }
        }

    }
}
}
