#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/Selection/UnitHitBoxFilter.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053DDE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053D9C0
        uint UnitsState::getUnitInHitBox(UnitHitBoxFilter filterMode)
        {
            int _hitboxXStart;
            int _hitboxXEnd;
            if (DAT_MouseState.hitboxXStart > DAT_MouseState.hitboxXEnd) {
                _hitboxXStart = DAT_MouseState.hitboxXEnd;
                _hitboxXEnd = DAT_MouseState.hitboxXStart;
            } else {
                _hitboxXStart = DAT_MouseState.hitboxXStart;
                _hitboxXEnd = DAT_MouseState.hitboxXEnd;
            }
            int _hitboxYStart;
            int _hitboxYEnd;
            if (DAT_MouseState.hitboxYStart > DAT_MouseState.hitboxYEnd) {
                _hitboxYStart = DAT_MouseState.hitboxYEnd;
                _hitboxYEnd = DAT_MouseState.hitboxYStart;
            } else {
                _hitboxYStart = DAT_MouseState.hitboxYStart;
                _hitboxYEnd = DAT_MouseState.hitboxYEnd;
            }
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].dying) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].isHidden) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].state.generic
                    == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
                    continue;
                }
                if (DAT_MinimapViewState.minimapClickEnabled != 0) {
                    if (abs(DAT_ViewportRenderState.viewportState.mouseTileX - this->units[DAT_CurrentUnitSlotID].x)
                        >= 2) {
                        continue;
                    }
                    if (abs(DAT_ViewportRenderState.viewportState.mouseTileY - this->units[DAT_CurrentUnitSlotID].y)
                        >= 2) {
                        continue;
                    }
                } else {
                    if (this->units[DAT_CurrentUnitSlotID].drawX == 0
                        && this->units[DAT_CurrentUnitSlotID].drawY == 0) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].drawX + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        >= _hitboxXEnd) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].drawY + this->units[DAT_CurrentUnitSlotID].hitboxYOffset
                        >= _hitboxYEnd) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].spriteWidth + this->units[DAT_CurrentUnitSlotID].drawX
                            + this->units[DAT_CurrentUnitSlotID].drawXOffset
                        < _hitboxXStart) {
                        continue;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].spriteHeight + this->units[DAT_CurrentUnitSlotID].drawY
                            + this->units[DAT_CurrentUnitSlotID].hitboxYOffset
                        < _hitboxYStart) {
                        continue;
                    }
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TOWER
                    && this->units[DAT_CurrentUnitSlotID].state.siegeTower
                        == OpenSHC::Map::Units::States::USTW_DOCKED) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_TUNNELER
                    && (this->units[DAT_CurrentUnitSlotID].state.tunneler
                            == OpenSHC::Map::Units::States::UST_WALKING_TO_TUNNEL_SITE
                        || this->units[DAT_CurrentUnitSlotID].state.tunneler
                            == OpenSHC::Map::Units::States::UST_DIGGING_TUNNEL_ENTRANCE)) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_CAMELSHBEAR) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_ANTELOPESHDEER
                    && this->selectionHasNoRangedUnits() != 0) {
                    continue;
                }
                switch (filterMode) {
                case OpenSHC::Map::Units::Selection::UHBF_ENEMY_TEAM:
                    if (DAT_GameState.mapAndTime.playerTeams[this->units[DAT_CurrentUnitSlotID].owner]
                        != DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
                        return DAT_CurrentUnitSlotID;
                    }
                    break;
                case OpenSHC::Map::Units::Selection::UHBF_ANY:
                    return DAT_CurrentUnitSlotID;
                case OpenSHC::Map::Units::Selection::UHBF_OWN:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        return DAT_CurrentUnitSlotID;
                    }
                    break;
                case OpenSHC::Map::Units::Selection::UHBF_ANY_PLAYER_SELECTABLE:
                    if (this->units[DAT_CurrentUnitSlotID].owner != 0
                        && this->units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime != 0) {
                        return DAT_CurrentUnitSlotID;
                    }
                    break;
                case OpenSHC::Map::Units::Selection::UHBF_OWN_SELECTABLE:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID
                        && this->units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime != 0) {
                        return DAT_CurrentUnitSlotID;
                    }
                    break;
                case OpenSHC::Map::Units::Selection::UHBF_OWN_SIEGE_ENGINE:
                    if (this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_BATTERINGRAM
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_TOWER
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_SHIELD) {
                            return DAT_CurrentUnitSlotID;
                        }
                    }
                    break;
                case OpenSHC::Map::Units::Selection::UHBF_OWN_LADDERMAN:
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_E_LADDER
                        && this->units[DAT_CurrentUnitSlotID].owner == DAT_GameSynchronyState.currentPlayerSlotID) {
                        return DAT_CurrentUnitSlotID;
                    }
                    break;
                }
            }
            return 0;
        }

    }
}
}
