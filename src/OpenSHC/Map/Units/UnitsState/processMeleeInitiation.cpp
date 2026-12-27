#include "../UnitsState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0054A090
        // FUNCTION: STRONGHOLDCRUSADER 0x00549C70
        void UnitsState::processMeleeInitiation(int unitID)

        {
            int _neighbourHeights[8];
            int _adjacentTiles[24];
            int _otherUnitID;
            if (this->units[unitID].canMelee != 0 && this->units[unitID].isHidden == 0
                && this->units[unitID].movementCooldown == 0
                && this->units[unitID].logicalState == OpenSHC::Map::Units::ULS_NORMAL && this->units[unitID].dying == 0
                && this->units[unitID].moveRelatedFlag != 1) {
                int _distanceThreshold;
                if (this->units[unitID].stateBasedSpeed > 0) {
                    _distanceThreshold = MEGD_WITH_STATE_SPEED;
                } else if (this->units[unitID].isSelectable_OR_matchTime != 0) {
                    /* depends on whether the unit is selectable */
                    _distanceThreshold = MEGD_SELECTABLE;
                } else {
                    _distanceThreshold = MEGD_OTHER;
                }
                if (this->units[unitID].closestEnemyMicroDistance <= _distanceThreshold
                    || this->units[unitID].attackedUnitID != 0
                    || this->units[unitID].unitType == OpenSHC::Map::Units::UT_LIONSHWOLF
                    || (this->units[unitID].isStalked != 0
                        && (((DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                                 || (LBUC_MANY_UNITS < this->unitCount))
                            && (((this->units[unitID].fixedRng ^ DAT_GameState.mapAndTime.totalGameTicks) & 0xf)
                                == 0))))) {
                    int _totalHeight = this->units[unitID].buildingHeight + this->units[unitID].terrainOrClimbHeight;
                    int _playerID = this->units[unitID].owner;
                    BOOLEnum _hasEnemyOnOwnTile = FALSE;
                    DAT_TileMapState.scanTile = this->units[unitID].tile;
                    DAT_TileMapState.scanTileY
                        = (int)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[DAT_TileMapState.scanTile];
                    uint _teamBitFlags = DAT_GameState.getEnemyPlayerMaskForUnit(unitID);
                    /* Handwritten assembly in the original: gathers a 24-bit mask of the surrounding tiles
                       (two rings) whose occupancy has a bit of another team set. It reads a dword at every
                       tile of the byte layer and parks the row centre with push/pop. */
                    __asm {
                        mov edi, dword ptr [DAT_TileMapState]TileMapState.ptr_MovementDirectionTranslationMatrix
                        mov esi, dword ptr [DAT_TileMapState]TileMapState.ptr_OccupancyLayer
                        mov eax, dword ptr [DAT_TileMapState]TileMapState.scanTile
                        add esi, eax
                        push esi
                        push esi
                        push esi
                        mov eax, dword ptr [DAT_TileMapState]TileMapState.scanTileY
                        shl eax, 5
                        add edi, eax
                        mov edx, 0
                        mov eax, dword ptr [esi + 1]
                        mov ebx, dword ptr [esi - 1]
                        and eax, _teamBitFlags
                        je skip_0x20
                        or edx, 0x20
                    skip_0x20:
                        and ebx, _teamBitFlags
                        je skip_0x2
                        or edx, 0x2
                    skip_0x2:
                        mov eax, dword ptr [esi + 2]
                        mov ebx, dword ptr [esi - 2]
                        and eax, _teamBitFlags
                        je skip_0x80000
                        or edx, 0x80000
                    skip_0x80000:
                        and ebx, _teamBitFlags
                        je skip_0x800
                        or edx, 0x800
                    skip_0x800:
                        mov ecx, dword ptr [edi]
                        add esi, ecx
                        mov eax, dword ptr [esi - 1]
                        mov ebx, dword ptr [esi + 1]
                        mov ecx, dword ptr [esi]
                        and eax, _teamBitFlags
                        je skip_0x1
                        or edx, 0x1
                    skip_0x1:
                        and ebx, _teamBitFlags
                        je skip_0x40
                        or edx, 0x40
                    skip_0x40:
                        and ecx, _teamBitFlags
                        je skip_0x80
                        or edx, 0x80
                    skip_0x80:
                        mov eax, dword ptr [esi - 2]
                        mov ebx, dword ptr [esi + 2]
                        and eax, _teamBitFlags
                        je skip_0x400
                        or edx, 0x400
                    skip_0x400:
                        and ebx, _teamBitFlags
                        je skip_0x100000
                        or edx, 0x100000
                    skip_0x100000:
                        mov ecx, dword ptr [edi + 0x10]
                        pop esi
                        add esi, ecx
                        mov eax, dword ptr [esi - 1]
                        mov ebx, dword ptr [esi + 1]
                        mov ecx, dword ptr [esi]
                        and eax, _teamBitFlags
                        je skip_0x4
                        or edx, 0x4
                    skip_0x4:
                        and ebx, _teamBitFlags
                        je skip_0x10
                        or edx, 0x10
                    skip_0x10:
                        and ecx, _teamBitFlags
                        je skip_0x8
                        or edx, 0x8
                    skip_0x8:
                        mov eax, dword ptr [esi - 2]
                        mov ebx, dword ptr [esi + 2]
                        and eax, _teamBitFlags
                        je skip_0x1000
                        or edx, 0x1000
                    skip_0x1000:
                        and ebx, _teamBitFlags
                        je skip_0x40000
                        or edx, 0x40000
                    skip_0x40000:
                        mov edi, dword ptr [DAT_TileMapState]TileMapState.ptr_MovementDirectionTranslationMatrix
                        pop esi
                        mov ebx, dword ptr [DAT_TileMapState]TileMapState.scanTileY
                        shl ebx, 5
                        mov ecx, dword ptr [edi + ebx]
                        add esi, ecx
                        sub ebx, 0x20
                        mov ecx, dword ptr [edi + ebx]
                        add esi, ecx
                        mov eax, dword ptr [esi - 1]
                        mov ebx, dword ptr [esi + 1]
                        mov ecx, dword ptr [esi]
                        and eax, _teamBitFlags
                        je skip_0x100
                        or edx, 0x100
                    skip_0x100:
                        and ebx, _teamBitFlags
                        je skip_0x400000
                        or edx, 0x400000
                    skip_0x400000:
                        and ecx, _teamBitFlags
                        je skip_0x800000
                        or edx, 0x800000
                    skip_0x800000:
                        mov eax, dword ptr [esi - 2]
                        mov ebx, dword ptr [esi + 2]
                        and eax, _teamBitFlags
                        je skip_0x200
                        or edx, 0x200
                    skip_0x200:
                        and ebx, _teamBitFlags
                        je skip_0x200000
                        or edx, 0x200000
                    skip_0x200000:
                        pop esi
                        mov ebx, dword ptr [DAT_TileMapState]TileMapState.scanTileY
                        shl ebx, 5
                        mov ecx, dword ptr [edi + ebx + 0x10]
                        add esi, ecx
                        add ebx, 0x20
                        mov ecx, dword ptr [edi + ebx + 0x10]
                        add esi, ecx
                        mov eax, dword ptr [esi - 1]
                        mov ebx, dword ptr [esi + 1]
                        mov ecx, dword ptr [esi]
                        and eax, _teamBitFlags
                        je skip_0x4000
                        or edx, 0x4000
                    skip_0x4000:
                        and ebx, _teamBitFlags
                        je skip_0x10000
                        or edx, 0x10000
                    skip_0x10000:
                        and ecx, _teamBitFlags
                        je skip_0x8000
                        or edx, 0x8000
                    skip_0x8000:
                        mov eax, dword ptr [esi - 2]
                        mov ebx, dword ptr [esi + 2]
                        and eax, _teamBitFlags
                        je skip_0x2000
                        or edx, 0x2000
                    skip_0x2000:
                        and ebx, _teamBitFlags
                        je skip_0x20000
                        or edx, 0x20000
                    skip_0x20000:
                        mov dword ptr [DAT_TileMapState]TileMapState.adjacentEnemyMask, edx
                    }
                    _otherUnitID = DAT_TileMapState.UnitLayer[DAT_TileMapState.scanTile];
                    if (_otherUnitID > 0) {
                        // a do loop behind its own test: a for loop loads `this` inside the loop, not in front of it
                        do {
                            if (_otherUnitID != unitID) {
                                if (this->units[unitID].owner == 0) {
                                    if (this->units[unitID].unitType != this->units[_otherUnitID].unitType) {
                                        _hasEnemyOnOwnTile = TRUE;
                                        break;
                                    }
                                } else if (DAT_GameState.mapAndTime.playerTeams[_playerID]
                                    != DAT_GameState.mapAndTime.playerTeams[this->units[_otherUnitID].owner]) {
                                    _hasEnemyOnOwnTile = TRUE;
                                    break;
                                }
                            }
                            _otherUnitID = this->units[_otherUnitID].nextUnitOnTheSameTile;
                        } while (_otherUnitID > 0);
                    }
                    if ((DAT_TileMapState.adjacentEnemyMask != 0) || (_hasEnemyOnOwnTile)) {
                        for (int i = 0; i < countof(_adjacentTiles); ++i) {
                            _adjacentTiles[i] = 0;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 0)) != 0) {
                            _adjacentTiles[0]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][7]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 1)) != 0) {
                            _adjacentTiles[1]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][6]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 2)) != 0) {
                            _adjacentTiles[2]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][5]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 3)) != 0) {
                            _adjacentTiles[3]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 4)) != 0) {
                            _adjacentTiles[4]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][3]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 5)) != 0) {
                            _adjacentTiles[5]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][2]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 6)) != 0) {
                            _adjacentTiles[6]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][1]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 7)) != 0) {
                            _adjacentTiles[7]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0]
                                + this->units[unitID].tile;
                        }
                        _neighbourHeights[0] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][7]
                            + this->units[unitID].tile);
                        _neighbourHeights[1] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][6]
                            + this->units[unitID].tile);
                        _neighbourHeights[2] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][5]
                            + this->units[unitID].tile);
                        _neighbourHeights[3] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                            + this->units[unitID].tile);
                        _neighbourHeights[4] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][3]
                            + this->units[unitID].tile);
                        _neighbourHeights[5] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][2]
                            + this->units[unitID].tile);
                        _neighbourHeights[6] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][1]
                            + this->units[unitID].tile);
                        _neighbourHeights[7] = DAT_TileMapState.getTotalHeightAtTile(
                            DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0]
                            + this->units[unitID].tile);
                        /* the row above is reached through negative columns of this row, as the original addresses it
                         */
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 8)) != 0) {
                            _adjacentTiles[8]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][-1]
                                + this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0];
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 9)) != 0) {
                            _adjacentTiles[9]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][-2]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][-1]
                                + this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0];
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 10)) != 0) {
                            _adjacentTiles[10]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][6]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][7]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 11)) != 0) {
                            _adjacentTiles[11] = this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][6] * 2;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 12)) != 0) {
                            _adjacentTiles[12]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][5]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][6]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 13)) != 0) {
                            _adjacentTiles[13]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][5]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][6]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 14)) != 0) {
                            _adjacentTiles[14]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][5]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 15)) != 0) {
                            _adjacentTiles[15]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][4]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 16)) != 0) {
                            _adjacentTiles[16]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][3]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 17)) != 0) {
                            _adjacentTiles[17]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][2]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY + 1][3]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][4]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 18)) != 0) {
                            _adjacentTiles[18]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][2]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][3]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 19)) != 0) {
                            _adjacentTiles[19] = this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][2] * 2;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 20)) != 0) {
                            _adjacentTiles[20]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][1]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][2]
                                + this->units[unitID].tile;
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 21)) != 0) {
                            _adjacentTiles[21]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][-7]
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][-6]
                                + this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0];
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 22)) != 0) {
                            _adjacentTiles[22]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][-7]
                                + this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0];
                        }
                        if ((DAT_TileMapState.adjacentEnemyMask & (1 << 23)) != 0) {
                            _adjacentTiles[23]
                                = DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY - 1][0]
                                + this->units[unitID].tile
                                + DAT_TileMapState.directionTranslationMatrix[DAT_TileMapState.scanTileY][0];
                        }
                        if (this->units[unitID].attackedUnitID != 0) {
                            _otherUnitID = this->units[unitID].attackedUnitID;
                            if (this->units[_otherUnitID].uid == this->units[unitID].attackedUnitUID
                                && this->units[_otherUnitID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                                && this->units[_otherUnitID].dying == 0) {
                                // look for the unit already fought on its own tile and the 24 around it
                                for (int _slot = -1;
                                    _slot < countof(DAT_UnitPropertiesDefinedData.meleeSearchSlotsByFacing[0]);
                                    ++_slot) {
                                    int _candidateTile;
                                    if (_slot == -1) {
                                        if (!_hasEnemyOnOwnTile) {
                                            continue;
                                        }
                                        _candidateTile = this->units[unitID].tile;
                                    } else {
                                        _candidateTile = _adjacentTiles[DAT_UnitPropertiesDefinedData
                                                .meleeSearchSlotsByFacing[this->units[unitID].facingDirection][_slot]];
                                    }
                                    if (_candidateTile == 0) {
                                        continue;
                                    }
                                    if (abs(_totalHeight - DAT_TileMapState.getTotalHeightAtTile(_candidateTile))
                                        >= MLRH_MAX_HEIGHT_DIFFERENCE) {
                                        continue;
                                    }
                                    if (_otherUnitID
                                        == this->getEnemyUnitIDNearby(unitID, _candidateTile, _totalHeight)) {
                                        DAT_UnitsState.setFacingDirectionTowardUnitMicro(unitID, _otherUnitID);
                                        // goto for the match: a flag tested behind the loop keeps `this` in ebx
                                        goto attack;
                                    }
                                }
                            }
                            this->units[unitID].attackedUnitID = 0;
                            this->units[unitID].attackedUnitUID = 0;
                            this->units[unitID].meleeAttackPending = 0;
                        }
                        // look for someone new to fight on the 24 tiles around the unit
                        for (int _slot = -1; _slot < countof(DAT_UnitPropertiesDefinedData.meleeSearchSlotsByFacing[0]);
                            ++_slot) {
                            int _candidateTile;
                            int _tileSlot;
                            if (_slot == -1) {
                                if (!_hasEnemyOnOwnTile) {
                                    continue;
                                }
                                _tileSlot = this->units[unitID].facingDirection;
                                _candidateTile = this->units[unitID].tile;
                            } else {
                                _tileSlot = DAT_UnitPropertiesDefinedData
                                                .meleeSearchSlotsByFacing[this->units[unitID].facingDirection][_slot];
                                _candidateTile = _adjacentTiles[_tileSlot];
                            }
                            if (_candidateTile == 0) {
                                continue;
                            }
                            if (_tileSlot >= 8) {
                                if (abs(_totalHeight
                                        - _neighbourHeights
                                            [DAT_UnitPropertiesDefinedData.meleeSlotHeightNeighbours[_tileSlot].x])
                                    > MLRH_MAX_HEIGHT_DIFFERENCE) {
                                    continue;
                                }
                                int _secondHeightIndex
                                    = DAT_UnitPropertiesDefinedData.meleeSlotHeightNeighbours[_tileSlot].y;
                                if (_secondHeightIndex != -1) {
                                    if (abs(_totalHeight - _neighbourHeights[_secondHeightIndex])
                                        > MLRH_MAX_HEIGHT_DIFFERENCE) {
                                        continue;
                                    }
                                }
                            }
                            _otherUnitID = this->getEnemyUnitIDNearby(unitID, _candidateTile, _totalHeight);
                            if (_otherUnitID <= 0) {
                                continue;
                            }
                            if (this->units[_otherUnitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                                continue;
                            }
                            if (this->units[_otherUnitID].dying != 0) {
                                continue;
                            }
                            if (abs((_totalHeight - this->units[_otherUnitID].buildingHeight)
                                    - this->units[_otherUnitID].terrainOrClimbHeight)
                                > MLRH_MAX_HEIGHT_DIFFERENCE) {
                                continue;
                            }
                            if ((this->units[unitID].unitType == OpenSHC::Map::Units::UT_LIONSHWOLF
                                    || this->units[unitID].unitType == OpenSHC::Map::Units::UT_CAGEDOG)
                                && this->units[_otherUnitID].isStalked != 0 && _slot >= 8) {
                                continue;
                            }
                            this->units[unitID].attackedUnitID = _otherUnitID;
                            this->units[unitID].attackedUnitUID = this->units[_otherUnitID].uid;
                            DAT_UnitsState.setFacingDirectionTowardUnitMicro(unitID, _otherUnitID);
                            break;
                        }
                        if (this->units[unitID].attackedUnitID == 0) {
                            // goto for the match: with the three stores written out here as well, both copies stay
                            goto noTarget;
                        }
                        if (this->units[_otherUnitID].canMelee != 0 && this->units[_otherUnitID].attackedUnitID == 0
                            && this->units[_otherUnitID].movementCooldown == 0) {
                            this->units[_otherUnitID].attackedUnitID = unitID;
                            this->units[_otherUnitID].attackedUnitUID = this->units[unitID].uid;
                            DAT_UnitsState.setFacingDirectionTowardUnitMicro(_otherUnitID, unitID);
                        }
                    attack:
                        if (this->units[unitID].state.generic != OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                            if (this->units[unitID].stepProgress == 8) {
                                this->saveUnitStateBeforeInterruption(unitID);
                                this->units[unitID].stepProgress = 8;
                                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_MELEE_ATTACK;
                                this->units[unitID].SA = 0;
                                this->units[unitID].animationCycleNumber = 0;
                                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                            } else {
                                this->units[unitID].meleeAttackPending = 1;
                            }
                        }
                        this->processUnitAttackOtherUnit(DAT_CurrentUnitSlotID, this->units[unitID].attackedUnitID);
                        return;
                    }
                noTarget:
                    this->units[unitID].meleeAttackPending = 0;
                    this->units[unitID].attackedUnitID = 0;
                    this->units[unitID].attackedUnitUID = 0;
                    return;
                }
            }
            /* Not able to fight at all, or no reason to look for a fight this tick. */
            this->units[unitID].attackedUnitUID = 0;
            this->units[unitID].attackedUnitID = 0;
            this->units[unitID].meleeAttackPending = 0;
        }

    }
}
}
