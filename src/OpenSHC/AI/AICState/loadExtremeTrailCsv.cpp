#ifdef OPENSHC_EXTREME
#include "../AICState.func.hpp"

#include "OpenSHC/OS.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // Reads the missions of the Extreme trail from extremetrail.csv, if there is one: a line per mission, with the map,
    // the fairness, the start level, the players, and for each of the eight players its AI, position and team and the
    // AIV.
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1BA0
    void AICState::loadExtremeTrailCsv()
    {
        char* buffer = (char*)OS::_malloc(10000);
        FILE* file = OS::_fopen(S_EXTREMETRAIL_CSV, S_RB_005A4E18);
        if (file == NULL) {
            return;
        }
        this->extremeTrailCsvSize = OS::_fread(buffer, 1, 9999, file);
        OS::_fclose(file);
        this->extremeTrailCsv = buffer;
        this->extremeTrailCsvPosition = 0;
        for (int m = 0; m < 20; m++) {
            char* mapName = this->readExtremeTrailCsvField();
            char* name = (char*)OS::_malloc(strlen(mapName) + 5);
            strcpy(name, mapName);
            DAT_SkirmishDefinedData.ExtremeTrailMissions[m].mapNameAddress = name;
            DAT_SkirmishDefinedData.ExtremeTrailMissions[m].fairness = this->readExtremeTrailCsvNumber();
            DAT_SkirmishDefinedData.ExtremeTrailMissions[m].startLevels = this->readExtremeTrailCsvNumber();
            DAT_SkirmishDefinedData.ExtremeTrailMissions[m].numberOfPlayers = this->readExtremeTrailCsvNumber();
            for (int i = 0; i < 8; i++) {
                DAT_SkirmishDefinedData.ExtremeTrailMissions[m].playerAI[i] = this->readExtremeTrailCsvAIType();
            }
            for (int i = 0; i < 8; i++) {
                DAT_SkirmishDefinedData.ExtremeTrailMissions[m].positions[i] = this->readExtremeTrailCsvNumber();
            }
            for (int i = 0; i < 8; i++) {
                DAT_SkirmishDefinedData.ExtremeTrailMissions[m].teams[i] = this->readExtremeTrailCsvNumber();
            }
            for (int i = 0; i < 8; i++) {
                (&DAT_SkirmishDefinedData.ExtremeTrailMissions[m].aiv1)[i] = this->readExtremeTrailCsvNumber();
            }
        }
        OS::_free_base(buffer);
    }
}
}
#endif
