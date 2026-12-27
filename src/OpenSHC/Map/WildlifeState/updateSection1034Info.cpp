#include "../WildlifeState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/WildlifeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052E440
    // FUNCTION: STRONGHOLDCRUSADER 0x0052E020
    void WildlifeState::updateSection1034Info()
    {
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        // the volatile read keeps the pass counter counting up in its stack slot; a plain `pass++` lets MSVC
        // reverse the unused counter into a count-down loop, which the original does not do
        // (splitting the castlebuildings test or naming the grid cell as a local does not change that)
        for (int pass = 0; pass < CPRX_EXTENT_PASSES; pass = *(int volatile*)&pass + 1) {
            for (int y = 0; y < countof(this->grid[0]); y++) {
                for (int x = 0; x < countof(this->grid); x++) {
                    this->grid[x][y].castleProximity = 0;
                    this->grid[x][y].isAttackStagingCandidate = 0;
                    if (this->grid[x][y].castlebuildings != 0 && this->hasCardinalNeighbourInCastleArea(x, y) != 0) {
                        this->grid[x][y].castleExtent++;
                    }
                }
            }
        }
        for (int y = 0; y < countof(this->grid[0]); y++) {
            for (int x = 0; x < countof(this->grid); x++) {
                if (this->grid[x][y].castleCoreLevel != 0 || this->grid[x][y].castleExtent != 0) {
                    this->floodFillZoneProximityFromCell(x, y, CPRX_SPREAD_STRENGTH);
                }
            }
        }
        for (int y = 0; y < countof(this->grid[0]); y++) {
            for (int x = 0; x < countof(this->grid); x++) {
                if (this->grid[x][y].castleProximity == 0 && this->isAttackStagingCandidateCell(x, y) != 0) {
                    this->grid[x][y].isAttackStagingCandidate++;
                }
            }
        }
    }

}
}
