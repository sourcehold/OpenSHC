#include "../Bink.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"

#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Rendering {

    /*
      Plays a WAV sound effect from the mission aesthetics data table. messageIndex is the column index
       (0-16) and speakerIndex is the row index (1-33). Bounds-checks both params and calls
       SFXState::playWAVSFX with the resolved filename pointer.

       renamed by: Claude Sonnet 4.6
     */

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B80D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004B7F60
    void Bink::PlayAMessageFromAI(uint messageIndex, int speakerIndex)
    {
        if (messageIndex <= 16 && speakerIndex - 1U <= 32) {
            DAT_SFXState.playWAVSFX(
                (char const*)DAT_MissionAestheticsDefinedData.field_0x170[speakerIndex * 17 + messageIndex - 12]);
        }
    }

}
}
