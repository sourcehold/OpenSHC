/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/ScenarioEvents/Enums/IngameEventType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Game {
    namespace ScenarioEvents {
        namespace Enums {
            typedef enum IngameEventType {

                IET_INVASION = 1, // 0x00000001
                IET_MESSAGE = 2, // 0x00000002
                IET_SCENARIO_EVENT = 3 // 0x00000003

            } IngameEventType;

            static_assert_cpp98_obj(sizeof(IngameEventType) == 4, IngameEventType);
        } // namespace Enums
    } // namespace ScenarioEvents
} // namespace Game
} // namespace OpenSHC
