#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Rendering/Enums/ViewportConstants.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E5F10
    // FUNCTION: STRONGHOLDCRUSADER 0x004E5B80
    void ViewportRenderState::assignRandomTiles()
    {
        for (int i = 0; i < countof(this->landscapeAnimationRandomTileArray); ++i) {
            if (this->landscapeAnimationRandomTileArray[i] == 0) {
                int randomTile = (OpenSHC::OS::_rand() << 15 | OpenSHC::OS::_rand()) % Map::MC_MAP_TILES_COUNT;
                if ((DAT_TileMapState.LogicLayer[randomTile] & Map::LogicHelpers::L_SEA)
                    && !(DAT_TileMapState.MiscDisplayLayer[randomTile] & Map::LogicHelpers::MD_SEA_EDGES)
                    && !(DAT_TileMapState.Logic2Layer[randomTile] & Map::LogicHelpers::L2_PLATEAU_HIGH)) {
                    this->landscapeAnimationRandomTileArray[i] = randomTile;
                    this->landscapeSeaWhiteCapsAnimationFrames[i] = 0;
                }
            } else if (Enums::VC_SEA_WHITE_CAP_FRAME_COUNT <= this->landscapeSeaWhiteCapsAnimationFrames[i]) {
                this->landscapeAnimationRandomTileArray[i] = 0;
            }
        }
    }

}
}
