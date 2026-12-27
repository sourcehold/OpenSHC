#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A98D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A9760
        PathFindingState::PathFindingState()
        {
            this->field_0x70 = 0;
            this->field_0x74 = 0;
            this->DAT_lWys = 0;
            this->forceLinkagePathfinding = 0;
            this->DAT_Easy = 0;
            this->DAT_Hard = 0;
            this->DAT_Test_likely = 0;
            this->DAT_Test_gatehouse = 0;
            this->searchNonmatchCount = 0;
            this->searchMatchCounter = 0;
            this->DAT_Ass = 0;
            this->calculations = 0;
            this->DAT_Mini_spreads = 0;
            this->clearPathFindingTileMaps();
            this->clearAllClimbData();
            this->searchGeneration = 1;
        }

    }

}
}
