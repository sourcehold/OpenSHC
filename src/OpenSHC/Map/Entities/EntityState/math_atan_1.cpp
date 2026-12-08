#include "../EntityState.func.hpp"

#include "OpenSHC/Globals/DOUBLE_00b941c0.hpp"

#include "float.h"
#include "math.h"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00402C50
        int EntityState::math_atan_1(int entityType, double param_3, int param_4, int heightDifference)
        {
            double const gravity = 9.812;
            double const gravitySquared = 96.275344;
            double const v = param_3 * param_3;
            double const vv = v * v;
            param_4 = param_4 * 4;
            heightDifference = heightDifference / 2;
            double const dd = (double)param_4 * param_4;
            double const low = v / (param_4 * gravity);
            double tangent = low - sqrt(vv / (gravitySquared * dd) - 2 * v * heightDifference / (dd * gravity) - 1.0);
            int angleLow;
            if (tangent == DOUBLE_00b941c0::instance || _isnan(tangent)) {
                angleLow = 1000;
            } else {
                angleLow = (long)(atan(tangent) * 180.0 / 3.1415926535 + 0.4999000132083893);
            }
            tangent = low + sqrt(vv / (gravitySquared * dd) - 2 * v * heightDifference / (dd * gravity) - 1.0);
            int angleHigh;
            if (tangent == DOUBLE_00b941c0::instance || _isnan(tangent)) {
                angleHigh = 1000;
            } else {
                angleHigh = (long)(atan(tangent) * 180.0 / 3.1415926535 + 0.4999000132083893);
            }
            int angle = angleLow < angleHigh ? angleLow : angleHigh;
            if (angle < -90) {
                angle = angleLow > angleHigh ? angleLow : angleHigh;
                if (angle < -90) {
                    return 45;
                }
            }
            if (angle > 90) {
                return 45;
            }
            return angle;
        }

    }
}
}
