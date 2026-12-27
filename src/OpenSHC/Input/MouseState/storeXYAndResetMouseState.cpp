#include "../MouseState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00468A10
    // FUNCTION: STRONGHOLDCRUSADER 0x004687F0
    void MouseState::storeXYAndResetMouseState()
    {
        for (int i = 0; i < 10; ++i) {
            this->mouseXY[i].x = 0;
            this->mouseXY[i].y = 0;
            this->mouseXY[i].unknownZero01 = 0;
            this->mouseXY[i].unknownOne02 = 0;
        }

        this->index = 0;

        this->rightDragOriginX = this->screenSpaceX;
        this->rightDragOriginY = this->screenSpaceY;

        for (int i = 0; i < 10; ++i) {
            this->mouseXY8[i] = 8;
        }

        this->field_0x184 = 0;
        this->field_0x174 = 0;
        this->field_0x188 = 8;
        this->zoomGestureState = 0;
        this->flatViewGestureState = 0;

        this->mapOrientationCopy1 = DAT_TileMapState.mapOrientation;
        this->previousRightDragMapOrientation = DAT_TileMapState.mapOrientation;
        this->rightDragMapOrientation = DAT_TileMapState.mapOrientation;

        this->isRotateGestureDone = 0;

        this->currentTime1 = timeGetTime();
        this->rightDragGestureTime = timeGetTime();
        this->currentTime3 = timeGetTime();

        this->rightDragGestureElapsed = 0;
        this->activeRightDragGesture = 0;
        this->isRotateGestureDisabled = 0;
        this->isLowerViewGestureDisabled = 0;
        this->isFlatViewGestureDisabled = 0;
        this->isZoomGestureDisabled = 0;
    }

}
}
