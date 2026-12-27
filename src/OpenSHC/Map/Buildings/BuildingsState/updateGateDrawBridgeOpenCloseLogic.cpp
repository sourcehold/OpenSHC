#include "../BuildingsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::Map::Entities::EntityType;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00422500
        // FUNCTION: STRONGHOLDCRUSADER 0x004224F0
        void BuildingsState::updateGateDrawBridgeOpenCloseLogic()
        {
            // Updates the gatehouse DAT_CurrentBuildingID: capturing by enemy troops and opening/closing for its owner.
            int const gateX = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x;
            int const gateMicroX = gateX * 8;
            int const gateY = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y;
            int const gateMicroY = gateY * 8;
            int t = 0;
            int defender = 0;
            int attacker = 0;
            int flagEntityID = 0;
            int const gateOwner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;

            if (DAT_GameState.gameTicksLoadBalancer % 10
                == (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed + 5) % 10) {
                // Count the troops of every player on the gatehouse and look for its flag.
                int strength[countof(DAT_GameState.playerDataArray)];
                for (int p = 0; p < countof(strength); ++p) {
                    strength[p] = 0;
                }
                do {
                    DAT_TileMapState.getBuildingSizeIndexMappingData(
                        t, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].widthOrHeight);
                    int const tile
                        = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.buildingY + gateY].addXgetTile
                        + DAT_TileMapState.buildingX + gateX;
                    for (int unitID = DAT_TileMapState.UnitLayer[tile]; unitID != 0;
                        unitID = DAT_UnitsState.units[unitID].nextUnitOnTheSameTile) {
                        if (DAT_UnitsState.units[unitID].isSelectable_OR_matchTime == 0) {
                            continue;
                        }
                        int const unitOwner = DAT_UnitsState.units[unitID].owner;
                        strength[unitOwner]
                            += DAT_TroopValueState.getValueOfTroopType((UnitType)DAT_UnitsState.units[unitID].unitType);
                        if (DAT_GameState.mapAndTime
                                .playerTeams[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner]
                            == DAT_GameState.mapAndTime.playerTeams[unitOwner]) {
                            defender = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
                        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner != 0) {
                            attacker = unitOwner;
                        }
                    }
                    int entityID = DAT_TileMapState.EntityLayer[tile];
                    int n = 0;
                    while (entityID != 0 && ++n < 10) {
                        if (DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_1
                            || DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_4
                            || DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_2
                            || DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_3) {
                            flagEntityID = entityID;
                        }
                        if (entityID == DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID) {
                            break;
                        }
                        entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                    }
                    ++t;
                } while (t < DAT_TileMapState.constructionTileCount);

                int flagColor = 0;
                int newController = 0;
                if (defender != 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID == 0 || attacker == 0) {
                        // Defended, the owner keeps or regains control
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID = 0;
                        flagColor = defender;
                        newController = 0;
                    }
                } else if (attacker != 0) {
                    // Undefended and attacked, the strongest player captures the gatehouse
                    if (flagEntityID == 0) {
                        DAT_EntityState.spawnProjectileEntity(0,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x * 8,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y * 8,
                            DAT_TileMapState.HeightLayer[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                                    .currentTilePositionAdjusted]
                                + 30,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x * 8,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y * 8,
                            DAT_TileMapState.HeightLayer[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                                    .currentTilePositionAdjusted]
                                + 30,
                            OpenSHC::Map::Entities::ET_FLAG_1, 0);
                    }
                    int strongest = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
                    int strongestStrength = 0;
                    for (int p = 1; p < countof(strength); ++p) {
                        if (strength[p] > strongestStrength) {
                            strongestStrength = strength[p];
                            strongest = p;
                        }
                    }
                    flagColor = strongest;
                    newController = strongest;
                }

                if (flagColor != 0 && flagEntityID != 0) {
                    // Color all flags on the gatehouse.
                    int t2 = 0;
                    do {
                        DAT_TileMapState.getBuildingSizeIndexMappingData(
                            t2, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].widthOrHeight);
                        int entityID
                            = DAT_TileMapState.EntityLayer[DAT_ViewportRenderState
                                                               .translationMatrix[DAT_TileMapState.buildingY + gateY]
                                                               .addXgetTile
                                + DAT_TileMapState.buildingX + gateX];
                        int n = 0;
                        while (entityID != 0 && ++n < 10) {
                            if (DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_1
                                || DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_4
                                || DAT_EntityState.entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_FLAG_2
                                || DAT_EntityState.entityArray[entityID].entityType
                                    == OpenSHC::Map::Entities::ET_FLAG_3) {
                                DAT_EntityState.entityArray[entityID].renderColorPlayerID = flagColor;
                            }
                            if (entityID == DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID) {
                                break;
                            }
                            entityID = DAT_EntityState.entityArray[entityID].nextEntityOnThisTileByID;
                        }
                        ++t2;
                    } while (t2 < DAT_TileMapState.constructionTileCount);
                }
                if (newController != 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID != newController
                        && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner
                            == DAT_GameSynchronyState.currentPlayerSlotID) {
                        DAT_SFXState.playWAVSFX(SFX_WeLostControlOfAGatehouse);
                    }
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID = newController;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                        = OpenSHC::Map::Buildings::Enums::GC_OPEN;
                    this->applyGateOrDrawbridgeOpenCloseChange(DAT_CurrentBuildingID, TRUE, FALSE);
                }
            }

            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID != 0) {
                // Captured gatehouses are released once the owner is back in control
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID
                    == DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID = 0;
                }
                return;
            }

            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateKeepClosedTimer > 0) {
                --DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateKeepClosedTimer;
                if (DAT_GameState.playerDataArray[gateOwner].enemies == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateKeepClosedTimer = 0;
                }
            }
            // Gatehouses of players without human or AI control are not operated
            if (DAT_GameSynchronyState
                        .currentPlayerFullIDArray[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner]
                    == -1
                && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID == 0
                    || DAT_GameSynchronyState.currentPlayerFullIDArray
                            [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].capturingPlayerID]
                        == -1)
                && DAT_GameState.playerDataArray[gateOwner].aiPlayerState == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCloseOpenTimer = 0;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCloseOpenTimer < 0) {
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCloseOpenTimer > 0) {
                --DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCloseOpenTimer;
                return;
            }
            if (DAT_GameState.gameTicksLoadBalancer % 50
                != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed % 50) {
                return;
            }

            // Close the gate when enemies come near, open it again when they have been gone for a while.
            bool enemyNear = false;
            for (int i = 0; i < DAT_GameState.playerDataArray[gateOwner].enemies; ++i) {
                int const enemyID = DAT_GameState.playerDataArray[gateOwner].enemyIDArray[i];
                if (DAT_UnitsState.units[enemyID].uid
                        != DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList[gateOwner][i]
                    || DAT_UnitsState.units[enemyID].unitType == OpenSHC::Map::Units::UT_LIONSHWOLF
                    || DAT_UnitsState.units[enemyID].isSelectable_OR_matchTime == 0) {
                    continue;
                }
                int distanceX;
                if (gateMicroX > DAT_UnitsState.units[enemyID].microXPosition) {
                    distanceX = gateMicroX - DAT_UnitsState.units[enemyID].microXPosition;
                } else {
                    distanceX = DAT_UnitsState.units[enemyID].microXPosition - gateMicroX;
                }
                int distanceY;
                if (gateMicroY > DAT_UnitsState.units[enemyID].microYPosition) {
                    distanceY = gateMicroY - DAT_UnitsState.units[enemyID].microYPosition;
                } else {
                    distanceY = DAT_UnitsState.units[enemyID].microYPosition - gateMicroY;
                }
                int distance;
                if (distanceX >= distanceY) {
                    distance = distanceX;
                } else {
                    distance = distanceY;
                }
                if (distance < GAO_ENEMY_NEAR_DISTANCE) {
                    enemyNear = true;
                    break;
                }
            }
            if (enemyNear) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateKeepClosedTimer = GAO_KEEP_CLOSED_TICKS;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                    == OpenSHC::Map::Buildings::Enums::GP_OPEN) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                        = OpenSHC::Map::Buildings::Enums::GC_CLOSE;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x2b6 = 10;
                    this->applyGateOrDrawbridgeOpenCloseChange(DAT_CurrentBuildingID, FALSE, FALSE);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateKeepClosedTimer == 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                    == OpenSHC::Map::Buildings::Enums::GP_CLOSED) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                    = OpenSHC::Map::Buildings::Enums::GC_OPEN;
                this->applyGateOrDrawbridgeOpenCloseChange(DAT_CurrentBuildingID, TRUE, FALSE);
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                == OpenSHC::Map::Buildings::Enums::GP_OPEN) {
                this->applyGateOrDrawbridgeOpenCloseChange(DAT_CurrentBuildingID, TRUE, FALSE);
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                == OpenSHC::Map::Buildings::Enums::GP_CLOSED) {
                this->applyGateOrDrawbridgeOpenCloseChange(DAT_CurrentBuildingID, FALSE, FALSE);
            }
        }

    }
}
}
