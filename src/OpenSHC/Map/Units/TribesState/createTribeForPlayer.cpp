#include "../../../Map.func.hpp"
#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;
        using Map::Units::SomeTribeBehaviorType;

        /*
          The search loop does the clear itself and breaks out, and the claim is guarded by
          a second `tribeID <= 0` test after it: the original jump-threads that test into
          the loop's exhausted exit (its own `return 0`) and into the entry test, but keeps
          it after the clear, where the loop variable has gone through the call.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x005227E0
        int TribesState::createTribeForPlayer(int playerID)
        {
            int tribeID;
            for (tribeID = 1250 - playerID; tribeID > 0; tribeID = tribeID - 8) {
                if (this->tribes[tribeID].tribeState == 0) {
                    MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                        sizeof(Tribe), '\0', &this->tribes[tribeID]);
                    break;
                }
            }
            if (tribeID <= 0) {
                return 0;
            }
            this->tribes[tribeID].owner = playerID;
            this->tribes[tribeID].tribeState = 2;
            this->tribes[tribeID].uid = DAT_GameCore::instance.uniqueGameObjectTracker;
            DAT_GameCore::instance.uniqueGameObjectTracker = DAT_GameCore::instance.uniqueGameObjectTracker + 1;
            this->tribes[tribeID].tribeType = ((AITribeType)0);
            this->tribes[tribeID].field_0x1c = 0;
            this->tribes[tribeID].field_0x1e = 0;
            this->tribes[tribeID].tribeBehaviorType = ((SomeTribeBehaviorType)0);
            this->tribes[tribeID].field_0x30 = 0;
            this->tribes[tribeID].selectionTargetUnitID = 0;
            this->tribes[tribeID].size = 0;
            return tribeID;
        }

    }
}
}
