#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/Selection/DragBoxSelectionPriority.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::Selection::DragBoxSelectionPriority;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534C00
        // FUNCTION: STRONGHOLDCRUSADER 0x005347E0
        void UnitsState::applyDragBoxSelectionByPriority()
        {
            this->selectedForeignUnitOwner = 0;
            int _otherOwnUnits = 0;
            int _catapults = 0;
            int _trebuchets = 0;
            int _siegeTowers = 0;
            int _batteringRams = 0;
            int _shields = 0;
            int _mangonels = 0;
            int _ballistas = 0;
            int _fireBallistas = 0;
            uint _lordUnitID = 0;
            int _nonLordOwnUnits = 0;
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
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || this->units[DAT_CurrentUnitSlotID].dying
                    || this->units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime == 0
                    || this->units[DAT_CurrentUnitSlotID].isHidden
                    || this->units[DAT_CurrentUnitSlotID].state.generic
                        == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT
                    || (this->units[DAT_CurrentUnitSlotID].drawX == 0 && this->units[DAT_CurrentUnitSlotID].drawY == 0)
                    || this->units[DAT_CurrentUnitSlotID].drawX + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        >= _boxRight
                    || this->units[DAT_CurrentUnitSlotID].drawY + this->units[DAT_CurrentUnitSlotID].hitboxYOffset
                        >= _boxBottom
                    || this->units[DAT_CurrentUnitSlotID].spriteWidth + this->units[DAT_CurrentUnitSlotID].drawX
                            + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        < _boxLeft
                    || this->units[DAT_CurrentUnitSlotID].spriteHeight + this->units[DAT_CurrentUnitSlotID].drawY
                            + this->units[DAT_CurrentUnitSlotID].hitboxYOffset
                        < _boxTop
                    || (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_TUNNELER
                        && (this->units[DAT_CurrentUnitSlotID].state.tunneler
                                == OpenSHC::Map::Units::States::UST_WALKING_TO_TUNNEL_SITE
                            || this->units[DAT_CurrentUnitSlotID].state.tunneler
                                == OpenSHC::Map::Units::States::UST_DIGGING_TUNNEL_ENTRANCE))) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_LORD) {
                        _lordUnitID = DAT_CurrentUnitSlotID;
                        ++_otherOwnUnits;
                    } else {
                        ++_nonLordOwnUnits;
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                            ++_catapults;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                            ++_trebuchets;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TOWER) {
                            ++_siegeTowers;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType
                            == OpenSHC::Map::Units::UT_S_BATTERINGRAM) {
                            ++_batteringRams;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_SHIELD) {
                            ++_shields;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                            ++_mangonels;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                            ++_ballistas;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA) {
                            ++_fireBallistas;
                        } else {
                            ++_otherOwnUnits;
                        }
                    }
                } else if (this->units[DAT_CurrentUnitSlotID].owner != 0) {
                    this->selectedForeignUnitOwner = this->units[DAT_CurrentUnitSlotID].owner;
                }
            }
            if (_lordUnitID != 0 && _nonLordOwnUnits != 0) {
                --_otherOwnUnits;
                _lordUnitID = 0;
            }
            DragBoxSelectionPriority _priority;
            if (_otherOwnUnits != 0 || _catapults != 0 || _trebuchets != 0 || _siegeTowers != 0 || _batteringRams != 0
                || _shields != 0 || _mangonels != 0 || _ballistas != 0 || _fireBallistas != 0) {
                _priority = OpenSHC::Map::Units::Selection::DBSP_OWN_UNITS;
            } else {
                _priority = OpenSHC::Map::Units::Selection::DBSP_OTHER_PLAYERS_UNITS;
            }
            this->totalUnitsInSelection = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                this->units[DAT_CurrentUnitSlotID].isSelected = 0;
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL
                    || this->units[DAT_CurrentUnitSlotID].dying
                    || this->units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime == 0
                    || this->units[DAT_CurrentUnitSlotID].isHidden
                    || this->units[DAT_CurrentUnitSlotID].state.generic
                        == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT
                    || (this->units[DAT_CurrentUnitSlotID].drawX == 0 && this->units[DAT_CurrentUnitSlotID].drawY == 0)
                    || this->units[DAT_CurrentUnitSlotID].drawX + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        >= _boxRight
                    || this->units[DAT_CurrentUnitSlotID].drawY + this->units[DAT_CurrentUnitSlotID].hitboxYOffset
                        >= _boxBottom
                    || this->units[DAT_CurrentUnitSlotID].spriteWidth + this->units[DAT_CurrentUnitSlotID].drawX
                            + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        < _boxLeft
                    || this->units[DAT_CurrentUnitSlotID].spriteHeight + this->units[DAT_CurrentUnitSlotID].drawY
                            + this->units[DAT_CurrentUnitSlotID].hitboxYOffset
                        < _boxTop
                    || (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_TUNNELER
                        && (this->units[DAT_CurrentUnitSlotID].state.tunneler
                                == OpenSHC::Map::Units::States::UST_WALKING_TO_TUNNEL_SITE
                            || this->units[DAT_CurrentUnitSlotID].state.tunneler
                                == OpenSHC::Map::Units::States::UST_DIGGING_TUNNEL_ENTRANCE))) {
                    continue;
                }
                switch (_priority) {
                case OpenSHC::Map::Units::Selection::DBSP_OWN_UNITS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_LORD
                            || _lordUnitID != 0) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_CATAPULTS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_TREBUCHETS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_SIEGE_TOWERS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TOWER) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_BATTERING_RAMS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_SHIELDS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_SHIELD) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_MANGONELS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_BALLISTAS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_FIRE_BALLISTAS:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA) {
                            this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                            this->totalUnitsInSelection += 1;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::DBSP_OTHER_PLAYERS_UNITS:
                    if (this->units[DAT_CurrentUnitSlotID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                        this->units[DAT_CurrentUnitSlotID].isSelected = 1;
                        this->totalUnitsInSelection += 1;
                    }
                }
            }
        }

    }
}
}
