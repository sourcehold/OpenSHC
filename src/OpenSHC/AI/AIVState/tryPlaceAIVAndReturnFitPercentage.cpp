#include "../AIVState.func.hpp"

#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_AIVDefinedData.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F1880
    // FUNCTION: STRONGHOLDCRUSADER 0x004F14F0
    int AIVState::tryPlaceAIVAndReturnFitPercentage(int aivID, int castleID)
    {
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->isHandled), 0, this->isHandled);
        if (!FilePackagerObj.unpackAIVFile(DAT_AIVDefinedData.AIVSectionAddressArray,
                DAT_AIVDefinedData.AIVFileNames[this->aivs[aivID].aiType - 2][castleID])) {
            return -3;
        }
        this->rotateAIV(this->aivs[aivID].keepOrientation);
        int const fit = this->computeAIVPlacementFit(aivID);
        if (fit <= 0) {
            return -2;
        }
        this->aivs[aivID].castleID = castleID;
        if (fit == 999999) {
            // perfect fit
            this->aivs[aivID].aivSubType = 2;
            return 100;
        }
        this->aivs[aivID].aivSubType = 1;
        // the counters are declared unsigned but used as signed values
        int const buildingCounter = this->buildingCounter;
        if (buildingCounter == 0) {
            return 100;
        }
        return (buildingCounter - (int)this->invalidTileCounter) * 100 / buildingCounter;
    }

}
}
