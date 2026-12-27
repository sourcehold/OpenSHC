#include "../BottomLeftTextDisplayState.func.hpp"

#include "OpenSHC/Globals/DAT_TextRelatedTime.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F5280
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4EF0
    void BottomLeftTextDisplayState::updateDisplayedTextTimers()
    {
        if (this->displayedMessageType != 0) {
            if (this->textMessageDuration == 0) {
                this->textMessageDuration = -1;
            } else if (this->textMessageDuration == -1
                || timeGetTime() - this->textMessageTime > (DWORD)this->textMessageDuration) {
                this->displayedMessageType = 0;
                this->unknownCountdown01 = 1;
            }
        } else if (this->unknownCountdown01 != 0) {
            --this->unknownCountdown01;
        }
        DWORD const now = timeGetTime();
        DWORD const previousTime = DAT_TextRelatedTime;
        DAT_TextRelatedTime = now;
        if (previousTime != 0) {
            this->countdown -= now - previousTime;
        }
    }

}
}
