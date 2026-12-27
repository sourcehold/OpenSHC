#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040C600
        // FUNCTION: STRONGHOLDCRUSADER 0x0040C5F0
        void BuildingsState::getBuildingCost(MappersEnum commandBuildingType, int* pStone, int* pGold)
        {
            int const buildingType = this->convertCommandBuildingTypeToBuildingType(commandBuildingType);
            *pStone = this->buildingCosts[buildingType].requiredStone_0x4;
            *pGold = this->buildingCosts[buildingType].requiredGold;
            switch (commandBuildingType) {
            case Map::M_MAPPER_PEOPLE_ARCHERS:
                *pGold = UGP_ARCHER;
                break;
            case Map::M_MAPPER_PEOPLE_SPEARMEN:
                *pGold = UGP_SPEARMAN;
                break;
            case Map::M_MAPPER_PEOPLE_PIKEMEN:
            case Map::M_MAPPER_PEOPLE_MACEMEN:
            case Map::M_MAPPER_PEOPLE_XBOWMEN:
            case Map::M_MAPPER_PEOPLE_TUNNELERS:
                *pGold = UGP_PIKEMAN;
                break;
            case Map::M_MAPPER_PEOPLE_SWORDSMEN:
            case Map::M_MAPPER_PEOPLE_KNIGHTS:
                *pGold = UGP_SWORDSMAN;
                break;
            case Map::M_MAPPER_MOAT:
            case Map::M_MAPPER_PEOPLE_LADDERMEN:
                *pGold = UGP_LADDERMAN;
                break;
            case Map::M_MAPPER_PEOPLE_ENGINEERS:
                *pGold = UGP_ENGINEER;
                break;
            case Map::M_MAPPER_PEOPLE_MONKS:
                *pGold = UGP_MONK;
                break;
            case Map::M_MAPPER_PITCH_DITCH:
                *pGold = PGC_PITCH_DITCH;
                break;
            case Map::M_MAPPER_KILLING_PIT:
            case Map::M_MAPPER_BRAZIER:
                *pGold = PGC_KILLING_PIT;
                break;
            case Map::M_MAPPER_PEOPLE_CATAPULTS:
                *pGold = this->buildingCosts[BT_CATAPULT].requiredGold;
                break;
            case Map::M_MAPPER_PEOPLE_TREBUCHETS:
                *pGold = this->buildingCosts[BT_TREBUCHET].requiredGold;
                break;
            // the tower mangonel's and tower ballista's prices are kept in the cost rows of the tower 1 and 2 ruins
            case Map::M_MAPPER_MANGONEL:
                *pGold = this->buildingCosts[BT_TOWER1_DESTROYED].requiredGold;
                break;
            case Map::M_MAPPER_BALLISTA:
                *pGold = this->buildingCosts[BT_TOWER2_DESTROYED].requiredGold;
                break;
            case Map::M_MAPPER_PEOPLE_PORTABLE_SHIELDS:
                *pGold = this->buildingCosts[BT_SHIELD].requiredGold;
                break;
            case Map::M_MAPPER_PEOPLE_SIEGE_TOWERS:
                // The original reads entry 82 here and entry 83 for battering rams, so one of the two enums
                // probably has these names swapped.
                *pGold = this->buildingCosts[BT_SIEGE_TOWER].requiredGold;
                break;
            case Map::M_MAPPER_PEOPLE_BATTERING_RAMS:
                *pGold = this->buildingCosts[BT_BATTERING_RAM].requiredGold;
                break;
            case Map::M_MAPPER_PEOPLE_ARAB_BALLISTA:
                *pGold = this->buildingCosts[BT_FIREBALLISTA].requiredGold;
                break;
            }
        }

    }
}
}
