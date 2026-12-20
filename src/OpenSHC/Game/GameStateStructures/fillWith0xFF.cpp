#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459E10
    // FUNCTION: STRONGHOLDCRUSADER 0x00459BE0
    void GameStateStructures::fillWith0xFF()
    {
        for (int hotkeyID = 0; hotkeyID < 10; ++hotkeyID) {
            for (int i = 0; i < OPENSHC_MAX_UNITS; ++i) {
                this->hotkeyTribes[hotkeyID].units[i].id = -1;
                this->hotkeyTribes[hotkeyID].units[i].uid = -1;
            }
        }
    }

}
}
