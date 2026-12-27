#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // The player index as an int parameter: both array reads then scale the index in the address
    // (`[eax*4 + array]`). With the short owner field written twice in the condition, the compiler shares the
    // multiplied index instead (`add eax, eax` twice).
    // Same test as GameSynchronyState::isAIPlayer; calling that one here gives 380 instructions and other registers.
    inline static bool isComputerPlayer(int playerID)
    {
        return DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
            && DAT_GameSynchronyState.currentAIArray[playerID] != 0;
    }

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00415120
    // FUNCTION: STRONGHOLDCRUSADER 0x00415110
    void Buildings::UpdateGranary()
    {
        int totalFood = 0;
        int bread = 0;
        int cheese = 0;
        int meat = 0;
        int apples = 0;
        // declared after the food counts: its store to the stack then follows theirs
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        int sprite = 1;
        BOOLEnum resourceGiven = FALSE;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);

        // Hand out one unit of each starting food while the granary has room
        // The bread block and the end of the cheese block are written in two identical arms. The compiler merges
        // the arms again and drops the test, but only after register allocation, which therefore counts the
        // constant 1 twice there: enough for the 1 to get ebx from the cheese block on, as in the original. That
        // leaves no register for the meat and apple amounts (read again after the call) or for owner (stack).
        // The test is arbitrary, nothing of it is left in the code; it has to be a range test, and not on a local
        // that lives on the stack: the two references would move that local's stack slot (owner was tried).
        if ((DAT_GameCore.mapTimeInTicks & 3) == 0 && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
            && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
            && DAT_GameState.playerDataArray[owner].goodsDeliveryDelay == 0) {
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_BREAD] > 0
                && (int)DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID)
                    < Units::STRC_GRANARY_FOOD) {
                if (DAT_GameSynchronyState.currentPlayerSlotID > 4) {
                    DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_BREAD] += 1;
                    DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_BREAD] -= 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_BREAD]
                        += 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                    resourceGiven = TRUE;
                } else {
                    DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_BREAD] += 1;
                    DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_BREAD] -= 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_BREAD]
                        += 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                    resourceGiven = TRUE;
                }
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_CHEESE] > 0
                && (int)DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID)
                    < Units::STRC_GRANARY_FOOD) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_CHEESE] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_CHEESE] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_CHEESE] += 1;
                if (DAT_GameSynchronyState.currentPlayerSlotID > 4) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                    resourceGiven = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                    resourceGiven = TRUE;
                }
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_MEAT] > 0
                && (int)DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID)
                    < Units::STRC_GRANARY_FOOD) {
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_MEAT] += 1;
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_MEAT] -= 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_APPLE] > 0
                && (int)DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID)
                    < Units::STRC_GRANARY_FOOD) {
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_APPLE] += 1;
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_APPLE] -= 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_APPLE] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (resourceGiven) {
                DAT_BuildingsState.countPlayerResources(owner);
            }
        }
        if ((int)DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID)
            < Buildings::SAF_GRANARY_BELOW) {
            DAT_GameState.playerDataArray[owner].granaryIsAlmostFilledUp = 0;
        }
        if (DAT_GameState.mapAndTime.playerTeams[owner]
                == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
            || isComputerPlayer(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner)) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown != 0) {
                // the flag before the countdown: the -1 then stays in ecx for both of its uses
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown -= 1;
            } else if (DAT_BuildingsState.isFirstTickInLoop != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
            }
            DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage4 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage5 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage6 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage7 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = 0;
        if (DAT_GameState.playerDataArray[owner].isFoodTypeBanned[0] == 0) {
            bread = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_BREAD];
            if (bread != 0) {
                totalFood += bread;
            }
        }
        if (DAT_GameState.playerDataArray[owner].isFoodTypeBanned[1] == 0) {
            cheese = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_CHEESE];
            if (cheese != 0) {
                totalFood += cheese;
            }
        }
        if (DAT_GameState.playerDataArray[owner].isFoodTypeBanned[2] == 0) {
            meat = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT];
            if (meat != 0) {
                totalFood += meat;
            }
        }
        if (DAT_GameState.playerDataArray[owner].isFoodTypeBanned[3] == 0) {
            apples = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_APPLE];
            if (apples != 0) {
                totalFood += apples;
            }
        }
        DAT_GameState.playerDataArray[owner].breadCount += bread;
        DAT_GameState.playerDataArray[owner].cheeseCount += cheese;
        DAT_GameState.playerDataArray[owner].meatCount += meat;
        DAT_GameState.playerDataArray[owner].appleCount += apples;
        DAT_GameState.playerDataArray[owner].totalFood += totalFood;

        bread = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_BREAD];
        cheese = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_CHEESE];
        meat = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT];
        apples = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_APPLE];
        int const storedFood = apples + meat + cheese + bread;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }
        if (storedFood <= 0 || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive == 0) {
            return;
        }

        // Each of the 16 pile slots shows the most plentiful food left, up to a per-type pile size
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        for (int slot = 0; slot < 16; ++slot) {
            int foodType = 0;
            int amount = 0;
            if (bread > 0) {
                foodType = 1;
                amount = bread;
            }
            if (cheese > amount) {
                foodType = 2;
                amount = cheese;
            }
            if (meat > amount) {
                foodType = 3;
                amount = meat;
            }
            if (apples > amount) {
                foodType = 4;
                amount = apples;
            }
            if (foodType <= 0) {
                return;
            }
            // The clamped size is a second variable with its own `else`. That assignment costs nothing (pile and
            // amount share a register), but it stands between the tests of this chain and the chain below, so the
            // compiler does not jump from an unclamped amount straight to its food type's arm. Only the clamped
            // paths get their own copy of the arm, as in the original.
            int pile;
            if (foodType == 1 && amount > 32) {
                pile = 32;
            } else if (foodType == 2 && amount > 16) {
                pile = 16;
            } else if (foodType == 3 && amount > 16) {
                pile = 16;
            } else if (foodType == 4 && amount > 8) {
                pile = 8;
            } else {
                pile = amount;
            }
            if (foodType == 1) {
                bread -= pile;
                sprite = pile;
            } else if (foodType == 2) {
                cheese -= pile;
                sprite = pile + 160;
            } else if (foodType == 3) {
                meat -= pile;
                sprite = pile + 176;
            } else if (foodType == 4) {
                apples -= pile;
                sprite = pile + 152;
            }
            if (slot == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = sprite;
            } else if (slot == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = sprite;
            } else if (slot == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = sprite;
            } else if (slot == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = sprite;
            } else if (slot == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = sprite;
            } else if (slot == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = sprite;
            } else if (slot == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage3 = sprite;
            } else if (slot == 7) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage4 = sprite;
            } else if (slot == 8) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage5 = sprite;
            } else if (slot == 9) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage6 = sprite;
            } else if (slot == 10) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage7 = sprite;
            } else if (slot == 11) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = sprite;
            } else if (slot == 12) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = sprite;
            } else if (slot == 13) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = sprite;
            } else if (slot == 14) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = sprite;
            } else if (slot == 15) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = sprite;
            }
        }
    }

}
}
