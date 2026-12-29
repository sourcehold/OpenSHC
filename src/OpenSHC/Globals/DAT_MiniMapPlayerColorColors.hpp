/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Globals/DAT_MiniMapPlayerColorColors.hpp'
*/

#pragma once

// GLOBAL: STRONGHOLDCRUSADER 0x00B39550
// OpenSHC::DAT_MiniMapPlayerColorColors

namespace OpenSHC {

// [colour][frame][RGB565]: colour 0 is neutral, 1 to 8 are the players' colours. In the original, the players' rows are
// a second global right behind this one, DAT_MiniMapPlayerColorColorsFrom1, and most code reads them through this one.
// The two can become one [9][4][2] global once the exe no longer has to match
// (tools/compiler-internals/finding-mismatches.md).
extern ushort DAT_MiniMapPlayerColorColors[][4][2];
} // namespace OpenSHC
