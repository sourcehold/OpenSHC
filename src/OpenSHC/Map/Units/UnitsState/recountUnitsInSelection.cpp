#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/Selection/UnitSelectionEnumInt.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00535660
        // FUNCTION: STRONGHOLDCRUSADER 0x00535240
        void UnitsState::recountUnitsInSelection()
        {
            for (int i = 0; i < countof(this->selectionUnitType); ++i) {
                this->selectionUnitType[i] = 0;
            }
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[unitID].dying) {
                    continue;
                }
                if (this->units[unitID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                    continue;
                }
                if (!this->units[unitID].isSelected) {
                    continue;
                }
                switch (this->units[unitID].unitType) {
                case OpenSHC::Map::Units::UT_E_ARCHER:
                    ++this->selectionUnitType[Selection::USE_E_ARCHERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_XBOW:
                    ++this->selectionUnitType[Selection::USE_E_CROSSBOWMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_SPEAR:
                    ++this->selectionUnitType[Selection::USE_E_SPEARMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_PIKE:
                    ++this->selectionUnitType[Selection::USE_E_PIKEMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_MACE:
                    ++this->selectionUnitType[Selection::USE_E_MACEMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_SWORD:
                    ++this->selectionUnitType[Selection::USE_E_SWORDSMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_KNIGHT:
                    ++this->selectionUnitType[Selection::USE_E_KNIGHTS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_LADDER:
                    ++this->selectionUnitType[Selection::USE_E_LADDERMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_ENGINEER:
                    ++this->selectionUnitType[Selection::USE_E_ENGINEERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_E_MONK:
                    ++this->selectionUnitType[Selection::USE_E_MONKS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_TUNNELER:
                    ++this->selectionUnitType[Selection::USE_E_TUNNELERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_CATAPULT:
                    ++this->selectionUnitType[Selection::USE_E_CATAPULTS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_TREBUCHET:
                    ++this->selectionUnitType[Selection::USE_E_TREBUCHETS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_MANGONEL:
                    ++this->selectionUnitType[Selection::USE_E_MANGONELS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_TOWER:
                    ++this->selectionUnitType[Selection::USE_E_SIEGETOWERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                    ++this->selectionUnitType[Selection::USE_E_BATTERING_RAMS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_SHIELD:
                    ++this->selectionUnitType[Selection::USE_E_SHIELDS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_BALLISTA:
                    ++this->selectionUnitType[Selection::USE_E_BALLISTAS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_ARCHER:
                    ++this->selectionUnitType[Selection::USE_A_ARAB_ARCHERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_SLAVE:
                    ++this->selectionUnitType[Selection::USE_A_SLAVES];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_SLINGER:
                    ++this->selectionUnitType[Selection::USE_A_SLINGERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_ASSASSIN:
                    ++this->selectionUnitType[Selection::USE_A_ASSASSINS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_HARCHER:
                    ++this->selectionUnitType[Selection::USE_A_HORSE_ARCHERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                    ++this->selectionUnitType[Selection::USE_A_SWORDSMEN];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                    ++this->selectionUnitType[Selection::USE_A_FIRETHROWERS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                    ++this->selectionUnitType[Selection::USE_A_FIRE_BALLISTAS];
                    this->nHasOwnedUnitInSelection = 1;
                    break;
                default:
                    break;
                }
            }
            int _slot = 0;
            for (int k = 0; k < countof(this->selectionSlots); ++k) {
                this->selectionSlots[k] = -1;
            }
            for (int i = 0; i <= countof(this->selectionUnitType) - 1; ++i) {
                if (this->selectionUnitType[i] != 0) {
                    this->selectionSlots[_slot] = i;
                    ++_slot;
                    if (_slot >= countof(this->selectionSlots)) {
                        break;
                    }
                }
            }
        }

    }
}
}
