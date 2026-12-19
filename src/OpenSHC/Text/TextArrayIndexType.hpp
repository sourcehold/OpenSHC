/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Text/TextArrayIndexType.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Text {
    typedef enum TextArrayIndexType {

        TAIT_ZERO = 0, // 0x00000000
        TAIT_ONE__FILTER_B = 1, // 0x00000001
        TAIT_TWO__FILTER_A = 2, // 0x00000002
        TAIT_THREE__FILTER_A = 3, // 0x00000003
        TAIT_CHAT_MESSAGE = 4, // 0x00000004
        TAIT_FIVE__NUMERIC_DOT = 5, // 0x00000005
        TAIT_SIX__NUMERIC_ONLY = 6, // 0x00000006
        TAIT_SEVEN__NUMERIC_ONLY = 7, // 0x00000007
        TAIT_EIGHT__FILTER_B = 8, // 0x00000008
        TAIT_NINE__FILTER_B = 9, // 0x00000009
        TAIT_SCENARIO_START_YEAR = 10, // 0x0000000A
        TAIT_SCENARIO_EVENT_YEAR = 11, // 0x0000000B
        TAIT_SCENARIO_VALUE = 12, // 0x0000000C
        TAIT_UNKNOWN_13 = 13, // 0x0000000D
        TAIT_UNKNOWN_14 = 14, // 0x0000000E
        TAIT_UNKNOWN_15 = 15 // 0x0000000F

    } TextArrayIndexType;

    static_assert_cpp98_obj(sizeof(TextArrayIndexType) == 4, TextArrayIndexType);
} // namespace Text
} // namespace OpenSHC
