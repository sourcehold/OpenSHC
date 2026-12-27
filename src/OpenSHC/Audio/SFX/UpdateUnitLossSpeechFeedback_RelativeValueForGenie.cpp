#include "../SFX.func.hpp"

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044ACE0
        // FUNCTION: STRONGHOLDCRUSADER 0x0044AAB0
        int UpdateUnitLossSpeechFeedback_RelativeValueForGenie(int larger, int smaller)
        {
            if (larger < 1) {
                larger = 1;
            }
            if (smaller < 1) {
                smaller = 1;
            }
            if (larger > smaller) {
                int ratioPercent = (larger * 100) / smaller;
                if (ratioPercent < 150) {
                    return 0;
                }
                if (ratioPercent < 170) {
                    return 1;
                }
                if (ratioPercent < 190) {
                    return 2;
                }
                if (ratioPercent < 210) {
                    return 3;
                }
                if (ratioPercent < 230) {
                    return 4;
                }
                if (ratioPercent < 250) {
                    return 5;
                }
                if (ratioPercent < 270) {
                    return 6;
                }
                return 7;
            } else {
                int ratioPercent = (smaller * 100) / larger;
                if (ratioPercent < 150) {
                    return 0;
                }
                if (ratioPercent < 190) {
                    return -1;
                }
                if (ratioPercent < 240) {
                    return -2;
                }
                return -3;
            }
        }

    }
}
}
