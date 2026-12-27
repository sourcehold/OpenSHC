#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/LandscapeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_00ed31a0.hpp"
#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F40F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3D60
    void LandscapeState::updateTrees()
    {
        BOOLEnum updateStages = FALSE;
        uint stageRng = 0;
        DAT_GameState.mapAndTime.burningTreeCount = 0;
        DAT_00ed31a0 = timeGetTime();
        if (DAT_GameState.gameTicksLoadBalancer % 10 == 8) {
            this->maxTreeCount = 0;
            for (DAT_CurrentTreeID = 1; (int)DAT_CurrentTreeID < 2000; DAT_CurrentTreeID += 1) {
                if (this->trees[DAT_CurrentTreeID].state != 0) {
                    this->maxTreeCount = DAT_CurrentTreeID + 1;
                }
            }
        }
        if (DAT_GameState.gameTicksLoadBalancer % TSTU_TICKS_BETWEEN_UPDATES == TSTU_TICK_OFFSET) {
            updateStages = TRUE;
            stageRng = (byte)SEC_RNG.currentNumber2 & 0x3f;
        }
        if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR) {
            updateStages = FALSE;
        }
        this->hideTrees = 0;
        if (DAT_TileMapState.isViewFullyRaised == 0 || DAT_TileMapState.flatViewToggleValue1 != 0) {
            this->hideTrees = 1;
        }
        DAT_GameState.mapAndTime.newOrganisms = 0;
        this->DAT_TotalOrganisms = 0;
        for (DAT_CurrentTreeID = 1; (int)DAT_CurrentTreeID < this->maxTreeCount; DAT_CurrentTreeID += 1) {
            switch (this->trees[DAT_CurrentTreeID].state) {
            case 0:
                break;
            case 1:
                this->trees[DAT_CurrentTreeID].state = 2;
                break;
            case 4:
                if (this->hideTrees != 0) {
                    this->trees[DAT_CurrentTreeID].spriteFrame = 0;
                } else {
                    this->trees[DAT_CurrentTreeID].spriteFrame = this->trees[DAT_CurrentTreeID].animationFrame2Unk;
                }
                break;
            case 3:
                this->removeTree(DAT_CurrentTreeID);
                break;
            case 2:
            default: {
                this->DAT_TotalOrganisms += 1;
                if ((this->trees[DAT_CurrentTreeID].yPosition & 0x1f) >= this->wind.countdown) {
                    this->trees[DAT_CurrentTreeID].windLevel = this->wind.value;
                }
                if (this->trees[DAT_CurrentTreeID].windLevel == 3 && this->trees[DAT_CurrentTreeID].fellState == 0) {
                    this->trees[DAT_CurrentTreeID].fellState = 1;
                    this->trees[DAT_CurrentTreeID].animationFrameIndex = 1;
                    this->trees[DAT_CurrentTreeID].lastAnimationAdvanceTime = DAT_00ed31a0;
                }
                if ((int)(DAT_00ed31a0 - this->trees[DAT_CurrentTreeID].lastAnimationAdvanceTime)
                    >= this->trees[DAT_CurrentTreeID].animationFrameInterval) {
                    this->trees[DAT_CurrentTreeID].lastAnimationAdvanceTime = DAT_00ed31a0;
                    if (this->trees[DAT_CurrentTreeID].windLevel != 0) {
                        this->trees[DAT_CurrentTreeID].animationFrameIndex += 1;
                    }
                }
                if (this->trees[DAT_CurrentTreeID].crowCooldown != 0) {
                    this->trees[DAT_CurrentTreeID].crowCooldown -= 1;
                }
                if (updateStages) {
                    // createTree inside updateTreeStage overwrites the current tree ID
                    int const savedTreeID = DAT_CurrentTreeID;
                    this->updateTreeStage(DAT_CurrentTreeID, stageRng);
                    DAT_CurrentTreeID = savedTreeID;
                }
                DAT_OrganismDefinedData.UpdateTree[this->trees[DAT_CurrentTreeID].treeType]();
                if (this->trees[DAT_CurrentTreeID].burningCountdown != 0) {
                    if (this->trees[DAT_CurrentTreeID].treeType != Trees::TT_TREE_APPLE) {
                        DAT_GameState.mapAndTime.burningTreeCount += 1;
                    }
                    if (this->trees[DAT_CurrentTreeID].burningCountdown > 1) {
                        this->trees[DAT_CurrentTreeID].burningCountdown -= 1;
                    }
                }
                break;
            }
            }
        }
    }

}
}
