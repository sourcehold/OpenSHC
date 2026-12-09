#include "../Entities.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x00405680
    void Entities::UpdateFireEntity()
    {
        // No enums yet: fireParameter_0xb6 is the fire strength (spreading passes it on one lower), someTracker is
        // the fire phase (0 starting, 1 burning, 2 burnt out)
        short const fireParameter
            = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6;
        if (fireParameter == 5) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 8;
        } else if (fireParameter == 4) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 9;
        } else if (fireParameter == 3) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 12;
        } else if (fireParameter == 2) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 14;
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 16;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].gmID = IO::Graphics::GID_BODY_FIRE;
        short const tracker = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker;
        int frame = 0;
        if (tracker < 0) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 32;
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker++;
            frame = 1;
        } else if (tracker == 0) {
            if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 >= 3) {
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].rng_1 & 0x80) {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames3[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                } else {
                    DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].gmID
                        = IO::Graphics::GID_BODY_FIRE_2;
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames5[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                }
            } else {
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 == 2) {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames1[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                } else {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames2[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                }
            }
        } else if (tracker == 1) {
            if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 >= 3) {
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].rng_1 & 0x80) {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames7[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                } else {
                    DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].gmID
                        = IO::Graphics::GID_BODY_FIRE_2;
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames8[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                }
            } else {
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 == 2) {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames1[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                } else {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames2[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                }
            }
        } else if (tracker == 2) {
            if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 >= 3) {
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].rng_1 & 0x80) {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames4[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                } else {
                    DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].gmID
                        = IO::Graphics::GID_BODY_FIRE_2;
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames6[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                }
            } else {
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 == 2) {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames1[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                } else {
                    frame
                        = (char)DAT_EntityDefinedData::instance
                              .FireAnimationFrames2[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance]
                                      .unknownAnimationFrameRelated];
                }
            }
        }
        if (frame <= 0) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated = 0;
            short const state = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker;
            if (state == 0) {
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker = 1;
            } else if (state == 1) {
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround++;
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround == 6
                    && DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 > 2) {
                    DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 = 2;
                }
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround++;
                if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround > 8) {
                    DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker = 2;
                }
                if (DAT_TileMapState::instance
                            .BuildingLayer[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].tile]
                        != 0
                    && MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::getBuildingFlammabilityFactor,
                        DAT_BuildingsState::ptr)(DAT_TileMapState::instance.BuildingLayer
                            [DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].tile])) {
                    if (DAT_BuildingsState::instance
                            .buildings[DAT_TileMapState::instance.BuildingLayer
                                    [DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].tile]]
                            .fireDuration
                        != 0) {
                        if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6
                            < 3) {
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 = 3;
                        }
                        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker = 1;
                        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someCounter_OR_hitGround
                            = 0;
                    } else {
                        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker = 2;
                    }
                }
            } else if (state == 2) {
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].logicalState
                    = Entities::Enums::ELS_REMOVE;
            }
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].graphicType2 = frame;
        }
        if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].someTracker == 0
            && DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated == 1) {
            short const direction = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].field_0xb8;
            int const tile = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].tile;
            int const height = DAT_TileMapState::instance.HeightLayer[tile];
            // field_0xb8 walks the neighbours to spread to: x - 1, x + 1, y + 1, y - 1
            if (direction < 4
                && DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 > 1) {
                if (direction == 0) {
                    if (abs(height
                            - MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(
                                tile - 1))
                        < 25) {
                        MACRO_CALL(Map::Entities_Func::IgniteFireAtMiniTile)(
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].owner,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microX - 8,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microY,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].height,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 - 1,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireIntensity);
                    }
                } else if (direction == 1) {
                    if (abs(height
                            - MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(
                                tile + 1))
                        < 25) {
                        MACRO_CALL(Map::Entities_Func::IgniteFireAtMiniTile)(
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].owner,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microX + 8,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microY,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].height,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 - 1,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireIntensity);
                    }
                } else if (direction == 2) {
                    int const neighbourTile
                        = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].xPosition
                        + DAT_ViewportRenderState::instance
                              .translationMatrix
                                  [DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].yPosition + 1]
                              .addXgetTile;
                    if (abs(height
                            - MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(
                                neighbourTile))
                        < 25) {
                        MACRO_CALL(Map::Entities_Func::IgniteFireAtMiniTile)(
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].owner,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microX,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microY + 8,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].height,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 - 1,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireIntensity);
                    }
                } else if (direction == 3) {
                    int const neighbourTile
                        = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].xPosition
                        + DAT_ViewportRenderState::instance
                              .translationMatrix
                                  [DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].yPosition - 1]
                              .addXgetTile;
                    if (abs(height
                            - MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(
                                neighbourTile))
                        < 25) {
                        MACRO_CALL(Map::Entities_Func::IgniteFireAtMiniTile)(
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].owner,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microX,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].microY - 8,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].height,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireParameter_0xb6 - 1,
                            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireIntensity);
                    }
                }
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].field_0xb8++;
            }
        }
        if (!(DAT_TileMapState::instance
                    .LogicLayer[DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].tile]
                & (Map::LogicHelpers::L_SEA | Map::LogicHelpers::L_BORDER | Map::LogicHelpers::L_BORDER_EDGE
                    | Map::LogicHelpers::L_ROCKY | Map::LogicHelpers::L_WALL_OR_GATEHOUSE | Map::LogicHelpers::L_RIVER
                    | Map::LogicHelpers::L_FORD | Map::LogicHelpers::L_CRENEL_VARIATIONUnk
                    | Map::LogicHelpers::L_FARM_FIELD_HOP | Map::LogicHelpers::L_FARM_FIELD_DAIRY
                    | Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE | Map::LogicHelpers::L_MARSH
                    | Map::LogicHelpers::L_OIL))) {
            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::processFireDamageToUnitsAtTile, DAT_EntityState::ptr)(
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].tile,
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].owner,
                DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].fireIntensity);
        }
    }

}
}
