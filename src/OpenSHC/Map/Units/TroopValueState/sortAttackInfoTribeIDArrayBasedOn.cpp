#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeTypeInt.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::SomeTribeBehaviorType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00518380
        void TroopValueState::sortAttackInfoTribeIDArrayBasedOn(
            int attackWave, int shrinkSize, int tribeSizeSumLimit, SomeTribeBehaviorType someTribeTypeIdentifier)
        {
            AI::Tribes::AITribeTypeInt const* _pPriority;
            AI::Tribes::AITribeTypeInt const* _tribeTypePriority;
            if (someTribeTypeIdentifier == 1010) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x21c;
            } else if (someTribeTypeIdentifier == 1011) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x44c;
            } else if (someTribeTypeIdentifier == 1012) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x35c;
            } else if (someTribeTypeIdentifier == 1018) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x4ec;
            } else if (someTribeTypeIdentifier == 1040) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x3ac;
            } else if (someTribeTypeIdentifier == 1045) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x3fc;
            } else if (someTribeTypeIdentifier == 7) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x12c;
            } else if (someTribeTypeIdentifier == 5) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x17c;
            } else if (someTribeTypeIdentifier == 1014) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x26c;
            } else if (someTribeTypeIdentifier == 1047) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x99c;
            } else if (someTribeTypeIdentifier == 1043) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x2bc;
            } else if (someTribeTypeIdentifier == 1044) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x30c;
            } else if (someTribeTypeIdentifier == 1013) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x53c;
            } else if (someTribeTypeIdentifier == 1019) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x58c;
            } else if (someTribeTypeIdentifier == 1025) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x5dc;
            } else if (someTribeTypeIdentifier == 1021) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x62c;
            } else if (someTribeTypeIdentifier == 1046) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x67c;
            } else if (someTribeTypeIdentifier == 1020) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x7bc;
            } else if (someTribeTypeIdentifier == 1049) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x80c;
            } else if (someTribeTypeIdentifier == 1050) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x71c;
            } else if (someTribeTypeIdentifier == 1051) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x71c;
            } else if (someTribeTypeIdentifier == 1048) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x85c;
            } else if (someTribeTypeIdentifier == 1054) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x8fc;
            } else if (someTribeTypeIdentifier == 1042) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x8ac;
            } else if (someTribeTypeIdentifier == 1016) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x6cc;
            } else if (someTribeTypeIdentifier == 1017) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x76c;
            } else if (someTribeTypeIdentifier == 1015) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x49c;
            } else if (someTribeTypeIdentifier == 1041) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x94c;
            } else if (someTribeTypeIdentifier == 1023) {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x1cc;
            } else {
                _tribeTypePriority = DAT_AttackInfoDefinedData::instance.field_0x17c;
            }
            for (int i = 0; i < 50; ++i) {
                DAT_TroopValueState::instance.attackInfo.tribeIDArray[i] = 0;
                DAT_TroopValueState::instance.attackInfo.tribeRelatedArrayValue0UpTo12[i] = 12;
            }
            DAT_TroopValueState::instance.attackInfo.tribeIDArraySize = 0;
            for (int tribeID = 1; tribeID < countof(DAT_TribesState::instance.tribes); ++tribeID) {
                if (DAT_TribesState::instance.tribes[tribeID].tribeState
                    && DAT_TribesState::instance.tribes[tribeID].tribeState != 3
                    && DAT_GameSynchronyState::instance
                            .currentPlayerFullIDArray[DAT_TribesState::instance.tribes[tribeID].owner]
                        == -1
                    && DAT_TribesState::instance.tribes[tribeID].attackWave == attackWave
                    && DAT_TribesState::instance.tribes[tribeID].attackInfo_someCounter1
                        != DAT_TroopValueState::instance.attackInfo.someCounter1
                    && DAT_TribesState::instance.tribes[tribeID].tribeBehaviorType != 1040
                    && DAT_TribesState::instance.tribes[tribeID].tribeBehaviorType != 1045) {
                    DAT_TroopValueState::instance.attackInfo
                        .tribeIDArray[DAT_TroopValueState::instance.attackInfo.tribeIDArraySize] = tribeID;
                    DAT_TroopValueState::instance.attackInfo.tribeIDArraySize++;
                }
            }
            if (shrinkSize <= 0 || tribeSizeSumLimit <= 0) {
                return;
            }
            BOOLEnum swapped;
            do {
                int index = 0;
                swapped = FALSE;
                if (DAT_TroopValueState::instance.attackInfo.tribeIDArraySize - 1 <= 0) {
                    break;
                }
                do {
                    int const current = DAT_TroopValueState::instance.attackInfo.tribeIDArray[index];
                    int const next = DAT_TroopValueState::instance.attackInfo.tribeIDArray[index + 1];
                    int const currentTribeType = DAT_TribesState::instance.tribes[current].tribeType;
                    int const nextTribeType = DAT_TribesState::instance.tribes[next].tribeType;
                    int currentValue;
                    int nextValue;
                    currentValue = 0;
                    _pPriority = _tribeTypePriority + 2;
                    do {
                        if (_pPriority[-2] == currentTribeType) {
                            break;
                        }
                        if (_pPriority[-1] == currentTribeType) {
                            currentValue++;
                            break;
                        }
                        if (*_pPriority == currentTribeType) {
                            currentValue += 2;
                            break;
                        }
                        if (_pPriority[1] == currentTribeType) {
                            currentValue += 3;
                            break;
                        }
                        if (_pPriority[2] == currentTribeType) {
                            currentValue += 4;
                            break;
                        }
                        if (_pPriority[3] == currentTribeType) {
                            currentValue += 5;
                            break;
                        }
                        currentValue += 6;
                        _pPriority += 6;
                    } while (currentValue < 12);
                    nextValue = 0;
                    _pPriority = _tribeTypePriority + 2;
                    do {
                        if (_pPriority[-2] == nextTribeType) {
                            break;
                        }
                        if (_pPriority[-1] == nextTribeType) {
                            nextValue++;
                            break;
                        }
                        if (*_pPriority == nextTribeType) {
                            nextValue += 2;
                            break;
                        }
                        if (_pPriority[1] == nextTribeType) {
                            nextValue += 3;
                            break;
                        }
                        if (_pPriority[2] == nextTribeType) {
                            nextValue += 4;
                            break;
                        }
                        if (_pPriority[3] == nextTribeType) {
                            nextValue += 5;
                            break;
                        }
                        nextValue += 6;
                        _pPriority += 6;
                    } while (nextValue < 12);
                    if (nextValue < currentValue) {
                        swapped = TRUE;
                        DAT_TroopValueState::instance.attackInfo.tribeIDArray[index] = next;
                        DAT_TroopValueState::instance.attackInfo.tribeIDArray[index + 1] = current;
                    }
                    index++;
                } while (index < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize - 1);
            } while (swapped);
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; i++) {
                int const tribeType
                    = DAT_TribesState::instance.tribes[DAT_TroopValueState::instance.attackInfo.tribeIDArray[i]]
                          .tribeType;
                int value;
                value = 0;
                _pPriority = _tribeTypePriority + 2;
                do {
                    if (_pPriority[-2] == tribeType) {
                        break;
                    }
                    if (_pPriority[-1] == tribeType) {
                        value++;
                        break;
                    }
                    if (*_pPriority == tribeType) {
                        value += 2;
                        break;
                    }
                    if (_pPriority[1] == tribeType) {
                        value += 3;
                        break;
                    }
                    if (_pPriority[2] == tribeType) {
                        value += 4;
                        break;
                    }
                    if (_pPriority[3] == tribeType) {
                        value += 5;
                        break;
                    }
                    value += 6;
                    _pPriority += 6;
                } while (value < 12);
                DAT_TroopValueState::instance.attackInfo.tribeRelatedArrayValue0UpTo12[i] = value;
            }
            int tribeSizeSum = 0;
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; i++) {
                int const tribeID = DAT_TroopValueState::instance.attackInfo.tribeIDArray[i];
                if (tribeSizeSum > tribeSizeSumLimit) {
                    DAT_TroopValueState::instance.attackInfo.tribeRelatedArrayValue0UpTo12[i] = 12;
                }
                tribeSizeSum += DAT_TribesState::instance.tribes[tribeID].size;
            }
            if (DAT_TroopValueState::instance.attackInfo.tribeIDArraySize > shrinkSize) {
                DAT_TroopValueState::instance.attackInfo.tribeIDArraySize = shrinkSize;
            }
        }

    }
}
}
