/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/AI/AIC/AITauntResponse.hpp'
*/

#pragma once

namespace OpenSHC {
namespace AI {
    namespace AIC {

#pragma pack(push, 1)
        // SIZE: 0x00000008
        typedef struct AITauntResponse {

            int weight; // 0x00000000 length: 4
            int insult; // 0x00000004 length: 4

        } AITauntResponse;
#pragma pack(pop)

        static_assert_cpp98_obj(sizeof(AITauntResponse) == 8, AITauntResponse);
    } // namespace AIC
} // namespace AI
} // namespace OpenSHC
