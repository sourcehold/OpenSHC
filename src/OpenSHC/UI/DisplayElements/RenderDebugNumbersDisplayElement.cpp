#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_CurrentFramerate.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameLoopDurationBuffer.hpp"
#include "OpenSHC/Globals/DAT_GameLoopStopwatch.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TickRateBuffer.hpp"
#include "OpenSHC/Globals/INT_GameLoopTimeDataIndex.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF9D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004AF860
    void DisplayElements::RenderDebugNumbersDisplayElement(int posX, int posY, DWORD elementState)
    {
        // Declared first, ahead of the two buffer writes (declared at the wrap test, the sums take other registers).
        int durationSum = 0;
        int tickRateSum = 0;
        int const lastGameLoopDuration = DAT_GameLoopStopwatch.duration_0x0;
        DAT_GameLoopDurationBuffer[INT_GameLoopTimeDataIndex] = lastGameLoopDuration;
        DAT_TickRateBuffer[INT_GameLoopTimeDataIndex] = DAT_GameCore.gameTicksThisLoop;
        ++INT_GameLoopTimeDataIndex;
        if (INT_GameLoopTimeDataIndex == countof(DAT_GameLoopDurationBuffer)) {
            INT_GameLoopTimeDataIndex = 0;
        }
        for (int i = 0; i < countof(DAT_GameLoopDurationBuffer); ++i) {
            durationSum += DAT_GameLoopDurationBuffer[i];
            tickRateSum += DAT_TickRateBuffer[i];
        }
        int averageDuration = durationSum / countof(DAT_GameLoopDurationBuffer);
        if ((int)elementState != -1000) {
            DAT_TextManagerObject.renderNumberWithShadow(lastGameLoopDuration, posX, posY + 5, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_0080FF, 0, 15, FALSE, 0);
        }
        // The maximum is never used, but the original computes it.
        int maxDuration;
        // match-driven: three identical arms, merged by MSVC only once it has kept the duration past the call above.
        if (lastGameLoopDuration > 5) {
            maxDuration = -1;
        } else if (lastGameLoopDuration > 3) {
            maxDuration = -1;
        } else {
            maxDuration = -1;
        }
        for (int i = 0; i < countof(DAT_GameLoopDurationBuffer); ++i) {
            if (DAT_GameLoopDurationBuffer[i] > maxDuration) {
                maxDuration = DAT_GameLoopDurationBuffer[i];
            }
        }
        if ((int)elementState != -1000) {
            DAT_TextManagerObject.renderNumberWithShadow(averageDuration, posX + 48, posY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_0080FF, 0, 17, FALSE, 0);
        }
        if (averageDuration == 0) {
            averageDuration = 1;
        }
        if ((int)elementState != -1000) {
            DAT_TextManagerObject.renderNumberWithShadow(1000 / averageDuration, posX + 48, posY + 20,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 0, 17, FALSE, 0);
        }
        DAT_CurrentFramerate = 1000 / averageDuration;
        if (tickRateSum == 0) {
            tickRateSum = 1;
        }
        int durationPerTick = durationSum / tickRateSum;
        if (durationPerTick == 0) {
            durationPerTick = 1;
        }
        if ((int)elementState != -1000) {
            DAT_TextManagerObject.renderNumberWithShadow(1000 / durationPerTick, posX + 48, posY + 40,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 0, 17, FALSE, 0);
        }
    }

}
}
