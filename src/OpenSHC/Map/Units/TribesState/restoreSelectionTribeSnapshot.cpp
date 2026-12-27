#include "../TribesState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523150
        // FUNCTION: STRONGHOLDCRUSADER 0x00522DD0
        void TribesState::restoreSelectionTribeSnapshot(undefined4 param_1, int tribeID)
        {
            if (this->tribeCopiedToSlot0) {
                this->tribes[tribeID].attackRepathCountdown = this->tribes[0].attackRepathCountdown;
                this->tribes[tribeID].attackTargetUnitID = this->tribes[0].attackTargetUnitID;
                this->tribes[tribeID].attackTargetUID = this->tribes[0].attackTargetUID;
                this->tribes[tribeID].attackTargetTile = this->tribes[0].attackTargetTile;
                this->tribes[tribeID].attackTargetDestinationTile = this->tribes[0].attackTargetDestinationTile;
                this->tribes[tribeID].currentRallyPointIndex = this->tribes[0].currentRallyPointIndex;
                this->tribes[tribeID].rallyPointCount = this->tribes[0].rallyPointCount;
                this->tribes[tribeID].rallyMode = this->tribes[0].rallyMode;
                this->tribes[tribeID].unitStance = this->tribes[0].unitStance;
                for (int _coordinate = 0; _coordinate < 2; ++_coordinate) {
                    for (int _point = 0; _point < 10; ++_point) {
                        this->tribes[tribeID].rallyPointArray[_point][_coordinate]
                            = this->tribes[0].rallyPointArray[_point][_coordinate];
                    }
                }
                return;
            }
            this->tribes[tribeID].unitStance = this->tribes[0].unitStance;
        }

    }
}
}
