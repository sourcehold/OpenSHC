#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Entities/EntityStateConstants.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004016E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004016E0
        int EntityState::findNearestDiseaseCloudForHealer(int unitID)
        {
            int nearestCloudID = 0;
            int nearestDistance = 10000;
            int const unitArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
            for (int entityID = 1; entityID < this->maxEntityCount; entityID++) {
                if (this->entityArray[entityID].logicalState != OpenSHC::Map::Entities::Enums::ELS_ACTIVE
                    || this->entityArray[entityID].entityType != OpenSHC::Map::Entities::ET_COW_POISON_CLOUD
                    || this->entityArray[entityID].animationFrame > 1000
                    || this->entityArray[entityID].nearbyClaimedCloudID != 0) {
                    continue;
                }
                short claimingHealerID = this->entityArray[entityID].unitID_healer;
                if (claimingHealerID != 0) {
                    if (this->entityArray[entityID].unitUID == DAT_UnitsState.units[claimingHealerID].uid
                        && (DAT_UnitsState.units[claimingHealerID].state.healer
                                == OpenSHC::Map::Units::States::USHL_GOING_TO_PLAGUE_CLOUD
                            || DAT_UnitsState.units[claimingHealerID].state.healer
                                == OpenSHC::Map::Units::States::USHL_CURING_PLAGUE)) {
                        continue;
                    }
                    this->entityArray[entityID].unitID_healer = 0;
                }
                int const cloudArea = DAT_TileMapState.PathConnectionLayer[this->entityArray[entityID].tile];
                if (cloudArea != unitArea
                    && DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                           DAT_UnitsState.units[unitID].owner, unitArea, cloudArea, 0)
                        == 0) {
                    continue;
                }
                if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
                    int const workplaceID = DAT_UnitsState.units[unitID].workplaceBuildingID_1;
                    if (workplaceID != 0) {
                        DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                            DAT_BuildingsState.buildings[workplaceID].x, DAT_BuildingsState.buildings[workplaceID].y,
                            this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition);
                        if (DAT_DirectionAlgorithmState.distanceHigh > PCCU_HEALER_RANGE_FROM_WORKPLACE) {
                            continue;
                        }
                    }
                }
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[unitID].x,
                    DAT_UnitsState.units[unitID].y, this->entityArray[entityID].xPosition,
                    this->entityArray[entityID].yPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh < nearestDistance) {
                    nearestCloudID = entityID;
                    nearestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                }
            }
            return nearestCloudID;
        }

    }
}
}
