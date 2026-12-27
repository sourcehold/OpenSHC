#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Game/ScenarioEvents/InGameEventUnionVersion.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/ScenarioEvents/InGameEventUnionVersion.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::ScenarioEvents::InGameEventUnionVersion;
    using OpenSHC::UI::Enums::MenuModalType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BBB60
    // FUNCTION: STRONGHOLDCRUSADER 0x004BB9F0
    void MapPropertiesState::openEventTriggerMenu(undefined4 eventType)
    {
        this->eventType = eventType;
        ((InGameEventUnionVersion*)&DAT_MapPropertiesState.invasionEvent)->resetEvent();
        DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_TRIGGER_EVENT_OR_INVASION);
    }

}
}
