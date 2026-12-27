#include "../BottomLeftTextDisplayState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/UI/Enums/TextMessageBLLookupStructTypeEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F5190
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4E00
    void BottomLeftTextDisplayState::setBottomLeftTextDisplayText(int messageTypeUnk, int textGroupIndex,
        int textNumInGroup, int associatedTypeUnk, int importanceUnk, int displayDurationUnk)
    {
        if (messageTypeUnk == 0) {
            this->displayedMessageType = 0;
            return;
        }
        if (this->displayedMessageType != 0) {
            // a less important text doesn't replace the one shown
            if (importanceUnk < this->displayedTextImportance) {
                return;
            }
            if (textGroupIndex != this->displayedTextGroupIndex_0x4
                || textNumInGroup != this->displayedTextNumInGroup_0x8
                || associatedTypeUnk != this->displayedTextSubject.buildingType) {
                this->countdown = 0;
            }
        } else {
            this->countdown = 0;
        }
        this->displayedMessageType = messageTypeUnk;
        if (textGroupIndex == -1) {
            // the text is looked up by the type of message and the object it is about
            // the index is declared before messageType: in the for it loses the match
            int i = 0;
            TextMessageBLLookupStructTypeEnumInt messageType = OpenSHC::UI::Enums::TMBLLSTE_NONE;
            if (messageTypeUnk == 2) {
                messageType = OpenSHC::UI::Enums::TMBLLSTE_BUILDING_TEXT;
            }
            for (; DAT_RenderingDefinedData.TextMessageLookupTable[i].messageType != -1; ++i) {
                if (messageType == DAT_RenderingDefinedData.TextMessageLookupTable[i].messageType
                    && associatedTypeUnk
                        == DAT_RenderingDefinedData.TextMessageLookupTable[i].associatedType.buildingType) {
                    this->displayedTextGroupIndex_0x4
                        = DAT_RenderingDefinedData.TextMessageLookupTable[i].textGroupIndex;
                    this->displayedTextNumInGroup_0x8
                        = DAT_RenderingDefinedData.TextMessageLookupTable[i].textIndexInGroup;
                    break;
                }
            }
        } else {
            this->displayedTextGroupIndex_0x4 = textGroupIndex;
            this->displayedTextNumInGroup_0x8 = textNumInGroup;
            // "Not enough workers available to run this building."
            if (messageTypeUnk == 1 && textGroupIndex == OpenSHC::DE::SHCDE::TEXT_PANEL_FEEDBACK
                && textNumInGroup == OpenSHC::Map::Buildings::BFRE_NOT_ENOUGH_WORKERS) {
                // "placement_warning1.wav"
                DAT_SFXState.playWAVSFX(s_placement_warning1_wav_005ab8f4);
            }
        }
        this->displayedTextSubject.buildingType = (MappersEnum)associatedTypeUnk;
        this->displayedTextImportance = importanceUnk;
        if (displayDurationUnk != -1) {
            this->textMessageDuration = displayDurationUnk;
            this->textMessageTime = timeGetTime();
        } else {
            this->textMessageDuration = 0;
        }
    }

}
}
