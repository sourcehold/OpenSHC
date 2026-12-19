#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0041CC70
    void Buildings::UpdateIronMine()
    {
        DAT_GameState.playerDataArray[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner].countIronMines += 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter <= 1) {
            return;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;

        // The miners: state cycles 0-6 over campgroundVclock. The IronMineAnimationFrames* tables are declared byte,
        // but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        } else {
            BOOLEnum wrapped = FALSE;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock += 1;
                if ((char)DAT_BuildingDefinedData
                        .IronMineAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock += 1;
                if ((char)DAT_BuildingDefinedData
                        .IronMineAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock += 1;
                if ((char)DAT_BuildingDefinedData
                        .IronMineAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock == 0
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock == 24
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock == 48
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock == 72) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_IRON_PULL);
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock += 1;
                if ((char)DAT_BuildingDefinedData
                        .IronMineAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                wrapped = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock += 1;
                if ((char)DAT_BuildingDefinedData
                        .IronMineAnimationFrames5[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock += 1;
                if ((char)DAT_BuildingDefinedData
                        .IronMineAnimationFrames6[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    <= 0) {
                    wrapped = TRUE;
                }
            }
            if (wrapped) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 3;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 1) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 5;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state
                        = DAT_BuildingsState.getBuildingResourceAmountByUid(DAT_CurrentBuildingID,
                              DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid,
                              OpenSHC::Game::Resources::RT_IRON)
                            < 7
                        ? 0
                        : 6;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state
                        = DAT_BuildingsState.getBuildingResourceAmountByUid(DAT_CurrentBuildingID,
                              DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid,
                              OpenSHC::Game::Resources::RT_IRON)
                            < 7
                        ? 0
                        : 6;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames1
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock];
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames3
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    + 118;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames2
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock];
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames4
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    + 38;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 59;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames5
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    + 58;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames6
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock]
                    + 78;
            }
        }

        // The ore cart, in killingPitField and extraAnimationFrame2
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        } else {
            BOOLEnum wrapped = FALSE;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 0) {
                wrapped = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                if ((char)DAT_BuildingDefinedData.IronMineAnimationFrames7
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 2) {
                wrapped = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                if ((char)DAT_BuildingDefinedData.IronMineAnimationFrames8
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    <= 0) {
                    wrapped = TRUE;
                }
            }
            if (wrapped) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3
                        && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campgroundVclock == 80) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField = 1;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 2) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField = 3;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 3) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField = 0;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames7
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    + 50;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].killingPitField == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames8
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    + 50;
            }
        }

        // The smelter, in field119_0x11a and extraAnimationFrame1, with its glow in field172_0x292
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        } else {
            BOOLEnum wrapped = FALSE;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if ((char)DAT_BuildingDefinedData.IronMineAnimationFrames9
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 1) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 20) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_IRON_STRAIN);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 55) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_IRON_DUMP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 65) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_IRON_LDUMP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 100
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 190
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 280
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 370) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_IRON_BOIL);
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if ((char)DAT_BuildingDefinedData.IronMineAnimationFrames10
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    <= 0) {
                    wrapped = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if ((char)DAT_BuildingDefinedData.IronMineAnimationFrames11
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    <= 0) {
                    wrapped = TRUE;
                }
            }
            if (wrapped) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a = 1;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 2) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a = 0;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames9
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    + 126;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames10
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    + 134;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames11
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    + 134;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 1) {
                char const heat = (char)DAT_BuildingDefinedData.IronMineAnimationFrames10
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                if (heat < 4) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 24;
                } else if (heat < 8) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 20;
                } else if (heat < 12) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 16;
                } else if (heat < 16) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 12;
                } else if (heat < 20) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 16;
                } else if (heat < 24) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 20;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 2) {
                char const heat = (char)DAT_BuildingDefinedData.IronMineAnimationFrames11
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                if (heat < 4) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 24;
                } else if (heat < 8) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 20;
                } else if (heat < 12) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 16;
                } else if (heat < 16) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 12;
                } else if (heat < 20) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 16;
                } else if (heat < 24) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 20;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x292 = 24;
                }
            }
        }

        // The pour, in field121_0x11e and extraAnimationFrame3; finishing it deposits the iron
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        } else {
            BOOLEnum wrapped = FALSE;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e == 0) {
                wrapped = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e == 1) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 0) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_IRON_POUR);
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                if ((char)DAT_BuildingDefinedData.IronMineAnimationFrames12
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3]
                    <= 0) {
                    wrapped = TRUE;
                }
            }
            if (wrapped) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e == 0) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11a == 2) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e = 1;
                    }
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e = 0;
                    DAT_BuildingsState.addResourceToStockpile(DAT_CurrentBuildingID,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid, OpenSHC::Game::Resources::RT_IRON, 1,
                        8, 1);
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x11e == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4
                    = (char)DAT_BuildingDefinedData.IronMineAnimationFrames12
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3]
                    + 94;
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_IRON] <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_IRON]
            >= 8) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 170;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_IRON]
                + 162;
        }
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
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
