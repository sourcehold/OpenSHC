#include "../../Game.func.hpp"
#include "../Skirmish.func.hpp"

#include "OpenSHC/IO.func.hpp"

#include "OpenSHC/Globals/DAT_SkMasters2DataArray.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data_Count.hpp"

namespace OpenSHC {
namespace Game {

    /*
      This removes the skirmish leaderboard entry at a given index by shifting all subsequent entries   down by one,
      decrementing the count, and saving to disk. It's the delete operation for the   SkMasters2 high score / results
      table — likely called when the player deletes a saved skirmish   result from the UI.      decompilerscript:
      committed: 2025-01-30 21:57:43.216000
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004D5370
    void Skirmish::SkirmishLeaderboard_DeleteEntry(int index)
    {
        if (index >= 0 && index < DAT_SkMasters2Data_Count::instance) {
            // close the gap by moving every later entry up one
            for (int i = index; i < DAT_SkMasters2Data_Count::instance - 1; i++) {
                SkMasterDataEntry& entry = DAT_SkMasters2DataArray::instance[i];
                entry = DAT_SkMasters2DataArray::instance[i + 1];
            }
            DAT_SkMasters2Data_Count::instance = DAT_SkMasters2Data_Count::instance - 1;
            MACRO_CALL(IO_Func::WriteSkMasters2)();
        }
    }

}
}
