#include "../AIVState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace AI {

    // rotates the loaded AIV grid to the keep orientation
    // FUNCTION: STRONGHOLDCRUSADER 0x004ED0B0
    void AIVState::rotateAIV(int orientation)
    {
        if (orientation == Map::Enums::MO_NORTH) {
            return;
        }
        if (orientation == Map::Enums::MO_WEST) {
            for (int y = 0; y < countof(this->steps); ++y) {
                for (int x = 0; x < countof(this->steps[0]); ++x) {
                    this->rotatedConstructions[x][countof(this->steps) - 1 - y]
                        = this->constructions[y * countof(this->steps[0]) + x];
                    this->rotatedSteps[x][countof(this->steps) - 1 - y] = this->steps[y][x];
                }
            }
        } else if (orientation == Map::Enums::MO_SOUTH) {
            for (int y = 0; y < countof(this->steps); ++y) {
                for (int x = 0; x < countof(this->steps[0]); ++x) {
                    this->rotatedConstructions[countof(this->steps) - 1 - y][countof(this->steps[0]) - 1 - x]
                        = this->constructions[y * countof(this->steps[0]) + x];
                    this->rotatedSteps[countof(this->steps) - 1 - y][countof(this->steps[0]) - 1 - x]
                        = this->steps[y][x];
                }
            }
        } else if (orientation == Map::Enums::MO_EAST) {
            for (int y = 0; y < countof(this->steps); ++y) {
                for (int x = 0; x < countof(this->steps[0]); ++x) {
                    this->rotatedConstructions[countof(this->steps[0]) - 1 - x][y]
                        = this->constructions[y * countof(this->steps[0]) + x];
                    this->rotatedSteps[countof(this->steps[0]) - 1 - x][y] = this->steps[y][x];
                }
            }
        }
        MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::copyData, DAT_LowLevelMemory::ptr)(
            sizeof(this->rotatedConstructions), this->rotatedConstructions, this->constructions);
        MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::copyData, DAT_LowLevelMemory::ptr)(
            sizeof(this->rotatedSteps), this->rotatedSteps, this->steps);
    }

} // namespace AI
} // namespace OpenSHC
