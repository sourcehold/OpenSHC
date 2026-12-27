#include "../MouseState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004687E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004685C0
    void MouseState::renderPreviewAtMouseLocation()
    {
        int orientationVariant = 0;
        if (!this->previewEnabled || !this->rightClickState || !DAT_ViewportRenderState.viewportState.isMouseInViewport
            || (DAT_GameCore.currentMenuViewType != UI::Enums::MVT_BUILD_MENU
                && DAT_GameCore.currentMenuViewType != UI::Enums::MVT_MAP_EDITOR_LANDSCAPING)) {
            return;
        }

        if (DAT_TileMapState.mapOrientation == 0) {
            orientationVariant = 0;
        } else if (DAT_TileMapState.mapOrientation == 2) {
            orientationVariant = 3;
        } else if (DAT_TileMapState.mapOrientation == 4) {
            orientationVariant = 2;
        } else if (DAT_TileMapState.mapOrientation == 6) {
            orientationVariant = 1;
        }

        if (!this->isRotateGestureDisabled) {
            int imageIndex = GMFirstPictureIndex[16] + 37 + orientationVariant;
            DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_FLOATS, 38 + orientationVariant,
                (this->rightDragOriginX - DAT_GMImageHeaders.imh[imageIndex].width / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetX,
                (this->rightDragOriginY - DAT_GMImageHeaders.imh[imageIndex].height / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetY - 50);
        }

        if (!this->isLowerViewGestureDisabled) {
            int iconVariant = this->rightDragAction == 1;

            int imageIndex = GMFirstPictureIndex[16] + 35 + iconVariant;
            DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_FLOATS, 36 + iconVariant,
                (this->rightDragOriginX - DAT_GMImageHeaders.imh[imageIndex].width / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetX,
                (this->rightDragOriginY - DAT_GMImageHeaders.imh[imageIndex].height / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetY + 50);
        }

        if (!this->isZoomGestureDisabled) {
            int iconVariant = !DAT_ViewportRenderState.viewportState.isZoomedOut;
            if (this->activeRightDragGesture == 3) {
                iconVariant += 2;
            }

            int imageIndex = GMFirstPictureIndex[16] + 45 + iconVariant;
            DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_FLOATS, 46 + iconVariant,
                (this->rightDragOriginX - DAT_GMImageHeaders.imh[imageIndex].width / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetX + 80,
                (this->rightDragOriginY - DAT_GMImageHeaders.imh[imageIndex].height / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetY);
        }

        if (!this->isFlatViewGestureDisabled) {
            int iconVariant = !!DAT_TileMapState.flatViewToggleValue1;
            if (this->activeRightDragGesture == 4) {
                iconVariant += 2;
            }

            int imageIndex = GMFirstPictureIndex[16] + 124 + iconVariant;
            DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_FLOATS, 125 + iconVariant,
                (this->rightDragOriginX - DAT_GMImageHeaders.imh[imageIndex].width / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetX - 80,
                (this->rightDragOriginY - DAT_GMImageHeaders.imh[imageIndex].height / 2)
                    + DAT_ViewportRenderState.viewportState.currentCameraOffsetY);
        }
    }

}
}
