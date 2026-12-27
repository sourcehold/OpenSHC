#include "../TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_00df2964.hpp"
#include "OpenSHC/Globals/DAT_00df296c.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/INT_00df2968.hpp"
#include "OpenSHC/Globals/INT_00df2970.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D8C0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D6C0
    void TextEditorState::setDialogFrameRect(int dialogX, int dialogY, int dialogWidth, int dialogHeight)
    {
        this->dialogX = dialogX;
        this->dialogY = dialogY;
        this->dialogWidth = dialogWidth;
        this->dialogHeight = dialogHeight;

        int const contentX = this->dialogX + DAT_00df2964;
        int const contentY = this->dialogY + DAT_00df296c;
        int const contentHeight = this->dialogHeight - INT_00df2970;
        int const contentWidth = this->dialogWidth - INT_00df2968;
        this->dialogContentX = contentX;
        this->dialogContentY = contentY;
        this->dialogContentWidth = contentWidth;
        this->dialogContentHeight = contentHeight;

        this->helpContentScrollX = DAT_ViewportRenderState.viewportState.currentCameraOffsetX;
        this->helpContentScrollY = DAT_ViewportRenderState.viewportState.currentCameraOffsetY;
    }

}
}
