#include "../Skirmish.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/IO.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_SkMasterDataEntry.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"

namespace OpenSHC {
namespace Game {

    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D5630
    // FUNCTION: STRONGHOLDCRUSADER 0x004D52A0
    void Skirmish::StoreGameIntoSKMasters(int score)
    {
        if (!Game::Skirmish::StoreCurrentGameIntoTemporarySKMasterEntry(score)) {
            return;
        }
        int count = DAT_SkMasters2Data.count;
        int insertIndex = -1;
        if (count <= 0) {
            insertIndex = 0;
        }
        if (count < 250) {
            insertIndex = count;
        }
        if (insertIndex != 0) {
            for (int i = 0; i < count; i++) {
                if (DAT_SkMasterDataEntry.skMasterScore > DAT_SkMasters2Data.entries[i].skMasterScore) {
                    insertIndex = i;
                    break;
                }
            }
            if (insertIndex == -1) {
                return;
            }
        }
        for (; count > insertIndex; count--) {
            if (count <= 249) {
                DAT_SkMasters2Data.entries[count] = DAT_SkMasters2Data.entries[count - 1];
            }
        }
        DAT_SkMasters2Data.entries[insertIndex] = DAT_SkMasterDataEntry;
        if (DAT_SkMasters2Data.count < 250) {
            DAT_SkMasters2Data.count++;
        }
        OpenSHC::Game::Skirmish::WriteSkMasters2();
    }

}
}
