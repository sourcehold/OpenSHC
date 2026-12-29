// disable deprecation warnings for strcpy and strcat
#pragma warning(disable : 4996)

#include "../Skirmish.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D5520
    // FUNCTION: STRONGHOLDCRUSADER 0x004D5180
    void Skirmish::WriteSkMasters2()
    {
        if (DAT_SkMasters2Data.count < 1) {
            return;
        }

        TCHAR path[1000];
        // NOTE: Direct use to support copy elision
        _tcscpy(path, DAT_ResourceManager.paths_getDocumentsFolderString(true).c_str());
#ifdef OPENSHC_EXTREME
        _tcscat(path, TEXT(S_SKMASTERSEX_DAT_005AADD0));
#elif defined(UNICODE)
        _tcscat(path, TEXT(S_SKMASTERS2_DAT_005AAD80));
#else
        strcat(path, s_skmasters2_dat_005aad80);
#endif

#ifdef UNICODE
        FILE* _File = OpenSHC::OS::_wfopen(path, TEXT(S_WB_005A5510));
#else
        FILE* _File = OpenSHC::OS::_fopen(path, s_wb_005a5510);
#endif
        if (!_File) {
            return;
        }

        OpenSHC::OS::_fwrite(&DAT_SkMasters2Data.version, sizeof(DAT_SkMasters2Data.version), 1, _File);
        OpenSHC::OS::_fwrite(&DAT_SkMasters2Data.count, sizeof(DAT_SkMasters2Data.count), 1, _File);
        OpenSHC::OS::_fwrite(
            DAT_SkMasters2Data.entries, sizeof(DAT_SkMasters2Data.entries[0]), DAT_SkMasters2Data.count, _File);
        OpenSHC::OS::_fclose(_File);
    }

}
}
