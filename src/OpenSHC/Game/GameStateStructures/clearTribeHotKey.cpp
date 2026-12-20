#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459DE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00459BB0
    void GameStateStructures::clearTribeHotKey(int hotkeyID)
    {
        for (int i = 0; i < OPENSHC_MAX_UNITS; ++i) {
            this->hotkeyTribes[hotkeyID].units[i].id = -1;
            this->hotkeyTribes[hotkeyID].units[i].uid = -1;
        }
    }

}
}
