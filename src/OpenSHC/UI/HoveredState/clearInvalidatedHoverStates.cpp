#include "../HoveredState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/HoveredStateElement.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Game::GameMode;
    using OpenSHC::Map::MappersEnum;
    using OpenSHC::UI::HoveredStateElement;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501460
    // FUNCTION: STRONGHOLDCRUSADER 0x005010E0
    void HoveredState::clearInvalidatedHoverStates()
    {
        if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
            return;
        }
        for (int i = 0; i < 20; ++i) {
            // a signed compare, though mapTimeInTicks is a uint
            if (this->elements[i].type != OpenSHC::Map::M_MAPPER_NULL
                && (int)DAT_GameCore.mapTimeInTicks >= this->elements[i].time) {
                this->elements[i].type = OpenSHC::Map::M_MAPPER_NULL;
            }
        }
    }

}
}
