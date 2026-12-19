/**
  Game balance constants used by Trees (Map/Trees/*.cpp).
  Written by hand: the values are the literals of the original, collected here so they are easy to find and change.
*/

#pragma once

namespace OpenSHC {
namespace Map {
    namespace Trees {

        // UpdateAppleTree: a burnt apple tree is removed once its stage tracker has counted past this many updates
        typedef enum BurntAppleTree { BAPT_UPDATES_UNTIL_REMOVED = 1200 } BurntAppleTree;

    } // namespace Trees
} // namespace Map
} // namespace OpenSHC
