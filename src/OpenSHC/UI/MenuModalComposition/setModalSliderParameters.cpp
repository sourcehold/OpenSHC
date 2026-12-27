#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/Globals/MenuModal_UnusedWinCondition.hpp"
#include "OpenSHC/Globals/Menu_OverlaySlider.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AAAA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004AA930
    void MenuModalComposition::setModalSliderParameters(int textGroup, int textIndex, dword itemCount,
        dword sliderValue, int* destination, NoArgCallback* sliderCallbackFunction)
    {
        this->textGroup = textGroup;
        this->textIndex = textIndex;
        this->optionCount = itemCount;
        this->sliderValue = sliderValue;
        this->destination = destination;
        Menu_OverlaySlider.one = 1;
        this->sliderCallbackFunction = sliderCallbackFunction;
        MenuModal_UnusedWinCondition.height = itemCount * 25;
    }

}
}
