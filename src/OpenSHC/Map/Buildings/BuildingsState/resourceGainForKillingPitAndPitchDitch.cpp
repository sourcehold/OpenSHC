#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040C9C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040C9B0
        void BuildingsState::resourceGainForKillingPitAndPitchDitch(
            BuildingType buildingType, int* ptrRequiredStone, int* ptrRequiredGold)
        {
            *ptrRequiredStone = this->buildingCosts[buildingType].requiredStone_0x4;
            *ptrRequiredGold = this->buildingCosts[buildingType].requiredGold;
            switch (buildingType) {
            case BT_KILLINGPIT:
                *ptrRequiredGold = PGC_KILLING_PIT;
                break;
            case BT_PITCHDITCH:
                *ptrRequiredGold = PGC_PITCH_DITCH;
                break;
            }
        }

    }
}
}
