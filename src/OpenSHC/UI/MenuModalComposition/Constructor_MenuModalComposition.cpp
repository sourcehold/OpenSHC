#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/UI/Enums/MenuModalType.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A9FD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004A9E60
    MenuModalComposition::MenuModalComposition(int slot)
    {
        this->slot = slot;
        this->activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
    }

}
}
