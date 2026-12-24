/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Globals/DAT_RenderingDefinedData.hpp'
*/

#pragma once

#include "OpenSHC/Game/RenderingDefinedData.hpp"

// GLOBAL: STRONGHOLDCRUSADER 0x005C2A6C
// OpenSHC::DAT_RenderingDefinedData

namespace OpenSHC {

using OpenSHC::Game::RenderingDefinedData;

extern RenderingDefinedData DAT_RenderingDefinedData;

// Objects of their own in the original inside the range typed as DAT_RenderingDefinedData (padding there): as
// members the row offset `- 1` of an index folds into the member offset, as objects of their own it stays in a lea

// GLOBAL: STRONGHOLDCRUSADER 0x006151F8
// DAT_StartGoods

extern OpenSHC::Game::Skirmish::StartingResourceStructureInt DAT_StartGoods[3];

// GLOBAL: STRONGHOLDCRUSADER 0x00615324
// DAT_HumanAdvantageArray

extern int DAT_HumanAdvantageArray[6];

// GLOBAL: STRONGHOLDCRUSADER 0x0061533C
// DAT_AIAdvantageArray

extern int DAT_AIAdvantageArray[6];

// GLOBAL: STRONGHOLDCRUSADER 0x00615354
// DAT_00615354

extern undefined4 DAT_00615354;

// GLOBAL: STRONGHOLDCRUSADER 0x00615358
// DAT_StartingTroops

extern int DAT_StartingTroops[20][3][20];
} // namespace OpenSHC
