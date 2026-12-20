/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony/Networking/PrefixedPacket.hpp'
*/

#pragma once

#include "OpenSHC/Synchrony/Networking/Packet.hpp"

namespace OpenSHC {
namespace Synchrony {
    namespace Networking {

        using OpenSHC::Synchrony::Networking::Packet;

#pragma pack(push, 1)
        // SIZE: 0x0000EE48 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
        // limit's too
        typedef struct PrefixedPacket {

            byte prefix; // 0x00000000 length: 1
            Packet packet; // 0x00000001 length: 60999

        } PrefixedPacket;
#pragma pack(pop)

        static_assert_cpp98_obj(!OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(PrefixedPacket) == 61000, PrefixedPacket);
    } // namespace Networking
} // namespace Synchrony
} // namespace OpenSHC
