#include "../UnitsState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00531220
        BOOLEnum UnitsState::processUnitAttackOtherUnit(int unitID, int unit2ID)
        {
            int _tribeID = this->units[unit2ID].tribeID;
            /* get the damage from the array based: row is unit1ID type, column is unit2ID type */
            int _damage = DAT_UnitPropertiesDefinedData::instance
                              .MELEE_DAMAGE[this->units[unitID].unitType][this->units[unit2ID].unitType];
            // for the match: _unit2Type is an int declared behind the damage, and the flag is declared up here
            int const _unit2Type = this->units[unit2ID].unitType;
            BOOLEnum _hasSpecialDeathSound = FALSE;
            /* if unit 1 is not a lord */
            if (this->units[unitID].unitType != OpenSHC::Map::Units::UT_LORD) {
                // the owner through the global, as the original reads it: this-> loses the match
                _damage = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::computeDamageFearFactorBonus, this)(
                    _damage, DAT_UnitsState::instance.units[unitID].owner);
            }
            if (this->units[unitID].owner != 0 && this->units[unit2ID].owner != this->units[unitID].owner) {
                /* let unit 2 know we attacked them? */
                this->units[unit2ID].lastEncounteredEnemyPlayerID = this->units[unitID].owner;
                this->units[unit2ID].lastEncounteredEnemyUnitIDUnk = unitID;
            }
            /* decrement the health of unit 2 by damage */
            this->units[unit2ID].health -= _damage;
            if (this->units[unit2ID].health <= 0) {
                this->units[unit2ID].health = 0;
            }
            /* compute the health bar in percentages */
            int _healthPercentage;
            if (this->units[unit2ID].maxHealth == 0) {
                _healthPercentage = 100;
            } else {
                _healthPercentage = (this->units[unit2ID].health * 100) / this->units[unit2ID].maxHealth;
            }
            this->units[unit2ID].healthPercentage = _healthPercentage;
            this->units[unit2ID].healthbar = (short)_healthPercentage / 10;
            if (this->units[unit2ID].health <= 0 && this->units[unit2ID].isStalked != 0) {
                switch (this->units[unitID].unitType) {
                case OpenSHC::Map::Units::UT_WOODCUTTER:
                case OpenSHC::Map::Units::UT_LORD:
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_LORD_HIT);
                    break;
                case OpenSHC::Map::Units::UT_E_SPEAR:
                case OpenSHC::Map::Units::UT_A_ARCHER:
                case OpenSHC::Map::Units::UT_A_SLINGER:
                case OpenSHC::Map::Units::UT_A_HARCHER:
                case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_SPEAR_HIT);
                    break;
                case OpenSHC::Map::Units::UT_E_PIKE:
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_PIKE_HIT);
                    break;
                case OpenSHC::Map::Units::UT_E_MACE:
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_MACE_HIT);
                    break;
                case OpenSHC::Map::Units::UT_E_SWORD:
                case OpenSHC::Map::Units::UT_E_KNIGHT:
                case OpenSHC::Map::Units::UT_A_ASSASSIN:
                case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_SWORD_HIT);
                    break;
                }
            }
            // the victim that survives is handled last, as in the original: an early return for it loses the match
            if (this->units[unit2ID].health <= 0) {
                this->units[unit2ID].dying = 1;
                if (_tribeID > 0) {
                    DAT_TribesState::instance.tribes[_tribeID].predatorNearby = 1;
                }
                this->units[unit2ID].animationCycleNumber = 0;
                // one arm per attacker type: a single test over the eleven types loses the match
                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_SWORD) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_KNIGHT) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_SPEAR) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_PIKE) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_XBOW) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_ARCHER) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_ARCHER) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_ASSASSIN) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_HARCHER) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_SWORDSMAN) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_FIRETHROWER) {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_DEATH_03;
                } else {
                    this->units[unit2ID].state.generic = OpenSHC::Map::Units::States::US_STONE_DEATH_01;
                }
                this->units[unit2ID].tunnelerFinishedDigging = 1;
                // read behind the flag store, as in the original: declared at its first use it loses the match
                uint const _deathVariant = this->units[unit2ID].fixedRng & 1;
                // no early return below: a second `return TRUE` loses the match
                if (this->units[unit2ID].isStalked == 0) {
                    switch (_unit2Type) {
                    case OpenSHC::Map::Units::UT_S_SHIELD:
                        if (this->units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                            > 0) {
                            MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_BODY_HIT);
                        } else {
                            MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_SIEGE_DIE);
                        }
                        break;
                    case OpenSHC::Map::Units::UT_S_CATAPULT:
                    case OpenSHC::Map::Units::UT_S_MANGONEL:
                    case OpenSHC::Map::Units::UT_S_TOWER:
                    case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                    case OpenSHC::Map::Units::UT_S_BALLISTA:
                    case OpenSHC::Map::Units::UT_S_FBALLISTA:
                        MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_SIEGE_DIE);
                        break;
                    case OpenSHC::Map::Units::UT_S_TREBUCHET:
                        MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_TR_DIE);
                        break;
                    default:
                        if (_unit2Type == OpenSHC::Map::Units::UT_BREWER || _unit2Type == OpenSHC::Map::Units::UT_TANNER
                            || _unit2Type == OpenSHC::Map::Units::UT_LADY
                            || _unit2Type == OpenSHC::Map::Units::UT_MOTHER
                            || (_unit2Type == OpenSHC::Map::Units::UT_CHILD && this->units[unitID].spriteID == 129)) {
                            _hasSpecialDeathSound = TRUE;
                            MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_GIRL_DIE);
                        }
                        if (_unit2Type == OpenSHC::Map::Units::UT_LORD) {
                            if (this->units[unit2ID].owner == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk,
                                    DAT_SFXState::ptr)(OpenSHC::Audio::SFX::SEID_PLAYER_LORD_DEATH);
                                if (DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::MSS::SoundSystem_Func::setSomeSoundTime,
                                        DAT_SoundSystemState::ptr)();
                                }
                            } else {
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::setUpSFXToPlayUnk,
                                    DAT_SFXState::ptr)(OpenSHC::Audio::SFX::SEID_AI_LORD_DEATH);
                            }
                            _hasSpecialDeathSound = TRUE;
                        } else if (_unit2Type == OpenSHC::Map::Units::UT_JESTER) {
                            MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_JESTER_DIE);
                            _hasSpecialDeathSound = TRUE;
                        }
                        switch (this->units[unitID].unitType) {
                        case OpenSHC::Map::Units::UT_WOODCUTTER:
                            if (_hasSpecialDeathSound) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_LORD_HIT);
                            } else {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_LORD_KILL);
                            }
                            break;
                        case OpenSHC::Map::Units::UT_LORD:
                            if (_hasSpecialDeathSound) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_LORD_HIT);
                            } else if (this->units[unitID].unknownLordTypeBasedMissionSpecificValue_01 == 0) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_LORD_KILL);
                            } else {
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                    DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                    OpenSHC::DE::SHCDE::FX_ARAB_LORD_KILL);
                            }
                            break;
                        case OpenSHC::Map::Units::UT_E_SPEAR:
                        case OpenSHC::Map::Units::UT_A_ARCHER:
                        case OpenSHC::Map::Units::UT_A_SLINGER:
                        case OpenSHC::Map::Units::UT_A_HARCHER:
                        case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                            if (_hasSpecialDeathSound) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_SPEAR_HIT);
                                break;
                            }
                            // falls through: the death sounds are the pike's
                        case OpenSHC::Map::Units::UT_E_PIKE:
                            if (_hasSpecialDeathSound) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_PIKE_HIT);
                            } else if (_deathVariant == 0) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_DEATH_SPEAR);
                            } else if (_deathVariant == 1) {
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                    DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                    OpenSHC::DE::SHCDE::FX_DEATH_SPEAR2);
                            }
                            break;
                        case OpenSHC::Map::Units::UT_E_MACE:
                            if (_hasSpecialDeathSound) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_MACE_HIT);
                            } else if (_deathVariant == 0) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_DEATH_CLUB);
                            } else if (_deathVariant == 1) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_DEATH_CLUB2);
                            }
                            break;
                        case OpenSHC::Map::Units::UT_E_SWORD:
                        case OpenSHC::Map::Units::UT_E_KNIGHT:
                        case OpenSHC::Map::Units::UT_A_ASSASSIN:
                        case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                            if (_hasSpecialDeathSound) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_SWORD_HIT);
                            } else if (_deathVariant == 0) {
                                MACRO_CALL_MEMBER(
                                    OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                    this->units[unit2ID].x, this->units[unit2ID].y, OpenSHC::DE::SHCDE::FX_DEATH_SWORD);
                            } else if (_deathVariant == 1) {
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                    DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                    OpenSHC::DE::SHCDE::FX_DEATH_SWORD2);
                            }
                            break;
                        default:
                            if (!_hasSpecialDeathSound) {
                                // one of eight body-hit sounds, fixed per unit
                                uint const _hitSound = this->units[unit2ID].fixedRng & 7;
                                if (_hitSound == 0) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT);
                                } else if (_hitSound == 1) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT2);
                                } else if (_hitSound == 2) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT3);
                                } else if (_hitSound == 3) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT4);
                                } else if (_hitSound == 4) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT5);
                                } else if (_hitSound == 5) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT6);
                                } else if (_hitSound == 6) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT7);
                                } else if (_hitSound == 7) {
                                    MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                        DAT_SFXState::ptr)(this->units[unit2ID].x, this->units[unit2ID].y,
                                        OpenSHC::DE::SHCDE::FX_BODY_HIT8);
                                }
                            }
                            break;
                        }
                    }
                }
                return TRUE;
            }
            // the owner through the global, as the original reads it: this-> loses the match
            if (DAT_GameSynchronyState::instance.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_UnitsState::instance.units[unit2ID].owner
                    == DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXWeAreUnderAttack, DAT_SFXState::ptr)();
            }
            return FALSE;
        }

    }
}
}
