#include "../InGameMenu.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x00434340
        void InGameMenu::SetTribesPatrolButtonPressed(BOOLEnum pressed)
        {
            DAT_TribesState::instance.patrolButtonPressed = pressed;
        }

    }
}
}
