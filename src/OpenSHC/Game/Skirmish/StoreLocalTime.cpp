#include "../Skirmish.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_SkMasterDataEntry.hpp"

namespace OpenSHC {
namespace Game {
    namespace Skirmish {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C6E40
        // FUNCTION: STRONGHOLDCRUSADER 0x004C6CD0
        void StoreLocalTime()
        {
            SYSTEMTIME localTime;
            GetLocalTime(&localTime);
            DAT_SkMasterDataEntry.localTimeDay = localTime.wDay;
            DAT_SkMasterDataEntry.localTimeMonth = localTime.wMonth;
            DAT_SkMasterDataEntry.localTimeYear = localTime.wYear;
            DAT_SkMasterDataEntry.gameDurationInMinutes = (int)DAT_GameCore.gameDuration / 60000;
            DAT_SkMasterDataEntry.mapTimeInTicks = DAT_GameCore.mapTimeInTicks;
        }

    }
}
}
