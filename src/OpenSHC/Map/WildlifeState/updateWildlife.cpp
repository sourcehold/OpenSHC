#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/WildlifeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    using Game::GameMode;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052E350
    // FUNCTION: STRONGHOLDCRUSADER 0x0052DF30
    void WildlifeState::updateWildlife()
    {
        if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
            return;
        }
        for (int y = 0; y < 40; y++) {
            for (int x = 0; x < 40; x++) {
                this->grid[x][y].dangerProximity = 0;
                this->grid[x][y].farmFieldProximity = 0;
                this->grid[x][y].castleCoreLevel = 0;
                this->grid[x][y].castleExtent = 0;
                this->grid[x][y].averageHeight /= 100;
                if (this->grid[x][y].campgroundAreaTiles) {
                    if (this->grid[x][y].keeps) {
                        this->grid[x][y].castleCoreLevel = 1;
                    }
                    if (this->grid[x][y].castlebuildings) {
                        this->grid[x][y].castleCoreLevel++;
                    }
                }
            }
        }
        for (int y = 0; y < 40; y++) {
            for (int x = 0; x < 40; x++) {
                if (this->grid[x][y].unstalkedUnitCount) {
                    this->floodFillField13FromCell(x, y, WLDG_UNIT_STRENGTH);
                } else if (this->grid[x][y].buildingTiles) {
                    this->floodFillField13FromCell(x, y, WLDG_BUILDING_STRENGTH);
                } else if (this->grid[x][y].lionCount) {
                    this->floodFillField13FromCell(x, y, WLDG_LION_STRENGTH);
                }
                if (this->grid[x][y].farmFieldTiles) {
                    this->floodFillField20FromCell(x, y, WLDG_FARM_FIELD_STRENGTH);
                }
            }
        }
    }

}
}
