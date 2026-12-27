#include "../Campaign.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MissionScores.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB2E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DAF50
        void Campaign::LoadScoresFileToMemory(char* filename)
        {
            // "rb"
            FILE* const file = OS::_fopen(filename, s_rb_005a4e18);
            if (file == NULL) {
                return;
            }
            OS::_fseek(file, 4, FILE_BEGIN);
            for (int mission = 0; mission < 10; ++mission) {
                OS::_fread(&DAT_MissionScores[mission], sizeof(DAT_MissionScores[mission]), 1, file);
            }
            OS::_fclose(file);
        }

    }
}
}
