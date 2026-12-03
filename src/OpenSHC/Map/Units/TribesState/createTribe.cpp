#include "../../../Map.func.hpp"
#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;
        using Map::Units::SomeTribeBehaviorType;

        /*
          The same shape as createTribeForPlayer: the search loop (over the global
          DAT_CurrentTribeID) clears the free slot itself and breaks out, and the claim is
          guarded by a second `tribeID <= 0` test that the original keeps after the clear.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00522890
        int TribesState::createTribe(int playerID, int setAsCurrentTribeID)
        {
            int tribeID = 0;
            for (DAT_CurrentTribeID::instance = 1; (int)DAT_CurrentTribeID::instance < 1250;
                DAT_CurrentTribeID::instance = DAT_CurrentTribeID::instance + 1) {
                if (this->tribes[DAT_CurrentTribeID::instance].tribeState == 0) {
                    tribeID = DAT_CurrentTribeID::instance;
                    MACRO_CALL_MEMBER(IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                        sizeof(Tribe), '\0', &this->tribes[tribeID]);
                    break;
                }
            }
            if (tribeID <= 0) {
                return 0;
            }
            if (playerID == DAT_GameSynchronyState::instance.currentPlayerSlotID && setAsCurrentTribeID) {
                this->DAT_CurrentTribeID = tribeID;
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
