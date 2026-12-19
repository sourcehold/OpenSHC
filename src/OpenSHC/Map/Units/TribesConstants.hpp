/**
  Game balance constants used by the free functions of Tribes (Map/Units/Tribes/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Units {
        namespace Tribes {

            // UpgradeMapTribesStateTrimHerdSizes: a herd larger than HSLT_MAX_SIZE is trimmed to it and gets the
            // fixed herd size range HSLT_MIN_HERD_SIZE to HSLT_MAX_HERD_SIZE
            typedef enum HerdSizeLimit {
                HSLT_MAX_SIZE = 30,
                HSLT_MIN_HERD_SIZE = 15,
                HSLT_MAX_HERD_SIZE = 60
            } HerdSizeLimit;

        } // namespace Tribes
    } // namespace Units
} // namespace Map
} // namespace OpenSHC
