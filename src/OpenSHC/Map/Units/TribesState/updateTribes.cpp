#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_CurrentTribeID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

// Tribe types 17 and 18 each have their own markTribeAsAnimalTribe call in the original. MSVC merges two identical
// calls, so the second goes through another name for the function, which the linker resolves to it.
namespace MatchAlias {
namespace updateTribes {
    struct TribesState {
        void markTribeAsAnimalTribe(int tribeID);
    };
}
}
#pragma comment(linker,                                                                                                \
    "/alternatename:?markTribeAsAnimalTribe@TribesState@updateTribes@MatchAlias@@QAEXH@Z=?markTribeAsAnimalTribe@TribesState@Units@Map@OpenSHC@@QAEXH@Z")

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052BC80
        // FUNCTION: STRONGHOLDCRUSADER 0x0052B860
        void TribesState::updateTribes()
        {
            uint const tickSlot = DAT_GameCore.mapTimeInTicks & 0x1f;
            DAT_GameState.mapAndTime.eventCountdownRabbitInfestation--;
            OpenSHC::DAT_CurrentTribeID = 1;
            do {
                if (this->tribes[OpenSHC::DAT_CurrentTribeID].tribeState == 2) {
                    if (this->tribes[OpenSHC::DAT_CurrentTribeID].shotFiredCountdown > 0) {
                        this->tribes[OpenSHC::DAT_CurrentTribeID].shotFiredCountdown--;
                    }
                    if ((OpenSHC::DAT_CurrentTribeID & 0x1f) == tickSlot) {
                        this->computeTribePercentages(OpenSHC::DAT_CurrentTribeID);
                    }
                    if (DAT_GameSynchronyState.currentPlayerFullIDArray[this->tribes[OpenSHC::DAT_CurrentTribeID].owner]
                            != -1
                        || DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                        // human players: only the animal tribes keep their own behaviour
                        switch (this->tribes[OpenSHC::DAT_CurrentTribeID].tribeType) {
                        case 13:
                            this->processDeerMoving(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 14:
                            this->updateLionWolfTribeBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 15:
                            this->updateRabbitTribeBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 16:
                            this->updateCamelTribeBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        default:
                            this->updateTribeCombatStanceBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        }
                    } else {
                        switch (this->tribes[OpenSHC::DAT_CurrentTribeID].tribeType) {
                        case AI::Tribes::AITT_TUNNELERS:
                        case AI::Tribes::AITT_ARCHERS:
                        case AI::Tribes::AITT_LADDERMEN:
                        case AI::Tribes::AITT_SPEARMEN:
                        case AI::Tribes::AITT_PIKEMEN:
                        case AI::Tribes::AITT_CROSSBOWMEN:
                        case AI::Tribes::AITT_SWORDSMEN:
                        case AI::Tribes::AITT_MACEMEN:
                        case AI::Tribes::AITT_KNIGHTS:
                        case AI::Tribes::AITT_ENGINEERS:
                        case AI::Tribes::AITT_HOPS_FARMER_UNK:
                        case 19:
                        case 20:
                        case 21:
                        case AI::Tribes::AITT_CATAPULT:
                        case AI::Tribes::AITT_TREBUCHET:
                        case AI::Tribes::AITT_FIRE_BALLISTA:
                        case AI::Tribes::AITT_ARAB_ARCHER:
                        case AI::Tribes::AITT_ARAB_SLAVE:
                        case AI::Tribes::AITT_ARAB_SLINGER:
                        case AI::Tribes::AITT_ARAB_ASSASSIN:
                        case AI::Tribes::AITT_ARAB_HORSE_ARCHER:
                        case AI::Tribes::AITT_ARAB_SWORDSMAN:
                        case AI::Tribes::AITT_ARAB_FIRETHROWER:
                            DAT_TroopValueState.updateTribeBehaviorBasedOnBehaviorType(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 13:
                            this->processDeerMoving(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 14:
                            this->updateLionWolfTribeBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 15:
                            this->updateRabbitTribeBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 16:
                            this->updateCamelTribeBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 17:
                            this->markTribeAsAnimalTribe(OpenSHC::DAT_CurrentTribeID);
                            break;
                        case 18:
                            reinterpret_cast<MatchAlias::updateTribes::TribesState*>(this)->markTribeAsAnimalTribe(
                                OpenSHC::DAT_CurrentTribeID);
                            break;
                        default:
                            this->updateTribeCombatStanceBehavior(OpenSHC::DAT_CurrentTribeID);
                            break;
                        }
                    }
                    if (this->tribes[OpenSHC::DAT_CurrentTribeID].recentlyAttackedCountdown != 0) {
                        this->tribes[OpenSHC::DAT_CurrentTribeID].recentlyAttackedCountdown--;
                    }
                }
                OpenSHC::DAT_CurrentTribeID++;
            } while ((int)OpenSHC::DAT_CurrentTribeID < countof(this->tribes));
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
