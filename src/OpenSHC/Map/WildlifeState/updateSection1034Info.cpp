#include "../WildlifeState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052E020
    void WildlifeState::updateSection1034Info()
    {
        if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        // the volatile read keeps the pass counter counting up in its stack slot; a plain `pass++` lets MSVC
        // reverse the unused counter into a count-down loop, which the original does not do
        // (splitting the castlebuildings test or naming the grid cell as a local does not change that)
        for (int pass = 0; pass < 20; pass = *(int volatile*)&pass + 1) {
            for (int y = 0; y < countof(this->grid[0]); y++) {
                for (int x = 0; x < countof(this->grid); x++) {
                    this->grid[x][y].unknownNonZero01 = 0;
                    this->grid[x][y].field_0x6c = 0;
                    if (this->grid[x][y].castlebuildings != 0
                        && MACRO_CALL_MEMBER(Map::WildlifeState_Func::hasAdjacentCellWithField24Or25, this)(x, y)
                            != 0) {
                        this->grid[x][y].field_0x64++;
                    }
                }
            }
        }
        for (int y = 0; y < countof(this->grid[0]); y++) {
            for (int x = 0; x < countof(this->grid); x++) {
                if (this->grid[x][y].field_0x60 != 0 || this->grid[x][y].field_0x64 != 0) {
                    MACRO_CALL_MEMBER(Map::WildlifeState_Func::floodFillZoneProximityFromCell, this)(x, y, 6);
                }
            }
        }
        for (int y = 0; y < countof(this->grid[0]); y++) {
            for (int x = 0; x < countof(this->grid); x++) {
                if (this->grid[x][y].unknownNonZero01 == 0
                    && MACRO_CALL_MEMBER(Map::WildlifeState_Func::isAttackStagingCandidateCell, this)(x, y) != 0) {
                    this->grid[x][y].field_0x6c++;
                }
            }
        }
    }

}
}
