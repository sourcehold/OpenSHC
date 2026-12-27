#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnknownStopwatch.hpp"

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        using OpenSHC::Text::TextAlignment;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AFBC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AFA50
        void RenderAIAttackRecomputeTimeDisplayElement(int posX, int posY, DWORD elementState)
        {
            DAT_TextManagerObject.renderNumberWithShadow(DAT_UnknownStopwatch.duration_0x0, posX, posY + 5,
                OpenSHC::Text::TTA_RIGHT, Rendering::Colors::COL_0080FF, 0, 15, FALSE, 0);
        }

    }
}
}
