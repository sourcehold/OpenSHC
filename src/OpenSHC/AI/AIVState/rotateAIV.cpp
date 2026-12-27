#include "../AIVState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace AI {

    // rotates the loaded AIV grid to the keep orientation
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ED440
    // FUNCTION: STRONGHOLDCRUSADER 0x004ED0B0
    void AIVState::rotateAIV(int orientation)
    {
        if (orientation == 0) {
            return;
        }
        if (orientation == 6) {
            for (int y = 0, column = 99; y < countof(this->steps); ++y, --column) {
                for (int x = 0; x < countof(this->steps[0]); ++x) {
                    this->rotatedConstructions[x][column] = this->constructions[y * 100 + x];
                    this->rotatedSteps[x][column] = this->steps[y][x];
                }
            }
        } else if (orientation == 4) {
            for (int y = 0, row = 99; y < countof(this->steps); ++y, --row) {
                for (int x = 0, column = 99; x < countof(this->steps[0]); ++x, --column) {
                    this->rotatedConstructions[row][column] = this->constructions[y * 100 + x];
                    this->rotatedSteps[row][column] = this->steps[y][x];
                }
            }
        } else if (orientation == 2) {
            for (int y = 0; y < countof(this->steps); ++y) {
                for (int x = 0; x < countof(this->steps[0]); ++x) {
                    this->rotatedConstructions[99 - x][y] = this->constructions[y * 100 + x];
                    this->rotatedSteps[99 - x][y] = this->steps[y][x];
                }
            }
        }
        DAT_LowLevelMemory.copyData(
            sizeof(this->rotatedConstructions), this->rotatedConstructions, this->constructions);
        DAT_LowLevelMemory.copyData(sizeof(this->rotatedSteps), this->rotatedSteps, this->steps);
    }

}
}
