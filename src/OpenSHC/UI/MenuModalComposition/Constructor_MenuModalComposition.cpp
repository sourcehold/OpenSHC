#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/UI/Enums/MenuModalType.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004A9E60
    MenuModalComposition::MenuModalComposition(int slot)
    {
        this->slot = slot;
        this->activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    MenuModalComposition::~MenuModalComposition() {}

}
}
