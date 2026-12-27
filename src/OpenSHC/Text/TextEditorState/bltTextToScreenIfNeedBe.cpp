#include "../TextEditorState.func.hpp"

#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D890
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D690
    void TextEditorState::bltTextToScreenIfNeedBe()
    {
        if (!DAT_TextEditorState.isMapBltPending) {
            return;
        }
        if (this->savedMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING
            || this->savedMenuViewType == UI::Enums::MVT_BUILD_MENU
            || this->savedMenuViewType == UI::Enums::MVT_BUILDING_AND_STATUS_MENU) {
            DAT_WindowAndDirectDraw.bltMapGameSurfaceToScreenMenuSurfaceComplete();
        }
        DAT_TextEditorState.isMapBltPending = FALSE;
    }

}
}
