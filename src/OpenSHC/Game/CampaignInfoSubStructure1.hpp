/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/CampaignInfoSubStructure1.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {

#pragma pack(push, 1)
    // SIZE: 0x00000054
    typedef struct CampaignInfoSubStructure1 {

        undefined4 regionStates[20]; // 0x00000000 length: 80
        undefined4 field_0x50; // 0x00000050 length: 4

    } CampaignInfoSubStructure1;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(CampaignInfoSubStructure1) == 84, CampaignInfoSubStructure1);
} // namespace Game
} // namespace OpenSHC
