#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041D520
    // FUNCTION: STRONGHOLDCRUSADER 0x0041D510
    void Buildings::UpdateQuarry()
    {
        int workerCount = 0;
        int const variant = SEC_RNG.currentNumber2 & 3;
        int const stockpileID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].quarryStockpileID;
        DAT_GameState.playerDataArray[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner].countStoneQuarries
            += 1;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter == 1
            && DAT_GameSynchronyState.currentGameMode == 0) {
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0) {
            workerCount = 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[1] != 0) {
            workerCount += 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[2] != 0) {
            workerCount += 1;
        }

        // The puller (state, campgroundVclock), the ox (field_0x11a, extraAnimationFrame1), the pryer
        // (killingPitField, extraAnimationFrame2) and the mason (field_0x11e, extraAnimationFrame3) wait on each
        // other. The QuarryAnimationFrames* tables are declared byte, but the original reads them signed
        BOOLEnum done = FALSE;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[1] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        } else if (workerCount < 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 1;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 1;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames1
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = f;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PULLER_LOWER);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 33;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames2
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = f + 1;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 3) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PULLER_STRAIN);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 56) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PULLER_IMPACT);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 18;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames3
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = f + 1;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PULLER_ROCK);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames4
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = f + 1;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PULLER_RETURN);
                }
            }
            if (done) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 7) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 9) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 3;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 0) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 5;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 6;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
                }
            }
        }

        {
            done = FALSE;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 122;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames5
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = f + 61;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 85;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames6
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = f + 83;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 102;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryOxState5AnimationFrames
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = f + 102;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames7
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = f + 108;
                }
            }
            if (done) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 7) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 1;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 2) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 9) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 3;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 3) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 4;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 4) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 0) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 5;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 5) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 6;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 6) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 0;
                }
            }
        }

        done = FALSE;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        } else if (workerCount < 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 123;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames8
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 122;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames9
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 122;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames10
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 122;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames11
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 134;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames12
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 134;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 23) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames13
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 134;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 23) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 45) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames14
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 134;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 24) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 == 56) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PRYER_LEVER);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 7) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 141;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 8) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames15
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 141;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 9) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames16
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 165;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 10) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames17
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = f + 185;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 11) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 >= 10) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    done = TRUE;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 191;
            }
            if (done) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 2) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = variant + 3;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 6) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 7;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 7) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 2) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 8;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 8) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 9;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 9) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 10;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 10) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 11;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 <= 11) {
                    // Wait while the linked stockpile holds 47 stone or more
                    if (DAT_BuildingsState.getBuildingResourceAmountByUid(stockpileID,
                            DAT_BuildingsState.buildings[stockpileID].uid, OpenSHC::Game::Resources::RT_STONE)
                        < 47) {
                        if (variant == 0) {
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 0;
                        } else if (variant == 1) {
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 2;
                        } else {
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 1;
                        }
                    }
                }
            }
        }

        done = FALSE;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[2] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        } else if (workerCount < 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 193;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 193;
                done = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames18
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = f + 193;
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 42) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CHIP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 52) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CHIP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 65) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CRUMBLE);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 100) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CHIP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 115) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CRUMBLE);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 142) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CHIP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 150) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MASON_CRUMBLE);
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames19
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = f + 193;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames20
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = f + 193;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                char const f = (char)DAT_BuildingDefinedData.QuarryAnimationFrames21
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3];
                if (f <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    done = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = f + 193;
                }
            }
            if (done) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 == 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 6) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 = 1;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 <= 4) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState3 = 0;
                    DAT_BuildingsState.addResourceToStockpile(stockpileID,
                        DAT_BuildingsState.buildings[stockpileID].uid, OpenSHC::Game::Resources::RT_STONE,
                        Buildings::WPO_QUARRY_STONE, Buildings::WPS_QUARRY_STONE, 1);
                }
            }
        }

        // displayOwnerFlag was already set above, so the flag block does not set it again
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID
                = DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        }
    }

}
}
