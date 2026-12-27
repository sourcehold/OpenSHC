#include "../MouseState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00470DE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00470BC0
    void MouseState::updateRightDragCameraControl()
    {
        int newMapOrientation = this->rightDragMapOrientation;

        this->rightDragAction = 0;
        this->field_0x17c = 0;
        this->field_0x178 = 0;
        this->activeRightDragGesture = 0;

        DWORD currentTime = timeGetTime();

        this->currentTime3 = currentTime;
        this->rightDragGestureElapsed = currentTime - this->rightDragGestureTime;

        ++this->field_0x174;
        if (this->rightDragGestureElapsed > this->rightDragRepeatDelay) {
            this->rightDragGestureTime = currentTime;
            this->isRotateGestureDone = 0;
            this->zoomGestureState = 0;
            this->flatViewGestureState = 0;
        }

        int dragDistance = DAT_DirectionAlgorithmState.getMouseVectorLengthBasedOnDirection(
            this->rightDragOriginX, this->rightDragOriginY, this->screenSpaceX, this->screenSpaceY, 4);

        if (dragDistance < 12 || this->isLowerViewGestureDisabled) {
            this->field_0x178 = 0;
        } else if (dragDistance < 28) {
            this->field_0x178 = dragDistance / 2;
            this->rightDragAction = 2;
        } else {
            this->activeRightDragGesture = 1;
            this->isRotateGestureDisabled = 1;
            this->isFlatViewGestureDisabled = 1;
            this->isZoomGestureDisabled = 1;
            this->field_0x178 = 40;
            this->rightDragAction = 1;
        }

        dragDistance = DAT_DirectionAlgorithmState.getMouseVectorLengthBasedOnDirection(
            this->rightDragOriginX, this->rightDragOriginY, this->screenSpaceX, this->screenSpaceY, 0);
        if (dragDistance < 22 || this->isRotateGestureDisabled) {
            this->field_0x174 = 0;
            this->isRotateGestureDone = 0;

            if (this->activeRightDragGesture == 2 || dragDistance < 22) {
                this->rightDragGestureTime = currentTime;
            }
        } else {
            this->isLowerViewGestureDisabled = 1;
            this->isFlatViewGestureDisabled = 1;
            this->isZoomGestureDisabled = 1;
            this->activeRightDragGesture = 2;
            this->rightDragRepeatDelay = 1500;

            if (!this->isRotateGestureDone) {
                this->isRotateGestureDone = 1;

                newMapOrientation = this->rightDragMapOrientation + 6;
                if (newMapOrientation >= 8) {
                    newMapOrientation -= 8;
                }

                this->field_0x188 = 0;
            } else {
                this->field_0x188 = 8;
            }
        }

        if (newMapOrientation != this->previousRightDragMapOrientation) {
            this->previousRightDragMapOrientation = newMapOrientation;
            this->rightDragMapOrientation = newMapOrientation;
            this->rightDragAction = 3;
        }

        if (DAT_DirectionAlgorithmState.getMouseVectorLengthBasedOnDirection(
                this->rightDragOriginX, this->rightDragOriginY, this->screenSpaceX, this->screenSpaceY, 2)
                < 55
            || this->isZoomGestureDisabled) {

            this->field_0x174 = 0;
            if (this->activeRightDragGesture == 3) {
                this->rightDragGestureTime = currentTime;
            }
        } else {
            this->isLowerViewGestureDisabled = 1;
            this->isFlatViewGestureDisabled = 1;
            this->isRotateGestureDisabled = 1;
            this->rightDragRepeatDelay = 2000;
            this->activeRightDragGesture = 3;

            if (this->zoomGestureState != 2) {
                this->rightDragAction = 4;
                this->zoomGestureState = 1;
            }
        }

        if (DAT_DirectionAlgorithmState.getMouseVectorLengthBasedOnDirection(
                this->rightDragOriginX, this->rightDragOriginY, this->screenSpaceX, this->screenSpaceY, 6)
                < 55
            || this->isFlatViewGestureDisabled) {

            this->field_0x174 = 0;
            if (this->activeRightDragGesture == 4) {
                this->rightDragGestureTime = currentTime;
            }
        } else {
            this->isLowerViewGestureDisabled = 1;
            this->isZoomGestureDisabled = 1;
            this->isRotateGestureDisabled = 1;
            this->rightDragRepeatDelay = 2000;
            this->activeRightDragGesture = 4;

            if (this->flatViewGestureState != 2) {
                this->rightDragAction = 5;
                this->flatViewGestureState = 1;
            }
        }
    }

}
}
