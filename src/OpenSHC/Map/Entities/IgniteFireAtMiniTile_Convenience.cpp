#include "../Entities.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00407140
    // FUNCTION: STRONGHOLDCRUSADER 0x00407130
    uint Entities::IgniteFireAtMiniTile_Convenience(
        int playerID, int miniTileX, int miniTileY, int tileHeightMin8, int two)
    {
        return OpenSHC::Map::Entities::IgniteFireAtMiniTile(playerID, miniTileX, miniTileY, tileHeightMin8, two, 0);
    }

}
}
