#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_CurrentClimbDataID.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A97F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A9680
        void PathFindingState::updateClimbData()
        {
            this->numberOfClimbTeleports = 0;
            this->debugGreatestClimbLoading = 0;
            this->maxClimbDataCount = 0;
            for (DAT_CurrentClimbDataID = 1; DAT_CurrentClimbDataID < countof(this->climbData);
                DAT_CurrentClimbDataID += 1) {
                if (this->climbData[DAT_CurrentClimbDataID].canBeUsed) {
                    this->maxClimbDataCount = DAT_CurrentClimbDataID + 1;
                    (*DAT_ClimbLogicDefinedData.updateFunctions[this->climbData[DAT_CurrentClimbDataID].type])();
                    this->recountUnitsUsingClimbData(DAT_CurrentClimbDataID);
                    if (!this->climbData[DAT_CurrentClimbDataID].canBeUsed) {
                        this->clearClimbData(DAT_CurrentClimbDataID);
                    } else {
                        this->numberOfClimbTeleports += 1;
                        int numberOfUnitsUsing = this->climbData[DAT_CurrentClimbDataID].numberOfUnitsUsing;
                        if (numberOfUnitsUsing > this->debugGreatestClimbLoading) {
                            this->debugGreatestClimbLoading = numberOfUnitsUsing;
                        }
                    }
                }
            }
        }

    }
}
}
