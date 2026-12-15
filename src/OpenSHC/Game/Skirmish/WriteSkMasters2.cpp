// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Skirmish.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADER 0x004D5180
    void Skirmish::WriteSkMasters2()
    {
        if (DAT_SkMasters2Data::instance.count < 1) {
            return;
        }

        char path[1000];
        // NOTE: Direct use to support copy elision
        strcpy(path, DAT_ResourceManager::instance.paths_getDocumentsFolderString(true).c_str());
        strcat(path, s_skmasters2_dat_005aad80);

        FILE* _File = MACRO_CALL(OpenSHC::OS_Func::_fopen)(path, s_wb_005a5510);
        if (!_File) {
            return;
        }

        MACRO_CALL(OpenSHC::OS_Func::_fwrite)(
            &DAT_SkMasters2Data::instance.version, sizeof(DAT_SkMasters2Data::instance.version), 1, _File);
        MACRO_CALL(OpenSHC::OS_Func::_fwrite)(
            &DAT_SkMasters2Data::instance.count, sizeof(DAT_SkMasters2Data::instance.count), 1, _File);
        MACRO_CALL(OpenSHC::OS_Func::_fwrite)(DAT_SkMasters2Data::instance.entries,
            sizeof(DAT_SkMasters2Data::instance.entries[0]), DAT_SkMasters2Data::instance.count, _File);
        MACRO_CALL(OpenSHC::OS_Func::_fclose)(_File);
    }

}
}
