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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00406910
        // FUNCTION: STRONGHOLDCRUSADER 0x00406900
        void EntityState::processSeaGulls(int seagullID)
        {
            int const entityID = this->seagullArray[seagullID].entityID;
            if (this->seagullArray[seagullID].diveCountdown != 0) {
                this->seagullArray[seagullID].diveCountdown--;
                if (this->seagullArray[seagullID].diveCountdown != 0) {
                    return;
                }
                this->entityArray[entityID].targetX = this->entityArray[entityID].microX;
                this->entityArray[entityID].targetY = this->entityArray[entityID].microY;
                DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                    this->entityArray[entityID].yPosition, DE::SHCDE::FX_GULL_SURFACE);
            }
            if (abs(this->entityArray[entityID].microX - this->entityArray[entityID].targetX) < 3
                && abs(this->entityArray[entityID].microY - this->entityArray[entityID].targetY) < 3) {
                if ((this->seagullArray[seagullID].randomNumber ^ this->entityArray[entityID].rng_1
                        ^ SEC_RNG.currentNumber2)
                        % 500
                    == 123) {
                    int const newMicroX = this->entityArray[entityID].microStepX + this->entityArray[entityID].microX;
                    int const newMicroY = this->entityArray[entityID].microStepY + this->entityArray[entityID].microY;
                    if (DAT_ViewportRenderState.xyAreValid(newMicroX / 8, newMicroY / 8)) {
                        int const oldY = this->entityArray[entityID].microY / 8;
                        int const oldX = this->entityArray[entityID].microX / 8;
                        if (DAT_ViewportRenderState.xyAreValid(oldX, oldY)
                            && (DAT_TileMapState
                                    .LogicLayer[DAT_ViewportRenderState.translationMatrix[newMicroY / 8].addXgetTile
                                        + newMicroX / 8]
                                & LogicHelpers::L_SEA)
                            && (DAT_TileMapState
                                    .LogicLayer[DAT_ViewportRenderState.translationMatrix[oldY].addXgetTile + oldX]
                                & LogicHelpers::L_SEA)) {
                            this->seagullArray[seagullID].diveCountdown = 160;
                            this->setProjectileTargetPosition(entityID, this->entityArray[entityID].microX,
                                this->entityArray[entityID].microY, 250, newMicroX, newMicroY, 0);
                            DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                                this->entityArray[entityID].yPosition, DE::SHCDE::FX_GULL);
                            return;
                        }
                    }
                }
                double radians = (this->seagullArray[seagullID].angle - 180) * 3.1415926535 / 180.0;
                this->seagullArray[seagullID].angle
                    = this->seagullArray[seagullID].circleDirection * 20 + this->seagullArray[seagullID].angle;
                if (this->seagullArray[seagullID].angle >= 360) {
                    SEC_RNG.nextRandomNumber1();
                    if (SEC_RNG.currentNumber1 % 5 == 1) {
                        DAT_SFXState.playSFXAtLocation(this->entityArray[entityID].xPosition,
                            this->entityArray[entityID].yPosition, DE::SHCDE::FX_GULL);
                    }
                    this->seagullArray[seagullID].angle -= 360;
                    if (this->seagullArray[seagullID].radiusCyclePhase < 0) {
                        this->seagullArray[seagullID].circleRadius++;
                    } else if (this->seagullArray[seagullID].radiusCyclePhase > 0) {
                        this->seagullArray[seagullID].circleRadius--;
                    }
                    if (this->seagullArray[seagullID].circleRadius < 24) {
                        this->seagullArray[seagullID].circleRadius = 24;
                    }
                    if (this->seagullArray[seagullID].circleRadius > 80) {
                        this->seagullArray[seagullID].circleRadius = 80;
                    }
                    this->seagullArray[seagullID].radiusCyclePhase++;
                    if (this->seagullArray[seagullID].radiusCyclePhase >= 20) {
                        this->seagullArray[seagullID].radiusCyclePhase = -20;
                    }
                }
                if (this->seagullArray[seagullID].angle < 0) {
                    this->seagullArray[seagullID].angle += 360;
                    if (this->seagullArray[seagullID].radiusCyclePhase < 0) {
                        this->seagullArray[seagullID].circleRadius++;
                    } else if (this->seagullArray[seagullID].radiusCyclePhase > 0) {
                        this->seagullArray[seagullID].circleRadius--;
                    }
                    if (this->seagullArray[seagullID].circleRadius < 24) {
                        this->seagullArray[seagullID].circleRadius = 24;
                    }
                    if (this->seagullArray[seagullID].circleRadius > 80) {
                        this->seagullArray[seagullID].circleRadius = 80;
                    }
                    this->seagullArray[seagullID].radiusCyclePhase++;
                    if (this->seagullArray[seagullID].radiusCyclePhase >= 20) {
                        this->seagullArray[seagullID].radiusCyclePhase = -20;
                    }
                }
                double const radius = this->seagullArray[seagullID].circleRadius;
                int const circleX = (long)(sin(radians) * radius);
                int const circleY = (long)(cos(radians) * radius);
                radians = (this->seagullArray[seagullID].angle_2 - 180) * 3.1415926535 / 180.0;
                this->seagullArray[seagullID].angle_2
                    = this->seagullArray[seagullID].angleStep + this->seagullArray[seagullID].angle_2;
                if (this->seagullArray[seagullID].angle_2 >= 360) {
                    this->seagullArray[seagullID].angle_2 -= 360;
                }
                if (this->seagullArray[seagullID].angle_2 < 0) {
                    this->seagullArray[seagullID].angle_2 += 360;
                }
                double const radius2 = this->seagullArray[seagullID].orbitRadius;
                this->seagullArray[seagullID].x_2
                    = (short)(long)(sin(radians) * radius2) + this->seagullArray[seagullID].x;
                this->seagullArray[seagullID].y_2
                    = (short)(long)(cos(radians) * radius2) + this->seagullArray[seagullID].y;
                this->setProjectileTargetPosition(entityID, this->entityArray[entityID].microX,
                    this->entityArray[entityID].microY, this->entityArray[entityID].height,
                    this->seagullArray[seagullID].x_2 + circleX, this->seagullArray[seagullID].y_2 + circleY, 250);
            }
            if ((abs(this->seagullArray[seagullID].x - this->seagullArray[seagullID].x_3) < 2
                    && abs(this->seagullArray[seagullID].y - this->seagullArray[seagullID].y_3) < 2)
                || this->seagullArray[seagullID].pathMajorLength <= 0) {
                if (this->seagullArray[seagullID].newDestinationCountdown > 0) {
                    this->seagullArray[seagullID].newDestinationCountdown--;
                    return;
                }
                this->seagullArray[seagullID].newDestinationCountdown = SEC_RNG.currentNumber2 % 400 + 400;
                DAT_PathFindingState.findFurthestSeaTile((SEC_RNG.currentNumber2 >> 4) % 200 + 400,
                    this->seagullArray[seagullID].x / 8, this->seagullArray[seagullID].y / 8);
                this->seagullArray[seagullID].x_3 = (short)DAT_PathFindingState.ALG_ResultX * 8;
                this->seagullArray[seagullID].y_3 = (short)DAT_PathFindingState.ALG_ResultY * 8;
                this->initializeSeagullMovementVector(seagullID, this->seagullArray[seagullID].x,
                    this->seagullArray[seagullID].y, this->seagullArray[seagullID].x_3,
                    this->seagullArray[seagullID].y_3);
                this->seagullArray[seagullID].pathStepDelay = 10;
                return;
            }
            this->seagullArray[seagullID].pathStepDelay--;
            if (this->seagullArray[seagullID].pathStepDelay > 0) {
                return;
            }
            this->seagullArray[seagullID].pathStepDelay = 10;
            this->seagullArray[seagullID].pathMajorLength--;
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
                this->seagullArray[seagullID].y += this->seagullArray[seagullID].pathStepY;
                return;
            }
            if (axisCase == 4) {
                if (this->seagullArray[seagullID].pathError > 0) {
                    this->seagullArray[seagullID].x
                        = this->seagullArray[seagullID].pathStepX + this->seagullArray[seagullID].x;
                    this->seagullArray[seagullID].y += this->seagullArray[seagullID].pathStepY;
                    this->seagullArray[seagullID].pathError
                        = this->seagullArray[seagullID].pathErrorStepDiagonal + this->seagullArray[seagullID].pathError;
                    return;
                }
                this->seagullArray[seagullID].x
                    = this->entityArray[entityID].microStepX + this->seagullArray[seagullID].x;
                this->seagullArray[seagullID].pathError
                    = this->seagullArray[seagullID].pathErrorStepStraight + this->seagullArray[seagullID].pathError;
                return;
            }
            if (axisCase == 3) {
                if (this->seagullArray[seagullID].pathError > 0) {
                    this->seagullArray[seagullID].x
                        = this->seagullArray[seagullID].pathStepX + this->seagullArray[seagullID].x;
                    this->seagullArray[seagullID].y += this->seagullArray[seagullID].pathStepY;
                    this->seagullArray[seagullID].pathError
                        = this->seagullArray[seagullID].pathErrorStepDiagonal + this->seagullArray[seagullID].pathError;
                    return;
                }
                this->seagullArray[seagullID].y += this->seagullArray[seagullID].pathStepY;
                this->seagullArray[seagullID].pathError
                    = this->seagullArray[seagullID].pathErrorStepStraight + this->seagullArray[seagullID].pathError;
            }
        }

    }
}
}
