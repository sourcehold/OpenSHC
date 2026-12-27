#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00412740
    // FUNCTION: STRONGHOLDCRUSADER 0x00412730
    void Buildings::UpdateArmory()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        BOOLEnum resourceGiven = FALSE;
        // the original sets the first sprite at entry and keeps it in its own stack slot until the pile loop
        int initialSprite = 1;
        if (false) {
            void keepInMemory(int*);
            keepInMemory(&initialSprite);
        }
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        if (DAT_TileMapState.currentMapperCommand == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].previewResourceLoss = 0;
        }

        // Hand out one unit of each starting weapon while the armory has room
        if ((DAT_GameCore.mapTimeInTicks & 3) == 0 && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_EDITOR
            && DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SIEGE_THAT
            && DAT_GameState.playerDataArray[owner].goodsDeliveryDelay == 0) {
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_BOW] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_BOW, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_BOW] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_BOW] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_BOW] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_CROSSBOW] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_CROSSBOW, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_CROSSBOW] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_CROSSBOW] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_CROSSBOW]
                    += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
                if (owner > 12345678) {
                    resourceGiven = TRUE;
                } else if (owner > 87654321) {
                    resourceGiven = TRUE;
                } else {
                    resourceGiven = TRUE;
                }
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_SPEAR] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_SPEAR, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_SPEAR] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_SPEAR] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_SPEAR] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_PIKE] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_PIKE, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_PIKE] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_PIKE] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PIKE] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_MACE] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_MACE, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_MACE] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_MACE] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MACE] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_SWORD] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_SWORD, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_SWORD] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_SWORD] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_SWORD] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_LEATHERARMOR] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_LEATHERARMOR, owner, 1)) {
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_LEATHERARMOR] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_LEATHERARMOR] += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_LEATHERARMOR]
                    += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_IRONARMOR] > 0
                && DAT_BuildingsState.getArmoryIDIfSpaceLeft(
                    DAT_CurrentBuildingID, OpenSHC::Game::Resources::RT_IRONARMOR, owner, 1)) {
                // The original sets the iron armour count to 1 instead of adding 1
                DAT_GameState.playerDataArray[owner].startResources[OpenSHC::Game::Resources::RT_IRONARMOR] -= 1;
                DAT_GameState.playerDataArray[owner].currentResources[OpenSHC::Game::Resources::RT_IRONARMOR] = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_IRONARMOR]
                    += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown = 100;
                resourceGiven = TRUE;
            }
            if (resourceGiven) {
                DAT_BuildingsState.countPlayerResources(owner);
            }
        }
        if ((int)DAT_BuildingsState.computeResourceSumForBuilding(DAT_CurrentBuildingID)
            < Buildings::SAF_ARMORY_BELOW) {
            DAT_GameState.playerDataArray[owner].isArmouryAlmostFilledUp = 0;
        }
        // read again as an int: three uses of the short field would share owner * 4 in a register
        int const currentOwner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        if (DAT_GameState.mapAndTime.playerTeams[currentOwner]
                == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]
            || (DAT_GameSynchronyState.currentPlayerFullIDArray[currentOwner] == -1
                && DAT_GameSynchronyState.currentAIArray[currentOwner] != 0)) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resourceRelatedCountDown -= 1;
            } else if (DAT_BuildingsState.isFirstTickInLoop != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
            }
            DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        int bows = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_BOW];
        int crossbows
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_CROSSBOW];
        int spears = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_SPEAR];
        int pikes = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PIKE];
        int maces = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MACE];
        int swords = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_SWORD];
        int leatherArmour
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_LEATHERARMOR];
        int ironArmour
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_IRONARMOR];

        // The armory animates its flag in extraOverlayImage8, since overlayImageID holds a weapon pile
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8
                = DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive == 0) {
            return;
        }

        // Each of the 4 pile slots shows the most plentiful weapon left, up to 16 of it
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        int sprite = initialSprite;
        for (int slot = 0; slot < 4; ++slot) {
            int weaponType = 0;
            int amount = 0;
            if (bows > 0) {
                weaponType = 1;
                amount = bows;
            }
            if (crossbows > amount) {
                weaponType = 2;
                amount = crossbows;
            }
            if (spears > amount) {
                weaponType = 3;
                amount = spears;
            }
            if (pikes > amount) {
                weaponType = 4;
                amount = pikes;
            }
            if (maces > amount) {
                weaponType = 5;
                amount = maces;
            }
            if (swords > amount) {
                weaponType = 6;
                amount = swords;
            }
            if (ironArmour > amount) {
                weaponType = 7;
                amount = ironArmour;
            }
            if (leatherArmour > amount) {
                weaponType = 8;
                amount = leatherArmour;
            }
            if (weaponType <= 0) {
                return;
            }
            if (amount > 16) {
                amount = 16;
            }
            if (weaponType == 1) {
                bows -= amount;
                sprite = amount + 32;
            } else if (weaponType == 2) {
                sprite = amount + 48;
                crossbows -= amount;
            } else if (weaponType == 3) {
                sprite = amount + 64;
                spears -= amount;
            } else if (weaponType == 4) {
                sprite = amount + 80;
                pikes -= amount;
            } else if (weaponType == 5) {
                sprite = amount + 96;
                maces -= amount;
            } else if (weaponType == 6) {
                sprite = amount + 112;
                swords -= amount;
            } else if (weaponType == 7) {
                sprite = amount;
                ironArmour -= amount;
            } else if (weaponType == 8) {
                leatherArmour -= amount;
                sprite = amount + 128;
            }
            if (slot == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = sprite;
            } else if (slot == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage3 = sprite;
            } else if (slot == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = sprite;
            } else if (slot == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = sprite;
            }
        }
    }

}
}
