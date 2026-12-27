#include "../TileMapState.func.hpp"

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00409310
    // FUNCTION: STRONGHOLDCRUSADER 0x00409300
    BOOLEnum TileMapState::processDamageToBuildingWithoutUnit(int targetedTile, uint targetedTileX, uint targetedTileY,
        int damage, int param_5, int playerID, BOOLEnum aiBuildDelayRelated)
    {
        return this->processDamageToBuilding(
            targetedTile, targetedTileX, targetedTileY, damage, param_5, playerID, aiBuildDelayRelated, 0);
    }

}
}
