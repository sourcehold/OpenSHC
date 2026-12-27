#include "../Entities.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00407170
    // FUNCTION: STRONGHOLDCRUSADER 0x00407160
    void Entities::SetPlaceOnFire(int playerID, int x, int y, int height, int param_5)
    {
        OpenSHC::Map::Entities::AFireSpreadFunction(playerID, x, y, height, param_5, 0);
    }

}
}
