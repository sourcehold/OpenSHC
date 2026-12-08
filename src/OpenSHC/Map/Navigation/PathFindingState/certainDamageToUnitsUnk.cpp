#include "../PathFindingState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::DE::SHCDE::FX_DEATH_ARROW;
        using OpenSHC::DE::SHCDE::FX_SPLAT;
        using OpenSHC::Map::Entities::ET_ARROW_AND_DEFAULT;
        using OpenSHC::Map::Entities::ET_CATAPULT;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::Units::UT_LORD;
        using OpenSHC::Map::Units::States::US_DEATH_01;
        using OpenSHC::Map::Units::States::US_STONE_DEATH_01;

        using OpenSHC::Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A3B20
        BOOLEnum PathFindingState::certainDamageToUnitsUnk(
            int tile, int maxDistance, int playerID, int damage, undefined4 isArrowVolley)
        {
            this->searchGeneration++;
            this->calculations++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            uint const _startY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            int const _startX = tile - DAT_ViewportRenderState::instance.translationMatrix[_startY].addXgetTile;
            // projectiles come in from the right, unless that side is off the map
            int _side = 1;
            uint const _sideX = _startX + 100;
            if (_sideX > MC_MAP_XY_LIMIT_INCLUSIVE || _startY > MC_MAP_XY_LIMIT_INCLUSIVE
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_startY * MC_MAP_XY_LIMIT + _sideX]
                    == 0) {
                _side = -1;
            }
            this->searchQueue.yQueue[0] = (short)_startY;
            this->searchQueue.tilesQueue[0] = tile;
            this->searchQueue.xQueue[0] = (short)_startX;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            DAT_TileMapState::instance.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            EntityType _projectileType = ET_ARROW_AND_DEFAULT;
            // isArrowVolley is a bool in the original: callers push 1 or 0 and only its low byte is read
            if ((char)isArrowVolley == 0) {
                _projectileType = ET_CATAPULT;
            }
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                // the visited tile reuses the parameter: the original keeps it in that stack slot
                tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((uint)tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return FALSE;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return FALSE;
                }
                if (this->searchQueue.currentDistance > maxDistance) {
                    return FALSE;
                }
                int _unitID = DAT_TileMapState::instance.UnitLayer[tile];
                while (_unitID != 0) {
                    if (playerID != 0
                        && DAT_GameState::instance.mapAndTime.playerTeams[DAT_UnitsState::instance.units[_unitID].owner]
                            != DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                        && DAT_UnitsState::instance.units[_unitID].unitType != UT_LORD) {
                        DAT_UnitsState::instance.units[_unitID].health -= damage;
                        if (DAT_UnitsState::instance.units[_unitID].health <= 0
                            && DAT_UnitsState::instance.units[_unitID].dying == 0) {
                            DAT_UnitsState::instance.units[_unitID].health = 0;
                            DAT_UnitsState::instance.units[_unitID].dying = 1;
                            DAT_UnitsState::instance.units[_unitID].animationCycleNumber = 0;
                            if ((char)isArrowVolley != 0) {
                                DAT_UnitsState::instance.units[_unitID].state.generic = US_DEATH_01;
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                    DAT_SFXState::ptr)(DAT_UnitsState::instance.units[_unitID].x,
                                    DAT_UnitsState::instance.units[_unitID].y, FX_DEATH_ARROW);
                            } else {
                                DAT_UnitsState::instance.units[_unitID].state.generic = US_STONE_DEATH_01;
                                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation,
                                    DAT_SFXState::ptr)(DAT_UnitsState::instance.units[_unitID].x,
                                    DAT_UnitsState::instance.units[_unitID].y, FX_SPLAT);
                            }
                            DAT_UnitsState::instance.units[_unitID].tunnelerFinishedDigging = 1;
                        }
                        int _healthPercentage;
                        if (DAT_UnitsState::instance.units[_unitID].maxHealth == 0) {
                            _healthPercentage = 100;
                        } else {
                            _healthPercentage = DAT_UnitsState::instance.units[_unitID].health * 100
                                / DAT_UnitsState::instance.units[_unitID].maxHealth;
                        }
                        DAT_UnitsState::instance.units[_unitID].healthPercentage = _healthPercentage;
                        DAT_UnitsState::instance.units[_unitID].healthbar
                            = DAT_UnitsState::instance.units[_unitID].healthPercentage / 10;
                    }
                    _unitID = DAT_UnitsState::instance.units[_unitID].nextUnitOnTheSameTile;
                }
                // every other tile also gets a projectile for show
                int const _random = SEC_RNG::instance.currentNumber2;
                MACRO_CALL_MEMBER(OpenSHC::Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                if ((_random & 1) == 0) {
                    int const _randomY = SEC_RNG::instance.currentNumber2;
                    MACRO_CALL_MEMBER(OpenSHC::Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
                    MACRO_CALL_MEMBER(
                        OpenSHC::Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(0,
                        playerID, 0, ((_random >> 4) % 50 + 50) * _side + _x * 8, _y * 8 + _randomY % 50 - 25,
                        DAT_TileMapState::instance.HeightLayer[tile] + _random % 1000 + 500, _x * 8 + 4, _y * 8 + 4,
                        DAT_TileMapState::instance.HeightLayer[tile], _projectileType, 0);
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[_next] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                        continue;
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_next] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                        + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
                    this->searchQueue.writeIndex++;
                    if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return FALSE;
        }

    }
}
}
