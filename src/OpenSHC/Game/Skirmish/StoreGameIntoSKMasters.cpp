#include "../Skirmish.func.hpp"

#include "OpenSHC/IO.func.hpp"

#include "OpenSHC/Globals/DAT_SkMasterDataEntry.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADER 0x004D52A0
    void Skirmish::StoreGameIntoSKMasters(int score)
    {
        if (!MACRO_CALL(Game::Skirmish_Func::StoreCurrentGameIntoTemporarySKMasterEntry)(score)) {
            return;
        }
        int count = DAT_SkMasters2Data::instance.count;
        int insertIndex = -1;
        if (count <= 0) {
            insertIndex = 0;
        }
        if (count < countof(DAT_SkMasters2Data::instance.entries)) {
            insertIndex = count;
        }
        if (insertIndex != 0) {
            // the table is sorted by score, best first
            for (int i = 0; i < count; i++) {
                if (DAT_SkMasterDataEntry::instance.skMasterScore
                    > DAT_SkMasters2Data::instance.entries[i].skMasterScore) {
                    insertIndex = i;
                    break;
                }
            }
            if (insertIndex == -1) {
                return;
            }
        }
        // shift the later entries down one; the last one falls off a full table
        for (; count > insertIndex; count--) {
            // `<= countof - 1`, not `< countof`: the original compares against 249
            if (count <= countof(DAT_SkMasters2Data::instance.entries) - 1) {
                DAT_SkMasters2Data::instance.entries[count] = DAT_SkMasters2Data::instance.entries[count - 1];
            }
        }
        DAT_SkMasters2Data::instance.entries[insertIndex] = DAT_SkMasterDataEntry::instance;
        if (DAT_SkMasters2Data::instance.count < countof(DAT_SkMasters2Data::instance.entries)) {
            DAT_SkMasters2Data::instance.count++;
        }
        MACRO_CALL(IO_Func::WriteSkMasters2)();
    }

} // namespace Game
} // namespace OpenSHC
