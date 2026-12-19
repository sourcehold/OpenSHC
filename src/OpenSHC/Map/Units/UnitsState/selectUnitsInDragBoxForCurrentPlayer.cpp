#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00534D10
        void UnitsState::selectUnitsInDragBoxForCurrentPlayer()
        {
            LONG _boxLeft;
            LONG _boxRight;
            if (DAT_MouseState.selectionBox.left > DAT_MouseState.selectionBox.right) {
                _boxLeft = DAT_MouseState.selectionBox.right;
                _boxRight = DAT_MouseState.selectionBox.left;
            } else {
                _boxLeft = DAT_MouseState.selectionBox.left;
                _boxRight = DAT_MouseState.selectionBox.right;
            }
            LONG _boxTop;
            LONG _boxBottom;
            if (DAT_MouseState.selectionBox.top > DAT_MouseState.selectionBox.bottom) {
                _boxTop = DAT_MouseState.selectionBox.bottom;
                _boxBottom = DAT_MouseState.selectionBox.top;
            } else {
                _boxTop = DAT_MouseState.selectionBox.top;
                _boxBottom = DAT_MouseState.selectionBox.bottom;
            }
            this->totalUnitsInSelection = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                this->units[DAT_CurrentUnitSlotID].isSelected = 0;
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].dying) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime == 0) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].unknownTestAgainst0_2) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].state.generic
                    == OpenSHC::Map::Units::States::US_JESTER_ROAM_TO) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].ifSelectedThenPlayerID
                    != DAT_GameSynchronyState.currentPlayerSlotID) {
                    if (this->units[DAT_CurrentUnitSlotID].drawX == 0
                        && this->units[DAT_CurrentUnitSlotID].drawY == 0) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].drawX + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        >= _boxRight) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].drawY + this->units[DAT_CurrentUnitSlotID].someDrawYOffset
                        >= _boxBottom) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].spriteWidthUnk + this->units[DAT_CurrentUnitSlotID].drawX
                            + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        < _boxLeft) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].spriteHeightUnk + this->units[DAT_CurrentUnitSlotID].drawY
                            + this->units[DAT_CurrentUnitSlotID].someDrawYOffset
                        < _boxTop) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TOWER
                        && this->units[DAT_CurrentUnitSlotID].state.generic
                            == (OpenSHC::Map::Units::States::US_STAND_UPUnk
                                | OpenSHC::Map::Units::States::US_IDLEUnk)) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_TUNNELER
                        && (this->units[DAT_CurrentUnitSlotID].state.generic
                                == OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk
                            || this->units[DAT_CurrentUnitSlotID].state.generic
                                == OpenSHC::Map::Units::States::US_STAND_UPUnk)) {
                        continue;
                    }
                }
                if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                    && this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_LORD) {
                    this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                    this->totalUnitsInSelection += 1;
                }
            }
        }

    }
}
}
