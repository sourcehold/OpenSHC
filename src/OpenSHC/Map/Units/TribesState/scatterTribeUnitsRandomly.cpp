#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523CA0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523920
        BOOLEnum TribesState::scatterTribeUnitsRandomly(int tribeID)
        {
            if (tribeID == 0) {
                return FALSE;
            }
            int const _targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int unitSelectionIndex = 0;
            int _searchQueueIndex = SCTA_FIRST_QUEUE_INDEX;
            DAT_PathFindingState.findLinkageBasedPathThroughFreeTiles(
                DAT_UnitsState.units[_targetUnitID].x, DAT_UnitsState.units[_targetUnitID].y, -1, -1, 5000, 0);
            int const _queueTileCount = DAT_PathFindingState.getComputationalTileIndex();
            int _size = this->tribes[tribeID].size;
            if (_queueTileCount < _size * SCTA_TILES_PER_UNIT + SCTA_EXTRA_TILES) {
                return FALSE;
            }
            while (unitSelectionIndex < this->tribes[tribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                unitSelectionIndex++;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[unitID].dying) {
                    _searchQueueIndex += 1 + (DAT_UnitsState.units[unitID].fixedRng & 15);
                    int const _targetTile = DAT_PathFindingState.getTileInSearchQueue(_searchQueueIndex);
                    int const _targetTileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_targetTile];
                    int const _rowStartTile = DAT_ViewportRenderState.translationMatrix[_targetTileY].addXgetTile;
                    DAT_UnitsState.units[unitID].targetY = _targetTileY;
                    DAT_UnitsState.units[unitID].targetX = _targetTile - _rowStartTile;
                    DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_WAIT_TO_SCATTER;
                }
            }
            return TRUE;
        }

    }
}
}
