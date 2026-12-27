#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005264C0
        // FUNCTION: STRONGHOLDCRUSADER 0x005260B0
        BOOLEnum TribesState::trySpawnAdditionalWildlifeForTribe(
            int tribeID, int spawnIntervalTicks, int maxUnitsOfType, int unitType)
        {
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                return FALSE;
            }
            if (tribeID <= 0) {
                return FALSE;
            }
            // A scare tick counter (0..800), not a flag: the original tests it for non-zero (> 0 loses the match)
            if (this->tribes[tribeID].predatorNearby != 0) {
                return FALSE;
            }
            if (DAT_GameCore.missionNumber1to20 == 38 && unitType == Map::Units::UT_CAMELSHBEAR) {
                return FALSE;
            }
            int const _targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int _unitID = _targetUnitID;
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                _unitID = this->getNonDyingUnit(tribeID);
                if (!_unitID) {
                    _unitID = _targetUnitID;
                }
            }
            int const _spawnRoll = SEC_RNG.currentNumber2 & 127;
            int const _spawnX = DAT_UnitsState.units[_unitID].x;
            int const _spawnY = DAT_UnitsState.units[_unitID].y;
            int const _spawnHeight = DAT_UnitsState.units[_unitID].terrainOrClimbHeight;
            ++this->tribes[tribeID].camelSpawnTimer;
            if (this->tribes[tribeID].camelSpawnTimer < spawnIntervalTicks) {
                return FALSE;
            }
            this->tribes[tribeID].camelSpawnTimer = 0;
            if (_spawnRoll < HGR_CAMEL) {
                return FALSE;
            }
            _unitID = DAT_UnitsState.countLivingNondyingUnitsForPlayer(unitType);
            if (_unitID >= maxUnitsOfType) {
                return FALSE;
            }
            if (unitType == Map::Units::UT_CAMELSHBEAR) {
                this->createAnimal(Map::M_MAPPER_CAMEL, _spawnX, _spawnY, _spawnHeight);
            }
            return TRUE;
        }

    }
}
}
