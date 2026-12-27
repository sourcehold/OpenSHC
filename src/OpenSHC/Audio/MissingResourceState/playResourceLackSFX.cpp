#include "../MissingResourceState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471940
    // FUNCTION: STRONGHOLDCRUSADER 0x00471720
    void MissingResourceState::playResourceLackSFX(int resourceTextElement, ResourceLackSFX resourceType)
    {
        UI::DisplayElements::ShowDisplayElementForDuration(
            (UI::Enums::DisplayElementID)(resourceTextElement + UI::Enums::DEID_IN_GAME_CHAT), resourceType, 5000);
        if (DAT_SoundSystemState.shouldSoundXNotBePlaying()) {
            return;
        }

        int _randomIndex = SEC_RNG.currentNumber1 % 10;
        if (3 < _randomIndex) {
            _randomIndex = 0;
        }
        SEC_RNG.nextRandomNumber1();
        switch (resourceType) {
        case SFX::RLSFX_IRON:
            DAT_SFXState.playSpeechSFX((SFX::SpeechEffectID)(_randomIndex + SFX::SEID_RESOURCE_NEED8));
            break;
        case SFX::RLSFX_PITCH:
            DAT_SFXState.playSpeechSFX((SFX::SpeechEffectID)(_randomIndex + SFX::SEID_RESOURCE_NEED12));
            break;
        case SFX::RLSFX_GOLD:
            DAT_SFXState.playSpeechSFX((SFX::SpeechEffectID)(_randomIndex + SFX::SEID_RESOURCE_NEED16));
            break;
        case SFX::RLSFX_WOOD_AND_STONE:
            DAT_SFXState.playSpeechSFX(SFX::SEID_RESOURCE_NEED20);
            break;
        case SFX::RLSFX_WOOD:
            DAT_SFXState.playSpeechSFX((SFX::SpeechEffectID)(_randomIndex + SFX::SEID_RESOURCE_NEED21));
            break;
        case SFX::RLSFX_STONE:
            DAT_SFXState.playSpeechSFX((SFX::SpeechEffectID)(_randomIndex + SFX::SEID_RESOURCE_NEED25));
            break;
        }
    }

}
}
