#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A6100
        // FUNCTION: STRONGHOLDCRUSADER 0x004A5F90
        void PathFindingState::updatePathLinkagesInAllEightDirections(int y, int tile)
        {
            BOOLEnum _someLinkageResult = FALSE;
            this->computePathLinkageAtTile(y, tile);
            for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                int _nextTile = DAT_TileMapState.directionTranslationMatrix[y][_direction] + tile;
                int _nextY = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset + y;
                BOOLEnum _tileIsKeepUnk = this->computePathLinkageAtTile(_nextY, _nextTile);
                if (_tileIsKeepUnk) {
                    _someLinkageResult = TRUE;
                }
            }

            if (_someLinkageResult) {
                DAT_BuildingsState.gatePathLinkageUpdatePending = 1;
            }
        }

    }
}
}
