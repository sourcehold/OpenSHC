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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D53C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D5010
    void Skirmish::ReadSkMasters2()
    {
        DAT_SkMasters2Data.version = OPENSHC_SKMASTERS2_VERSION;
        DAT_SkMasters2Data.count = 0;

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
        FILE* file = OpenSHC::OS::_wfopen(path, TEXT(S_RB_005A4E18));
#else
        FILE* file = OpenSHC::OS::_fopen(path, s_rb_005a4e18);
#endif
        if (!file) {
            return;
        }

        float _version;
        OpenSHC::OS::_fread(&_version, sizeof(_version), 1, file);
        if (_version != OPENSHC_SKMASTERS2_VERSION) {
            OpenSHC::OS::_fclose(file);
            return;
        }

        int _count;
        OpenSHC::OS::_fread(&_count, sizeof(_count), 1, file);
        if (_count < 1) {
            OpenSHC::OS::_fclose(file);
            return;
        }

        DAT_SkMasters2Data.count = _count;
        OpenSHC::OS::_fread(DAT_SkMasters2Data.entries, sizeof(DAT_SkMasters2Data.entries[0]), _count, file);
        OpenSHC::OS::_fclose(file);
    }

}
}
