#include "../TextEditorState.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D630
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D430
    void TextEditorState::renderHelpImageHotspots()
    {
        for (int i = 0; i < this->imageHotspotCount; ++i) {
            int _gfxIndex = 99 - this->imageHotspotTable[i].imageIndex;
            if ((this->useInGameHelpHandler || this->helpDialogVariant == 1)
                && !DAT_TextureRenderCoreObject.checkIfGfxTgxStartsWithTransparentPixels(_gfxIndex)) {
                int x1 = this->imageHotspotTable[i].xPos + this->dialogContentX - 2;
                int y1 = this->imageHotspotTable[i].yPos - this->helpContentScrollOffsetY + this->dialogContentY - 2;
                int width = DAT_TextureRenderCoreObject.loadedGfxArray[_gfxIndex].width + 3;
                int height = DAT_TextureRenderCoreObject.loadedGfxArray[_gfxIndex].height + 3;
                if (y1 < this->dialogContentY) {
                    height += y1 - this->dialogContentY;
                    y1 = this->dialogContentY;
                }

                if (height + y1 > this->dialogContentY + this->dialogContentHeight) {
                    height = this->dialogContentHeight * 2 - y1;
                }
                int const y2 = y1 + height;
                if (y2 >= this->dialogContentY && y1 < this->dialogContentY + this->dialogContentHeight) {
                    int const x2 = x1 + width;
                    DAT_PencilRenderCore.drawLine(x1, y1, x2, y1, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x1, y1 + 1, x2, y1 + 1, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x1, y2, x2, y2, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x1, y2 - 1, x2, y2 - 1, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x1, y1, x1, y2, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x1 + 1, y1, x1 + 1, y2, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x2, y1, x2, y2, COL_GREYISH_YELLOW.shortValue);
                    DAT_PencilRenderCore.drawLine(x2 - 1, y1, x2 - 1, y2, COL_GREYISH_YELLOW.shortValue);
                }
            }
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(_gfxIndex,
                this->imageHotspotTable[i].xPos + this->dialogContentX,
                this->imageHotspotTable[i].yPos - this->helpContentScrollOffsetY + this->dialogContentY);

            int const boxHeight = DAT_TextureRenderCoreObject.loadedGfxArray[_gfxIndex].height;
            int const boxWidth = DAT_TextureRenderCoreObject.loadedGfxArray[_gfxIndex].width;
            if (DAT_MouseState.isMouseInsideBox(
                    this->imageHotspotTable[i].xPos - this->helpContentScrollX + this->dialogContentX,
                    this->imageHotspotTable[i].yPos - this->helpContentScrollY + this->dialogContentY
                        - this->helpContentScrollOffsetY,
                    boxWidth, boxHeight)) {
                this->currentLinkId = this->imageHotspotTable[i].linkId;
            }
        }
    }

}
}
