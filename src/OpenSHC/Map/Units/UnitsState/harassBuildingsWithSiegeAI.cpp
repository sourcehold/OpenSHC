#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0053D030
        BOOLEnum UnitsState::harassBuildingsWithSiegeAI(int unitID)
        {
            int _playerID = this->units[unitID].owner;
            int _siegeKind = OpenSHC::Map::Entities::ET_NONE;
            int _searchRange = SHAR_HEIGHT_MARGIN;
            BOOLEnum _isFireBallista = FALSE;
            switch (this->units[unitID].unitType) {
            case OpenSHC::Map::Units::UT_S_CATAPULT:
                _siegeKind = OpenSHC::Map::Entities::ET_CATAPULT;
                _searchRange = SHAR_CATAPULT_HEIGHT_MARGIN;
                if (this->units[unitID].stoneAmmunition <= 0) {
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.isAIPlayer(_playerID)) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionAcquireAmmunitionOrPlanToBuyStone(
                            _playerID, unitID);
                    }
                    return FALSE;
                }
                break;
            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                _siegeKind = OpenSHC::Map::Entities::ET_TREBUCHET;
                if (this->units[unitID].stoneAmmunition <= 0) {
                    if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                        && DAT_GameSynchronyState.isAIPlayer(_playerID)) {
                        OpenSHC::UI::MenuItems::BuildingAndStatusMenu::ActionAcquireAmmunitionOrPlanToBuyStone(
                            _playerID, unitID);
                    }
                    return FALSE;
                }
                break;
            case OpenSHC::Map::Units::UT_S_MANGONEL:
            case OpenSHC::Map::Units::UT_S_BALLISTA:
                _siegeKind = OpenSHC::Map::Entities::ET_MANGONEL;
                break;
            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                _siegeKind = OpenSHC::Map::Entities::ET_FIREBALLISTA;
                _isFireBallista = TRUE;
            }
            uint _defaultHeightAtTarget = 0;
            uint _heightAtTarget = 0;
            if (this->units[unitID].targetSearchCooldown > 0) {
                _defaultHeightAtTarget = DAT_TileMapState.DefaultHeightLayer[this->units[unitID].targetSearchCooldown];
                _heightAtTarget = DAT_TileMapState.HeightLayer[this->units[unitID].targetSearchCooldown];
            }
            int _shootAtMicroX;
            int _shootAtMicroY;
            int _shootAtZ;
            if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                if (DAT_BuildingsState.buildings[this->units[unitID].targetID_OR_targetBuildingID].uid
                    == this->units[unitID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID) {
                    int _halfBuildingSize
                        = (int)(DAT_BuildingsState.buildings[this->units[unitID].targetID_OR_targetBuildingID]
                                    .widthOrHeight
                              * 8)
                        / 2;
                    _shootAtMicroX = _halfBuildingSize
                        + DAT_BuildingsState.buildings[this->units[unitID].targetID_OR_targetBuildingID].x * 8;
                    _shootAtMicroY = _halfBuildingSize
                        + DAT_BuildingsState.buildings[this->units[unitID].targetID_OR_targetBuildingID].y * 8;
                    _shootAtZ
                        = DAT_BuildingsState.buildings[this->units[unitID].targetID_OR_targetBuildingID].terrainHeight;
                } else {
                    // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
                    if (_playerID > 12345678) {
                        this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    } else if (_playerID > 87654321) {
                        this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    } else {
                        this->units[unitID].targetingType = OpenSHC::Map::Units::UIT_NO_TARGET;
                    }
                    return FALSE;
                }
            } else if (this->units[unitID].targetSearchCooldown > 0
                && (DAT_TileMapState.LogicLayer[this->units[unitID].targetSearchCooldown]
                       & LogicHelpers::L_WALL_OR_GATEHOUSE)
                    != 0
                && (int)(_heightAtTarget - _defaultHeightAtTarget) > SHAR_MIN_WALL_HEIGHT
                && _siegeKind != OpenSHC::Map::Entities::ET_FIREBALLISTA
                && DAT_GameState.mapAndTime.playerTeams[_playerID]
                    != DAT_GameState.mapAndTime
                        .playerTeams[(DAT_TileMapState.WallOwnerLayer[this->units[unitID].targetSearchCooldown]
                                         & LogicHelpers::WO_OWNER_MASK)
                            + 1]) {
                _shootAtZ = (int)(_heightAtTarget - _defaultHeightAtTarget) / 2 + _defaultHeightAtTarget;
                // x before y: the original computes the wall tile's y * 8 last
                _shootAtMicroX
                    = (this->units[unitID].targetSearchCooldown
                          - DAT_ViewportRenderState
                              .translationMatrix[DAT_ViewportRenderState
                                      .tileTranslationMatrix_YComponent[this->units[unitID].targetSearchCooldown]]
                              .addXgetTile)
                    * 8;
                _shootAtMicroY
                    = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[this->units[unitID].targetSearchCooldown]
                    * 8;
            } else {
                DAT_PathFindingState.ALG_TargetTile = 0;
                int _maxTargetDistance;
                if (this->units[unitID].aiUnitBehaviourType == 21
                    || this->units[unitID].unknownSiegeTentRelated02 == 3) {
                    _maxTargetDistance = SHAR_NEAR_ZONE_DISTANCE;
                } else {
                    _maxTargetDistance = SHAR_ZONE_DISTANCE;
                }
                int _searchFlags;
                if (_siegeKind == OpenSHC::Map::Entities::ET_FIREBALLISTA) {
                    _searchFlags = SHAR_FIRE_BALLISTA_RANGE;
                } else if (_siegeKind == OpenSHC::Map::Entities::ET_TREBUCHET) {
                    _searchFlags = SHAR_TREBUCHET_RANGE;
                } else {
                    _searchFlags = SHAR_OTHER_RANGE;
                }
                int _attackFacingDirection = this->units[unitID].attackFacingDirection;
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    DAT_PathFindingState.findBestAttackTargetTileWithHeightAndOwner(_searchFlags, this->units[unitID].x,
                        this->units[unitID].y, this->units[unitID].facingDirection + _attackFacingDirection & 7,
                        _searchRange, _attackFacingDirection, this->units[unitID].siegeTargetPlayerID,
                        DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].minHackPathCost
                            + SHAR_ZONE_DISTANCE_MARGIN,
                        _isFireBallista);
                } else {
                    DAT_PathFindingState.findBestAttackTargetTileWithHeightAndOwner(_searchFlags, this->units[unitID].x,
                        this->units[unitID].y, this->units[unitID].facingDirection + _attackFacingDirection & 7,
                        _searchRange, _attackFacingDirection, this->units[unitID].siegeTargetPlayerID,
                        _maxTargetDistance, _isFireBallista);
                }
                if (DAT_PathFindingState.ALG_TargetTile == 0) {
                    ++this->units[unitID].attackFacingDirection;
                    if (this->units[unitID].attackFacingDirection >= SHAR_FAILED_SEARCHES_BEFORE_MOVING
                        && (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                            || this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA)
                        && (this->units[unitID].aiUnitBehaviourType == 21
                            || DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY
                            || this->units[unitID].unknownSiegeTentRelated02 == 3)) {
                        // the fire ballista's USFB_REPOSITIONING has the same value
                        this->units[unitID].state.catapult = OpenSHC::Map::Units::States::USCP_REPOSITIONING;
                        this->units[unitID].destinationNeeded
                            = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_NEEDED;
                    }
                } else {
                    this->units[unitID].facingDirection += this->units[unitID].attackFacingDirection;
                    this->units[unitID].attackFacingDirection = 0;
                    this->units[unitID].facingDirection &= 7;
                    this->units[unitID].shootTargetedUnit = 0;
                    this->units[unitID].facingDirectionMapOrientationCorrected
                        = this->units[unitID].facingDirection - DAT_TileMapState.mapOrientation;
                    if (this->units[unitID].facingDirectionMapOrientationCorrected < 0) {
                        this->units[unitID].facingDirectionMapOrientationCorrected += 8;
                    }
                }
                _shootAtMicroX = DAT_PathFindingState.ALG_TargetX * 8;
                _shootAtMicroY = DAT_PathFindingState.ALG_TargetY * 8;
                _shootAtZ = DAT_TileMapState.HeightLayer[DAT_PathFindingState.ALG_TargetTile] - SHAR_AIM_BELOW_TILE;
                this->units[unitID].targetSearchCooldown = DAT_PathFindingState.ALG_TargetTile;
                if (DAT_PathFindingState.ALG_TargetTile == 0) {
                    this->units[unitID].targetSearchCooldown = SHAR_SEARCH_PAUSE;
                    return FALSE;
                }
            }
            this->setRandomShootLocation(unitID, _shootAtMicroX, _shootAtMicroY, _shootAtZ);
            return TRUE;
        }

    }
}
}
