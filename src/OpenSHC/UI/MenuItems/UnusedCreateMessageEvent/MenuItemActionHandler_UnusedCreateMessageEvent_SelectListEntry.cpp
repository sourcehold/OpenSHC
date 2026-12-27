#include "../UnusedCreateMessageEvent.func.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BA720
        // FUNCTION: STRONGHOLDCRUSADER 0x004BA560
        void UnusedCreateMessageEvent::MenuItemActionHandler_UnusedCreateMessageEvent_SelectListEntry(int index)
        {
            if (DAT_MapPropertiesState.offset + index >= (int)DAT_MapPropertiesState.total) {
                return;
            }
            DAT_MapPropertiesState.indexStored = index;
            if (index == -1) {
                return;
            }
            DAT_MapPropertiesState.value
                = DAT_MapPropertiesState.unknownArray_01[DAT_MapPropertiesState.offset + index];
            if (!DAT_MapPropertiesState.flag) {
                DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].data.scenario.actionData
                    = DAT_MapPropertiesState.value;
                return;
            }
            DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].data.message.messageID
                = DAT_MapPropertiesState.value;
        }

    }
}
}
