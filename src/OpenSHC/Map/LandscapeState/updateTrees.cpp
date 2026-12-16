#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_00ed31a0.hpp"
#include "OpenSHC/Globals/DAT_CurrentTreeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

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
        if (DAT_GameState.gameTicksLoadBalancer % 8 == 4) {
            updateStages = TRUE;
            stageRng = (byte)SEC_RNG.currentNumber2 & 0x3f;
        }
        if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR) {
            updateStages = FALSE;
        }
        this->field_0x0 = 0;
        if (DAT_TileMapState.refreshRelatedOne == 0 || DAT_TileMapState.flatViewToggleValue1 != 0) {
            this->field_0x0 = 1;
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
                if (this->field_0x0 != 0) {
                    this->trees[DAT_CurrentTreeID].animationFrameUnk = 0;
                } else {
                    this->trees[DAT_CurrentTreeID].animationFrameUnk
                        = this->trees[DAT_CurrentTreeID].animationFrame2Unk;
                }
                break;
            case 3:
                this->removeTree(DAT_CurrentTreeID);
                break;
            case 2:
            default: {
                this->DAT_TotalOrganisms += 1;
                if ((this->trees[DAT_CurrentTreeID].yPosition & 0x1f) >= this->wind.countdown) {
                    this->trees[DAT_CurrentTreeID].one = this->wind.value;
                }
                if (this->trees[DAT_CurrentTreeID].one == 3 && this->trees[DAT_CurrentTreeID].zeroUpTo2 == 0) {
                    this->trees[DAT_CurrentTreeID].zeroUpTo2 = 1;
                    this->trees[DAT_CurrentTreeID].animationFrameIndex = 1;
                    this->trees[DAT_CurrentTreeID].field_0x14 = DAT_00ed31a0;
                }
                if ((int)(DAT_00ed31a0 - this->trees[DAT_CurrentTreeID].field_0x14)
                    >= this->trees[DAT_CurrentTreeID].treeTypeRelated2) {
                    this->trees[DAT_CurrentTreeID].field_0x14 = DAT_00ed31a0;
                    if (this->trees[DAT_CurrentTreeID].one != 0) {
                        this->trees[DAT_CurrentTreeID].animationFrameIndex += 1;
                    }
                }
                if (this->trees[DAT_CurrentTreeID].rng200till300 != 0) {
                    this->trees[DAT_CurrentTreeID].rng200till300 -= 1;
                }
                if (updateStages) {
                    // createTree inside updateTreeStage overwrites the current tree ID
                    int const savedTreeID = DAT_CurrentTreeID;
                    this->updateTreeStage(DAT_CurrentTreeID, stageRng);
                    DAT_CurrentTreeID = savedTreeID;
                }
                DAT_OrganismDefinedData.UpdateTree[this->trees[DAT_CurrentTreeID].treeType]();
                if (this->trees[DAT_CurrentTreeID].field_0x98 != 0) {
                    if (this->trees[DAT_CurrentTreeID].treeType != Trees::TT_TREE_APPLE) {
                        DAT_GameState.mapAndTime.burningTreeCount += 1;
                    }
                    if (this->trees[DAT_CurrentTreeID].field_0x98 > 1) {
                        this->trees[DAT_CurrentTreeID].field_0x98 -= 1;
                    }
                }
                break;
            }
            }
        }
    }

}
}
