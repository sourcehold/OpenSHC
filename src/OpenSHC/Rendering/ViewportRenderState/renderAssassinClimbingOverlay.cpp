#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E29C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004E2630
    void ViewportRenderState::renderAssassinClimbingOverlay(int unitID)
    {
        short const assassinHeightDifference = DAT_UnitsState.units[unitID].assassinHeightDifference;
        if (assassinHeightDifference <= 0) {
            return;
        }
        int const imageID = DAT_UnitsState.units[unitID].overlayImageID;
        if (imageID <= 0) {
            return;
        }

        // one call per direction, as in the original: a combined condition does not match
        short const facingDirection = DAT_UnitsState.units[unitID].facingDirectionMapOrientationCorrected;
        if (DAT_UnitsState.units[unitID].climbingUp_OR_shootFacingDirection == 0) {
            if (facingDirection == 4) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 2) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 3) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 1) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 5) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            }
        } else {
            if (facingDirection == 0) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 6) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 7) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 1) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            } else if (facingDirection == 5) {
                DAT_TextureRenderCoreObject.renderGMWithBlending(
                    (OpenSHC::IO::Graphics::GmID)DAT_UnitsState.units[unitID].overlaySpriteID, imageID,
                    DAT_UnitsState.units[unitID].ropeDrawX,
                    DAT_UnitsState.units[unitID].ropeDrawY - assassinHeightDifference,
                    DAT_UnitsState.units[unitID].ropeBlendStrength);
            }
        }
    }

}
}
