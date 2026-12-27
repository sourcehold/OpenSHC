#include "../WallAndPitchState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/WallAndPitchStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::Resources::ResourceType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501260
    // FUNCTION: STRONGHOLDCRUSADER 0x00500EE0
    void WallAndPitchState::destroyPitch(int playerID, int count, int amount, int param_4)
    {
        DAT_BuildingsState.processResourceGain(playerID, OpenSHC::Game::Resources::RT_PITCH, amount / PDRF_DIVISOR);
        for (int i = 0; i < count; i++) {
            DAT_TileMapState.destroyPitchDitch(this->receivedWallPlacementInfoArray[i].tile_OR_pitchID);
        }
        DAT_MinimapViewState.triggerMinimapRedraw(1);
    }

}
}
