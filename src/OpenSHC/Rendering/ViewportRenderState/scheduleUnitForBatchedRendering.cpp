#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Rendering/Enums/ViewportConstants.hpp"

#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E2A60
    // FUNCTION: STRONGHOLDCRUSADER 0x004E26D0
    void ViewportRenderState::scheduleUnitForBatchedRendering(
        int unitIDOrStatus, int drawX, int drawY, int imageID, int blendStrength, int gmID, int batchesEarlier)
    {
        int batch;
        if (batchesEarlier == 1) {
            batch = this->unitBatchedRenderCounterUntil6 + 4;
            if (Enums::VC_UNIT_BATCH_COUNT < batch) {
                batch -= Enums::VC_UNIT_BATCH_COUNT;
            }
        } else if (batchesEarlier == 2) {
            batch = this->unitBatchedRenderCounterUntil6 + 3;
            if (Enums::VC_UNIT_BATCH_COUNT < batch) {
                batch -= Enums::VC_UNIT_BATCH_COUNT;
            }
        } else {
            batch = this->unitBatchedRenderCounterUntil6;
        }

        switch (batch) {
        case 1:
            if (this->unitBatch1Count < countof(this->unitBatch1)) {
                this->unitBatch1[this->unitBatch1Count].unitIDOrStatus = unitIDOrStatus;
                this->unitBatch1[this->unitBatch1Count].ownerColor = DAT_RenderedUnitOwner;
                this->unitBatch1[this->unitBatch1Count].spriteID = DAT_CurrentlyRenderedSpriteID;
                this->unitBatch1[this->unitBatch1Count].drawX = drawX;
                this->unitBatch1[this->unitBatch1Count].drawY = drawY;
                this->unitBatch1[this->unitBatch1Count].imageID = imageID;
                this->unitBatch1[this->unitBatch1Count].blendStrength = blendStrength;
                this->unitBatch1[this->unitBatch1Count].gmID = gmID;
                this->unitBatch1Count++;
            }
            break;
        case 2:
            if (this->unitBatch2Count < countof(this->unitBatch2)) {
                this->unitBatch2[this->unitBatch2Count].unitIDOrStatus = unitIDOrStatus;
                this->unitBatch2[this->unitBatch2Count].ownerColor = DAT_RenderedUnitOwner;
                this->unitBatch2[this->unitBatch2Count].spriteID = DAT_CurrentlyRenderedSpriteID;
                this->unitBatch2[this->unitBatch2Count].drawX = drawX;
                this->unitBatch2[this->unitBatch2Count].drawY = drawY;
                this->unitBatch2[this->unitBatch2Count].imageID = imageID;
                this->unitBatch2[this->unitBatch2Count].blendStrength = blendStrength;
                this->unitBatch2[this->unitBatch2Count].gmID = gmID;
                this->unitBatch2Count++;
            }
            break;
        case 3:
            if (this->unitBatch3Count < countof(this->unitBatch3)) {
                this->unitBatch3[this->unitBatch3Count].unitIDOrStatus = unitIDOrStatus;
                this->unitBatch3[this->unitBatch3Count].ownerColor = DAT_RenderedUnitOwner;
                this->unitBatch3[this->unitBatch3Count].spriteID = DAT_CurrentlyRenderedSpriteID;
                this->unitBatch3[this->unitBatch3Count].drawX = drawX;
                this->unitBatch3[this->unitBatch3Count].drawY = drawY;
                this->unitBatch3[this->unitBatch3Count].imageID = imageID;
                this->unitBatch3[this->unitBatch3Count].blendStrength = blendStrength;
                this->unitBatch3[this->unitBatch3Count].gmID = gmID;
                this->unitBatch3Count++;
            }
            break;
        case 4:
            if (this->unitBatch4Count < countof(this->unitBatch4)) {
                this->unitBatch4[this->unitBatch4Count].unitIDOrStatus = unitIDOrStatus;
                this->unitBatch4[this->unitBatch4Count].ownerColor = DAT_RenderedUnitOwner;
                this->unitBatch4[this->unitBatch4Count].spriteID = DAT_CurrentlyRenderedSpriteID;
                this->unitBatch4[this->unitBatch4Count].drawX = drawX;
                this->unitBatch4[this->unitBatch4Count].drawY = drawY;
                this->unitBatch4[this->unitBatch4Count].imageID = imageID;
                this->unitBatch4[this->unitBatch4Count].blendStrength = blendStrength;
                this->unitBatch4[this->unitBatch4Count].gmID = gmID;
                this->unitBatch4Count++;
            }
            break;
        case 5:
            if (this->unitBatch5Count < countof(this->unitBatch5)) {
                this->unitBatch5[this->unitBatch5Count].unitIDOrStatus = unitIDOrStatus;
                this->unitBatch5[this->unitBatch5Count].ownerColor = DAT_RenderedUnitOwner;
                this->unitBatch5[this->unitBatch5Count].spriteID = DAT_CurrentlyRenderedSpriteID;
                this->unitBatch5[this->unitBatch5Count].drawX = drawX;
                this->unitBatch5[this->unitBatch5Count].drawY = drawY;
                this->unitBatch5[this->unitBatch5Count].imageID = imageID;
                this->unitBatch5[this->unitBatch5Count].blendStrength = blendStrength;
                this->unitBatch5[this->unitBatch5Count].gmID = gmID;
                this->unitBatch5Count++;
            }
            break;
        }
    }

}
}
