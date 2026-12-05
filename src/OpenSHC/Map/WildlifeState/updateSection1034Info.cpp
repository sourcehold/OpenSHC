#include "../../Map.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::GameMode;

    // FUNCTION: STRONGHOLDCRUSADER 0x0052E020
    void WildlifeState::updateSection1034Info()
    {
        if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        // the volatile read keeps the pass counter counting up in its stack slot; a plain `pass++` lets MSVC
        // reverse the unused counter into a count-down loop, which the original does not do
        for (int pass = 0; pass < 20; pass = *(int volatile*)&pass + 1) {
            for (int y = 0; y < 40; y++) {
                for (int x = 0; x < 40; x++) {
                    this->grid[x][y].unknownNonZero01 = 0;
                    this->grid[x][y].field_0x6c = 0;
                    if (this->grid[x][y].castlebuildings != 0
                        && MACRO_CALL_MEMBER(Map::WildlifeState_Func::hasAdjacentCellWithField24Or25, this)(x, y)
                            != 0) {
                        this->grid[x][y].field_0x64 = this->grid[x][y].field_0x64 + 1;
                    }
                }
            }
        }
        for (int y = 0; y < 40; y++) {
            for (int x = 0; x < 40; x++) {
                if (this->grid[x][y].field_0x60 != 0 || this->grid[x][y].field_0x64 != 0) {
                    MACRO_CALL_MEMBER(Map::WildlifeState_Func::floodFillZoneProximityFromCell, this)(x, y, 6);
                }
            }
        }
        for (int y = 0; y < 40; y++) {
            for (int x = 0; x < 40; x++) {
                if (this->grid[x][y].unknownNonZero01 == 0
                    && MACRO_CALL_MEMBER(Map::WildlifeState_Func::isAttackStagingCandidateCell, this)(x, y) != 0) {
                    this->grid[x][y].field_0x6c = this->grid[x][y].field_0x6c + 1;
                }
            }
        }
    }

}
}
