#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADER 0x004E2630
    void ViewportRenderState::renderAssassinClimbingOverlay(int unitID)
    {
        short const assassinHeightDifference = DAT_UnitsState.units[unitID].assassinHeightDifference;
        if (assassinHeightDifference <= 0) {
            return;
        }
        int const imageID = DAT_UnitsState.units[unitID].imageIDUnk;
        if (imageID <= 0) {
            return;
        }

        // one call per direction, as in the original: a combined condition does not match
        short const facingDirection = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected;
        if (DAT_UnitsState.units[unitID].assassinClimbingUpUnk_OR_previousFacingDirection == 0) {
            if (facingDirection == 4) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 2) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 3) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 1) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 5) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            }
        } else {
            if (facingDirection == 0) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 6) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 7) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 1) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            } else if (facingDirection == 5) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].gmIDUnk, imageID,
                    DAT_UnitsState.units[unitID].field_0x41c,
                    DAT_UnitsState.units[unitID].field_0x420 - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].field_0x41a);
            }
        }
    }

}
}
