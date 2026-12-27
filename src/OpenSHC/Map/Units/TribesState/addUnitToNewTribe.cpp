#include "../TribesState.func.hpp"

#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/AI/Tribes/AIVUnitTypeTribeArrayOffset.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005258D0
        // FUNCTION: STRONGHOLDCRUSADER 0x005254C0
        BOOLEnum TribesState::addUnitToNewTribe(uint unitID)
        {
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                return FALSE;
            }
            int _playerID = DAT_UnitsState.units[unitID].owner;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[_playerID] != -1) {
                return FALSE;
            }
            int const _tribeID = DAT_UnitsState.units[unitID].tribeID;
            if (0 < _tribeID && this->tribes[_tribeID].uid == DAT_UnitsState.units[unitID].tribeUID
                && this->tribes[_tribeID].tribeState != 0) {
                return FALSE;
            }
            int _newTribeID = this->createTribe(_playerID, 0);
            if (0 < _newTribeID) {
                UnitTypeShort _unitType = DAT_UnitsState.units[unitID].unitType;
                if (_unitType == Map::Units::UT_E_ARCHER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARCHERS;
                } else if (_unitType == Map::Units::UT_E_XBOW) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_CROSSBOWMEN;
                } else if (_unitType == Map::Units::UT_E_SPEAR) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_SPEARMEN;
                } else if (_unitType == Map::Units::UT_E_PIKE) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_PIKEMEN;
                } else if (_unitType == Map::Units::UT_E_MACE) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_MACEMEN;
                } else if (_unitType == Map::Units::UT_E_SWORD) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_SWORDSMEN;
                } else if (_unitType == Map::Units::UT_E_KNIGHT) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_KNIGHTS;
                } else if (_unitType == Map::Units::UT_E_LADDER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_LADDERMEN;
                } else if (_unitType == Map::Units::UT_E_ENGINEER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ENGINEERS;
                } else if (_unitType == Map::Units::UT_HOPSFARMER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_HOPS_FARMER_UNK;
                } else if (_unitType == Map::Units::UT_TUNNELER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_TUNNELERS;
                } else if (_unitType == Map::Units::UT_A_ARCHER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_ARCHER;
                } else if (_unitType == Map::Units::UT_A_SLAVE) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_SLAVE;
                } else if (_unitType == Map::Units::UT_A_SLINGER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_SLINGER;
                } else if (_unitType == Map::Units::UT_A_ASSASSIN) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_ASSASSIN;
                } else if (_unitType == Map::Units::UT_A_HARCHER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_HORSE_ARCHER;
                } else if (_unitType == Map::Units::UT_A_SWORDSMAN) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_SWORDSMAN;
                } else if (_unitType == Map::Units::UT_A_FIRETHROWER) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_ARAB_FIRETHROWER;
                } else if (_unitType == Map::Units::UT_S_FBALLISTA) {
                    this->tribes[_newTribeID].tribeType = AI::Tribes::AITT_FIRE_BALLISTA;
                }
                this->tribes[_newTribeID].destinationIndex = 1;
                this->tribes[_newTribeID].attackWave = DAT_TroopValueState.attackInfo.inv_count;
                _unitType = DAT_UnitsState.units[unitID].unitType;
                if (_unitType == Map::Units::UT_E_ENGINEER) {
                    if (DAT_UnitsState.units[unitID].state.engineer == Map::Units::States::USEN_WALKING_TO_SIEGE_TENT) {
                        this->tribes[_newTribeID].tribeBehaviorType
                            = Map::Units::STBT_0x410_SIEGE_EQUIPMENT_CONSTRUCTION;
                    }
                } else if ((_unitType == Map::Units::UT_TUNNELER)
                    && (DAT_UnitsState.units[unitID].state.tunneler
                        == Map::Units::States::UST_WALKING_TO_TUNNEL_SITE)) {
                    this->tribes[_newTribeID].tribeBehaviorType = Map::Units::STBT_0x415;
                }
                this->addUnitToTribe(unitID, _newTribeID);
                return TRUE;
            }
            return FALSE;
        }

    }
}
}
