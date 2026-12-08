#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Rendering {

    // The original draws the overlay from one call site per facing direction; the compiler folds the ten calls into
    // one only after register allocation, and by then they have decided which value got which register. One shared
    // call behind a combined condition gives the same instructions with other registers (53.5%). __forceinline,
    // because plain inline is not expanded here.
    static __forceinline void renderAssassinClimbingOverlay_draw(
        int unitID, int imageID, short assassinHeightDifference)
    {
        MACRO_CALL_MEMBER(
            OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending, DAT_TextureRenderCoreObject::ptr)
        ((OpenSHC::IO::Graphics::GmID)DAT_UnitsState::instance.units[unitID].gmIDUnk, imageID,
            DAT_UnitsState::instance.units[unitID].field_0x41c,
            DAT_UnitsState::instance.units[unitID].field_0x420 - assassinHeightDifference,
            DAT_UnitsState::instance.units[unitID].field_0x41a);
    }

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

        short const facingDirection = DAT_UnitsState::instance.units[unitID].facingDirectionMapOrientationCorrected;
        if (DAT_UnitsState::instance.units[unitID].assassinClimbingUpUnk_OR_previousFacingDirection == 0) {
            if (facingDirection == 4) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 2) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 3) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 1) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 5) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            }
        } else {
            if (facingDirection == 0) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 6) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 7) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 1) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            } else if (facingDirection == 5) {
                renderAssassinClimbingOverlay_draw(unitID, imageID, assassinHeightDifference);
            }
        }
    }

}
}
