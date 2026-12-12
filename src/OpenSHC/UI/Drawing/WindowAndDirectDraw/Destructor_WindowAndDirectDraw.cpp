#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0046F730
        void WindowAndDirectDraw::Destructor_WindowAndDirectDraw()
        {
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::releaseSurfacesAndDirectDraw, this)(TRUE);
            this->drawingReady_0x0 = FALSE;
        }

    }
}
}
