#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401060
    // FUNCTION: STRONGHOLDCRUSADER 0x00401060
    HEADER_INLINE void TileMapState::processEntityDamageToBuildingCollateralWithoutUnit(
        int tile, uint x_2, uint y_2, int damage, int playerID, undefined4 unused)
    {
        this->processEntityDamageToBuildingCollateral(tile, x_2, y_2, damage, playerID, unused, 0);
    }

}
}
