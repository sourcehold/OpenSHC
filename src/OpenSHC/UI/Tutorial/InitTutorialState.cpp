#include "../Tutorial.func.hpp"

#include "OpenSHC/Globals/DAT_00df5558.hpp"
#include "OpenSHC/Globals/DAT_00df555c.hpp"
#include "OpenSHC/Globals/DAT_00df5560.hpp"
#include "OpenSHC/Globals/DAT_00df556c.hpp"
#include "OpenSHC/Globals/DAT_DisableTutorialRestrictions.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TutorialCurrentStep.hpp"
#include "OpenSHC/Globals/INT_00df5554.hpp"
#include "OpenSHC/Globals/INT_00df5564.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00df5598.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BC860
    // FUNCTION: STRONGHOLDCRUSADER 0x004BC6F0
    void Tutorial::InitTutorialState()
    {
        // The main menu's tutorial button calls this once the tutorial map is loaded
        OpenSHC::UI::Tutorial::InitTutorialStepTransition(1);
        DAT_00df555c = DAT_MissionAestheticsDefinedData.TutorialStepActionCount[0];
        DAT_DisableTutorialRestrictions = FALSE;
        DAT_TutorialCurrentStep = 0;
        INT_00df5554 = 32;
        DAT_00df5558 = 0;
        DAT_00df5560 = 0;
        INT_00df5564 = 0;
        DAT_00df556c = 36;
        // Where each step starts: two past the previous start, plus the previous step's action count
        int start = 1;
        for (int step = 0; step < countof(INT_ARRAY_00df5598); ++step) {
            ++start;
            INT_ARRAY_00df5598[step] = start;
            start += DAT_MissionAestheticsDefinedData.TutorialStepActionCount[step] + 1;
        }
        OpenSHC::UI::Tutorial::ResetTutorialActionTrackers();
    }

}
}
