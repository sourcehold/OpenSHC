#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units.func.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::IO::PackagedFileMagicNum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053E7B0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053E390
        void UnitsState::upgradeMapFormatForUnits(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            OpenSHC::Map::Units::UpgradeMapUnitsRefreshTypeProperties();
            OpenSHC::Map::Units::UpgradeMapUnitsTo_117();
            OpenSHC::Map::Units::UpgradeMapUnitsRefreshMeleeAndBaseHealth();
            if (receivedMapVersion == packagerMapVersion) {
                return;
            }
            if (receivedMapVersion == 100) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_100();
            }
            if (receivedMapVersion == 100 || receivedMapVersion < 113) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_112();
            }
            if (receivedMapVersion < 114) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_114();
            }
            if (receivedMapVersion < 117) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_117();
            }
            if (receivedMapVersion < 122) {
                OpenSHC::Map::Units::UpgradeMapUnitsAttackTileLogicTo_122();
            }
            if (receivedMapVersion < 130) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_130();
            }
            if (receivedMapVersion < 149) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_149();
            }
            if (receivedMapVersion < 154) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_154();
            }
            if (receivedMapVersion < 155) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_155();
            }
            if (receivedMapVersion < 169) {
                OpenSHC::Map::Units::VersionUpgradeMapUnitsLordHealthTo_169();
            }
            if (receivedMapVersion < 170) {
                OpenSHC::Map::Units::UpgradeMapUnitsTo_170();
            }
        }

    }
}
}
