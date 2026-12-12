#include "../EntityState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

#include "math.h"
#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Entities {

        using DE::SHCDE::eSFX;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00406900
        void EntityState::processSeaGulls(int seagullID)
        {
            int const entityID = this->seagullArray[seagullID].entityID;
            if (this->seagullArray[seagullID].someCountDown != 0) {
                this->seagullArray[seagullID].someCountDown = this->seagullArray[seagullID].someCountDown - 1;
                if (this->seagullArray[seagullID].someCountDown != 0) {
                    return;
                }
                this->entityArray[entityID].targetX = this->entityArray[entityID].microX;
                this->entityArray[entityID].targetY = this->entityArray[entityID].microY;
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                    this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                    DE::SHCDE::FX_GULL_SURFACE);
            }
            if (abs(this->entityArray[entityID].microX - this->entityArray[entityID].targetX) < 3
                && abs(this->entityArray[entityID].microY - this->entityArray[entityID].targetY) < 3) {
                if ((this->seagullArray[seagullID].randomNumber ^ this->entityArray[entityID].rng_1
                        ^ SEC_RNG::instance.currentNumber2)
                        % 500
                    == 123) {
                    int const newMicroX = this->entityArray[entityID].someMicroX + this->entityArray[entityID].microX;
                    int const newMicroY = this->entityArray[entityID].someMicroY + this->entityArray[entityID].microY;
                    if (MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid,
                            DAT_ViewportRenderState::ptr)(newMicroX / 8, newMicroY / 8)) {
                        int const oldY = this->entityArray[entityID].microY / 8;
                        int const oldX = this->entityArray[entityID].microX / 8;
                        if (MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid,
                                DAT_ViewportRenderState::ptr)(oldX, oldY)
                            && (DAT_TileMapState::instance.LogicLayer
                                    [DAT_ViewportRenderState::instance.translationMatrix[newMicroY / 8].addXgetTile
                                        + newMicroX / 8]
                                & LogicHelpers::L_SEA)
                            && (DAT_TileMapState::instance
                                    .LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[oldY].addXgetTile
                                        + oldX]
                                & LogicHelpers::L_SEA)) {
                            this->seagullArray[seagullID].someCountDown = 160;
                            MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::setProjectileTargetPosition, this)(
                                entityID, this->entityArray[entityID].microX, this->entityArray[entityID].microY, 250,
                                newMicroX, newMicroY, 0);
                            MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                                DE::SHCDE::FX_GULL);
                            return;
                        }
                    }
                }
                double radians = (this->seagullArray[seagullID].angle - 180) * 3.1415926535 / 180.0;
                this->seagullArray[seagullID].angle
                    = this->seagullArray[seagullID].someAngle * 20 + this->seagullArray[seagullID].angle;
                if (this->seagullArray[seagullID].angle >= 360) {
                    MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber1, SEC_RNG::ptr)();
                    if (SEC_RNG::instance.currentNumber1 % 5 == 1) {
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition,
                            DE::SHCDE::FX_GULL);
                    }
                    this->seagullArray[seagullID].angle = this->seagullArray[seagullID].angle - 360;
                    if (this->seagullArray[seagullID].field_0x1a < 0) {
                        this->seagullArray[seagullID].unknownCounter_0x16
                            = this->seagullArray[seagullID].unknownCounter_0x16 + 1;
                    } else if (this->seagullArray[seagullID].field_0x1a > 0) {
                        this->seagullArray[seagullID].unknownCounter_0x16
                            = this->seagullArray[seagullID].unknownCounter_0x16 - 1;
                    }
                    if (this->seagullArray[seagullID].unknownCounter_0x16 < 24) {
                        this->seagullArray[seagullID].unknownCounter_0x16 = 24;
                    }
                    if (this->seagullArray[seagullID].unknownCounter_0x16 > 80) {
                        this->seagullArray[seagullID].unknownCounter_0x16 = 80;
                    }
                    this->seagullArray[seagullID].field_0x1a = this->seagullArray[seagullID].field_0x1a + 1;
                    if (this->seagullArray[seagullID].field_0x1a >= 20) {
                        this->seagullArray[seagullID].field_0x1a = -20;
                    }
                }
                if (this->seagullArray[seagullID].angle < 0) {
                    this->seagullArray[seagullID].angle = this->seagullArray[seagullID].angle + 360;
                    if (this->seagullArray[seagullID].field_0x1a < 0) {
                        this->seagullArray[seagullID].unknownCounter_0x16
                            = this->seagullArray[seagullID].unknownCounter_0x16 + 1;
                    } else if (this->seagullArray[seagullID].field_0x1a > 0) {
                        this->seagullArray[seagullID].unknownCounter_0x16
                            = this->seagullArray[seagullID].unknownCounter_0x16 - 1;
                    }
                    if (this->seagullArray[seagullID].unknownCounter_0x16 < 24) {
                        this->seagullArray[seagullID].unknownCounter_0x16 = 24;
                    }
                    if (this->seagullArray[seagullID].unknownCounter_0x16 > 80) {
                        this->seagullArray[seagullID].unknownCounter_0x16 = 80;
                    }
                    this->seagullArray[seagullID].field_0x1a = this->seagullArray[seagullID].field_0x1a + 1;
                    if (this->seagullArray[seagullID].field_0x1a >= 20) {
                        this->seagullArray[seagullID].field_0x1a = -20;
                    }
                }
                double const radius = this->seagullArray[seagullID].unknownCounter_0x16;
                int const circleX = (long)(sin(radians) * radius);
                int const circleY = (long)(cos(radians) * radius);
                radians = (this->seagullArray[seagullID].angle_2 - 180) * 3.1415926535 / 180.0;
                this->seagullArray[seagullID].angle_2
                    = this->seagullArray[seagullID].angleStep + this->seagullArray[seagullID].angle_2;
                if (this->seagullArray[seagullID].angle_2 >= 360) {
                    this->seagullArray[seagullID].angle_2 = this->seagullArray[seagullID].angle_2 - 360;
                }
                if (this->seagullArray[seagullID].angle_2 < 0) {
                    this->seagullArray[seagullID].angle_2 = this->seagullArray[seagullID].angle_2 + 360;
                }
                double const radius2 = this->seagullArray[seagullID].numberBetween60And100;
                this->seagullArray[seagullID].x_2
                    = (short)(long)(sin(radians) * radius2) + this->seagullArray[seagullID].x;
                this->seagullArray[seagullID].y_2
                    = (short)(long)(cos(radians) * radius2) + this->seagullArray[seagullID].y;
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::setProjectileTargetPosition, this)(entityID,
                    this->entityArray[entityID].microX, this->entityArray[entityID].microY,
                    this->entityArray[entityID].height, this->seagullArray[seagullID].x_2 + circleX,
                    this->seagullArray[seagullID].y_2 + circleY, 250);
            }
            if ((abs(this->seagullArray[seagullID].x - this->seagullArray[seagullID].x_3) < 2
                    && abs(this->seagullArray[seagullID].y - this->seagullArray[seagullID].y_3) < 2)
                || this->seagullArray[seagullID].pathMajorLength <= 0) {
                if (this->seagullArray[seagullID].rngMax799_countdown > 0) {
                    this->seagullArray[seagullID].rngMax799_countdown
                        = this->seagullArray[seagullID].rngMax799_countdown - 1;
                    return;
                }
                this->seagullArray[seagullID].rngMax799_countdown = SEC_RNG::instance.currentNumber2 % 400 + 400;
                MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::findFurthestSeaTile,
                    DAT_PathFindingState::ptr)((SEC_RNG::instance.currentNumber2 >> 4) % 200 + 400,
                    this->seagullArray[seagullID].x / 8, this->seagullArray[seagullID].y / 8);
                this->seagullArray[seagullID].x_3 = (short)DAT_PathFindingState::instance.ALG_ResultX * 8;
                this->seagullArray[seagullID].y_3 = (short)DAT_PathFindingState::instance.ALG_ResultY * 8;
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::initializeSeagullMovementVector, this)(seagullID,
                    this->seagullArray[seagullID].x, this->seagullArray[seagullID].y, this->seagullArray[seagullID].x_3,
                    this->seagullArray[seagullID].y_3);
                this->seagullArray[seagullID].pathStepDelay = 10;
                return;
            }
            this->seagullArray[seagullID].pathStepDelay = this->seagullArray[seagullID].pathStepDelay - 1;
            if (this->seagullArray[seagullID].pathStepDelay > 0) {
                return;
            }
            this->seagullArray[seagullID].pathStepDelay = 10;
            this->seagullArray[seagullID].pathMajorLength = this->seagullArray[seagullID].pathMajorLength - 1;
            short const axisCase = this->seagullArray[seagullID].pathAxisCase;
            if (axisCase == 0) {
                return;
            }
            if (axisCase == 2) {
                this->seagullArray[seagullID].x
                    = this->seagullArray[seagullID].pathStepX + this->seagullArray[seagullID].x;
                return;
            }
            if (axisCase == 1) {
                this->seagullArray[seagullID].y
                    = this->seagullArray[seagullID].y + this->seagullArray[seagullID].pathStepY;
                return;
            }
            if (axisCase == 4) {
                if (this->seagullArray[seagullID].pathError > 0) {
                    this->seagullArray[seagullID].x
                        = this->seagullArray[seagullID].pathStepX + this->seagullArray[seagullID].x;
                    this->seagullArray[seagullID].y
                        = this->seagullArray[seagullID].y + this->seagullArray[seagullID].pathStepY;
                    this->seagullArray[seagullID].pathError
                        = this->seagullArray[seagullID].pathErrorStepDiagonal + this->seagullArray[seagullID].pathError;
                    return;
                }
                this->seagullArray[seagullID].x
                    = this->entityArray[entityID].someMicroX + this->seagullArray[seagullID].x;
                this->seagullArray[seagullID].pathError
                    = this->seagullArray[seagullID].pathErrorStepStraight + this->seagullArray[seagullID].pathError;
                return;
            }
            if (axisCase == 3) {
                if (this->seagullArray[seagullID].pathError > 0) {
                    this->seagullArray[seagullID].x
                        = this->seagullArray[seagullID].pathStepX + this->seagullArray[seagullID].x;
                    this->seagullArray[seagullID].y
                        = this->seagullArray[seagullID].y + this->seagullArray[seagullID].pathStepY;
                    this->seagullArray[seagullID].pathError
                        = this->seagullArray[seagullID].pathErrorStepDiagonal + this->seagullArray[seagullID].pathError;
                    return;
                }
                this->seagullArray[seagullID].y
                    = this->seagullArray[seagullID].y + this->seagullArray[seagullID].pathStepY;
                this->seagullArray[seagullID].pathError
                    = this->seagullArray[seagullID].pathErrorStepStraight + this->seagullArray[seagullID].pathError;
            }
        }

    }
}
}
