#include "../Entities.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/Entities/Enums/FirePhase.hpp"
#include "OpenSHC/Map/EntitiesConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00405690
    // FUNCTION: STRONGHOLDCRUSADER 0x00405680
    void Entities::UpdateFireEntity()
    {
        // fireParameter_0xb6 is the fire strength (spreading passes it on one lower), someTracker the FirePhase
        // (negative while the fire is about to start)
        short const fireStrength = DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength;
        if (fireStrength == 5) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 8;
        } else if (fireStrength == 4) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 9;
        } else if (fireStrength == 3) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 12;
        } else if (fireStrength == 2) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 14;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 16;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].gmID = IO::Graphics::GID_BODY_FIRE;
        short const firePhase = DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState;
        int frame = 0;
        if (firePhase < 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 32;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState++;
            frame = 1;
        } else if (firePhase == Entities::Enums::FP_STARTING) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength >= 3) {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 & 0x80) {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames3[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                } else {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].gmID = IO::Graphics::GID_BODY_FIRE_2;
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames5[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                }
            } else {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength == 2) {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames1[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                } else {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames2[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                }
            }
        } else if (firePhase == Entities::Enums::FP_BURNING) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength >= 3) {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 & 0x80) {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames7[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                } else {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].gmID = IO::Graphics::GID_BODY_FIRE_2;
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames8[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                }
            } else {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength == 2) {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames1[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                } else {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames2[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                }
            }
        } else if (firePhase == Entities::Enums::FP_BURNT_OUT) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength >= 3) {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 & 0x80) {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames4[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                } else {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].gmID = IO::Graphics::GID_BODY_FIRE_2;
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames6[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                }
            } else {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength == 2) {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames1[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                } else {
                    frame = DAT_EntityDefinedData
                                .FireAnimationFrames2[DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame];
                }
            }
        }
        if (frame <= 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 0;
            short const phase = DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState;
            if (phase == Entities::Enums::FP_STARTING) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState = Entities::Enums::FP_BURNING;
            } else if (phase == Entities::Enums::FP_BURNING) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter++;
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter
                        == Entities::FBR_WEAKEN_AT_BURN_COUNT
                    && DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength
                        > Entities::FBR_WEAKENED_STRENGTH) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength = Entities::FBR_WEAKENED_STRENGTH;
                }
                DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter++;
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter
                    > Entities::FBR_BURN_OUT_ABOVE_BURN_COUNT) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState
                        = Entities::Enums::FP_BURNT_OUT;
                }
                if (DAT_TileMapState.BuildingLayer[DAT_EntityState.entityArray[DAT_CurrentEntityID].tile] != 0
                    && DAT_BuildingsState.getBuildingFlammabilityFactor(
                        DAT_TileMapState.BuildingLayer[DAT_EntityState.entityArray[DAT_CurrentEntityID].tile])) {
                    if (DAT_BuildingsState
                            .buildings[DAT_TileMapState
                                    .BuildingLayer[DAT_EntityState.entityArray[DAT_CurrentEntityID].tile]]
                            .fireDuration
                        != 0) {
                        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength
                            < Entities::FBR_BURNING_BUILDING_MIN_STRENGTH) {
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength
                                = Entities::FBR_BURNING_BUILDING_MIN_STRENGTH;
                        }
                        DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState
                            = Entities::Enums::FP_BURNING;
                        DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter = 0;
                    } else {
                        DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState
                            = Entities::Enums::FP_BURNT_OUT;
                    }
                }
            } else if (phase == Entities::Enums::FP_BURNT_OUT) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = Entities::Enums::ELS_REMOVE;
            }
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = frame;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].firePhase_OR_flagState == Entities::Enums::FP_STARTING
            && DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame == 1) {
            short const neighbour = DAT_EntityState.entityArray[DAT_CurrentEntityID].spreadNeighbourIndex;
            int const tile = DAT_EntityState.entityArray[DAT_CurrentEntityID].tile;
            int const height = DAT_TileMapState.HeightLayer[tile];
            // field_0xb8 walks the neighbours to spread to (not a Direction): x - 1, x + 1, y + 1, y - 1
            if (neighbour < 4 && DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength > 1) {
                if (neighbour == 0) {
                    if (abs(height - DAT_TileMapState.getTotalHeightAtTile(tile - 1))
                        < Entities::FBR_MAX_SPREAD_HEIGHT_DIFFERENCE) {
                        Map::Entities::IgniteFireAtMiniTile(DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microX - 8,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microY,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].height,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength - 1,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireIntensity);
                    }
                } else if (neighbour == 1) {
                    if (abs(height - DAT_TileMapState.getTotalHeightAtTile(tile + 1))
                        < Entities::FBR_MAX_SPREAD_HEIGHT_DIFFERENCE) {
                        Map::Entities::IgniteFireAtMiniTile(DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microX + 8,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microY,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].height,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength - 1,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireIntensity);
                    }
                } else if (neighbour == 2) {
                    int const neighbourTile = DAT_EntityState.entityArray[DAT_CurrentEntityID].xPosition
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition + 1]
                              .addXgetTile;
                    if (abs(height - DAT_TileMapState.getTotalHeightAtTile(neighbourTile))
                        < Entities::FBR_MAX_SPREAD_HEIGHT_DIFFERENCE) {
                        Map::Entities::IgniteFireAtMiniTile(DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microX,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microY + 8,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].height,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength - 1,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireIntensity);
                    }
                } else if (neighbour == 3) {
                    int const neighbourTile = DAT_EntityState.entityArray[DAT_CurrentEntityID].xPosition
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition - 1]
                              .addXgetTile;
                    if (abs(height - DAT_TileMapState.getTotalHeightAtTile(neighbourTile))
                        < Entities::FBR_MAX_SPREAD_HEIGHT_DIFFERENCE) {
                        Map::Entities::IgniteFireAtMiniTile(DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microX,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].microY - 8,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].height,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireStrength - 1,
                            DAT_EntityState.entityArray[DAT_CurrentEntityID].fireIntensity);
                    }
                }
                DAT_EntityState.entityArray[DAT_CurrentEntityID].spreadNeighbourIndex++;
            }
        }
        if (!(DAT_TileMapState.LogicLayer[DAT_EntityState.entityArray[DAT_CurrentEntityID].tile]
                & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE
                    | Map::LogicHelpers::L_ROCKY | Map::LogicHelpers::L_WALL_OR_GATEHOUSE | Map::LogicHelpers::L_RIVER
                    | Map::LogicHelpers::L_FORD | Map::LogicHelpers::L_CRENEL_MERLON
                    | Map::LogicHelpers::L_FARM_FIELD_HOP | Map::LogicHelpers::L_FARM_FIELD_DAIRY
                    | Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE | Map::LogicHelpers::L_MARSH
                    | Map::LogicHelpers::L_OIL))) {
            DAT_EntityState.processFireDamageToUnitsAtTile(DAT_EntityState.entityArray[DAT_CurrentEntityID].tile,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].owner,
                DAT_EntityState.entityArray[DAT_CurrentEntityID].fireIntensity);
        }
    }

}
}
