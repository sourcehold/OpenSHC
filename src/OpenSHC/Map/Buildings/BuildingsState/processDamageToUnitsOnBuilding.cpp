#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004106E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004106D0
        void BuildingsState::processDamageToUnitsOnBuilding(int buildingID, int damagePercentage)
        {
            int i = 0;
            int const size = this->buildings[buildingID].widthOrHeight;
            int const x = this->buildings[buildingID].x;
            int const y = this->buildings[buildingID].y;
            do {
                DAT_TileMapState.getBuildingSizeIndexMappingData(i, size);
                for (int unitID
                    = DAT_TileMapState
                        .UnitLayer[DAT_ViewportRenderState.translationMatrix[y + DAT_TileMapState.buildingY].addXgetTile
                            + DAT_TileMapState.buildingX + x];
                    unitID != 0; unitID = DAT_UnitsState.units[unitID].nextUnitOnTheSameTile) {
                    int const maxHealth = DAT_UnitsState.units[unitID].maxHealth;
                    DAT_UnitsState.units[unitID].health += maxHealth * damagePercentage / -100;
                    if (DAT_UnitsState.units[unitID].health <= 0) {
                        DAT_UnitsState.units[unitID].health = 0;
                        DAT_UnitsState.units[unitID].dying = 1;
                        DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                        DAT_UnitsState.units[unitID].state.generic = Units::States::US_STONE_DEATH_01;
                    }
                    int healthPercentage;
                    if (maxHealth == 0) {
                        healthPercentage = 100;
                    } else {
                        healthPercentage = DAT_UnitsState.units[unitID].health * 100 / maxHealth;
                    }
                    DAT_UnitsState.units[unitID].healthPercentage = healthPercentage;
                    DAT_UnitsState.units[unitID].healthbar = (short)healthPercentage / 10;
                }
                ++i;
            } while (i < DAT_TileMapState.constructionTileCount);
        }

    }
}
}
