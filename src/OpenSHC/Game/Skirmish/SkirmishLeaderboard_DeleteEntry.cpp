#include "../Skirmish.func.hpp"

#include "OpenSHC/IO.func.hpp"

#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"

namespace OpenSHC {
namespace Game {

    /*
      Removes the skirmish leaderboard entry at the given index by shifting all later entries down by one, decrementing
      the count and saving to disk. Likely called when the player deletes a skirmish result from the UI.
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x004D5370
    void Skirmish::SkirmishLeaderboard_DeleteEntry(int index)
    {
        if (index >= 0 && index < DAT_SkMasters2Data::instance.count) {
            // close the gap by moving every later entry up one
            for (int i = index; i < DAT_SkMasters2Data::instance.count - 1; i++) {
                DAT_SkMasters2Data::instance.entries[i] = DAT_SkMasters2Data::instance.entries[i + 1];
            }
            DAT_SkMasters2Data::instance.count--;
            MACRO_CALL(IO_Func::WriteSkMasters2)();
        }
    }

}
}
