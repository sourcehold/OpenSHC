#include "../EntityState.func.hpp"

#include "OpenSHC/Globals/DOUBLE_00b941c0.hpp"

#include <float.h>
#include <math.h>

namespace OpenSHC {
namespace Map {
    namespace Entities {

        /*
          The launch angle in degrees that lets a projectile with the given speed reach a target at the given
          distance and height difference: the two solutions of the ballistic equation
          tan(angle) = (v^2 +- sqrt(v^4 - g * (g * d^2 + 2 * h * v^2))) / (g * d), of which the flatter one is used.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00402C50
        int EntityState::computeLaunchAngle(int entityType, double speed, int distance, int heightDifference)
        {
            double const gravity = 9.812;
            double const gravitySquared = 96.275344;
            double const v = speed * speed;
            double const vv = v * v;
            distance *= 4;
            heightDifference /= 2;
            double const dd = (double)distance * distance;
            double const low = v / (distance * gravity);
            double tangent = low - sqrt(vv / (gravitySquared * dd) - 2 * v * heightDifference / (dd * gravity) - 1.0);
            // 1000 marks an angle that cannot be reached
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
            int angle;
            if (angleLow < angleHigh) {
                angle = angleLow;
            } else {
                angle = angleHigh;
            }
            // fall back to 45 degrees when neither angle lies within -90..90
            if (angle < -90) {
                if (angleLow > angleHigh) {
                    angle = angleLow;
                } else {
                    angle = angleHigh;
                }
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
