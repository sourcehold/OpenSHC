#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADER 0x004E2630
    void ViewportRenderState::renderAssassinClimbingOverlay(int unitID)
    {
        short const assassinHeightDifference = DAT_UnitsState::instance.units[unitID].assassinHeightDifference;
        if (assassinHeightDifference <= 0) {
            return;
        }
        int const imageID = DAT_UnitsState::instance.units[unitID].imageIDUnk;
        if (imageID <= 0) {
            return;
        }

        // one call per direction, as in the original: a combined condition does not match
        short const facingDirection = DAT_UnitsState::instance.units[unitID].facingDirectionMapOrientationCorrected;
        if (DAT_UnitsState::instance.units[unitID].assassinClimbingUpUnk_OR_previousFacingDirection == 0) {
            if (facingDirection == 4) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 2) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 3) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 1) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 5) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            }
        } else {
            if (facingDirection == 0) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 6) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 7) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 1) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            } else if (facingDirection == 5) {
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                    DAT_TextureRenderCoreObject::ptr)
                ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState::instance.units[unitID].field_0x41c,
                    DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState::instance.units[unitID].field_0x41a);
            }
        }
    }

}
}
