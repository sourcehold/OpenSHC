#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00522C10
        // FUNCTION: STRONGHOLDCRUSADER 0x00522890
        int TribesState::createTribe(int playerID, int setAsCurrentTribeID)
        {
            int tribeID = 0;
            for (OpenSHC::DAT_CurrentTribeID = 1; OpenSHC::DAT_CurrentTribeID < countof(this->tribes);
                ++OpenSHC::DAT_CurrentTribeID) {
                if (this->tribes[OpenSHC::DAT_CurrentTribeID].tribeState == Map::Enums::TS_UNUSED) {
                    tribeID = OpenSHC::DAT_CurrentTribeID;
                    DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(Tribe), 0, &this->tribes[tribeID]);
                    break;
                }
            }
            if (tribeID <= 0) {
                return 0;
            }
            if (playerID == DAT_GameSynchronyState.currentPlayerSlotID && setAsCurrentTribeID) {
                this->DAT_CurrentTribeID = tribeID;
            }
            this->tribes[tribeID].owner = playerID;
            this->tribes[tribeID].tribeState = Map::Enums::TS_ACTIVE;
            this->tribes[tribeID].uid = DAT_GameCore.uniqueGameObjectTracker;
            ++DAT_GameCore.uniqueGameObjectTracker;
            this->tribes[tribeID].tribeType = 0;
            this->tribes[tribeID].field_0x1c = 0;
            this->tribes[tribeID].field_0x1e = 0;
            this->tribes[tribeID].tribeBehaviorType = 0;
            this->tribes[tribeID].field_0x30 = 0;
            this->tribes[tribeID].selectionTargetUnitID = 0;
            this->tribes[tribeID].size = 0;
            return tribeID;
        }

    }
}
}
