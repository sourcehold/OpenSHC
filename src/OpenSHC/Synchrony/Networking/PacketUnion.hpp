/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Synchrony/Networking/PacketUnion.hpp'
*/

#pragma once

#include "OpenSHC/Synchrony/Networking/Packet.hpp"
#include "OpenSHC/Synchrony/Networking/PrefixedPacket.hpp"

namespace OpenSHC {
namespace Synchrony {
    namespace Networking {

        using OpenSHC::Synchrony::Networking::Packet;
        using OpenSHC::Synchrony::Networking::PrefixedPacket;

#pragma pack(push, 1)
        // SIZE: 0x0000EE48 with the original's unit limit (OPENSHC_UNIT_LIMIT_IS_ORIGINAL); the offsets below are that
        // limit's too
        typedef union PacketUnion {

            Packet packet; // 0x00000000 length: 60999
            PrefixedPacket prefixedPacket; // 0x00000000 length: 61000

        } PacketUnion;
#pragma pack(pop)

        static_assert_cpp98_obj(!OPENSHC_UNIT_LIMIT_IS_ORIGINAL || sizeof(PacketUnion) == 61000, PacketUnion);
    } // namespace Networking
} // namespace Synchrony
} // namespace OpenSHC
