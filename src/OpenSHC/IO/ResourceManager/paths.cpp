#include "../ResourceManager.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

#include "shlobj.h"

namespace OpenSHC {
namespace IO {

    // NOTE: "string_prependUserPathToString" can likely not be resolved, since the call is optimized and ignores proper
    // call conventions in the game. Trying it does not make much sense also, since the strings interact with the
    // allocator of the game, causing memory issues if hooked anyway.

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004778F0
    // FUNCTION: STRONGHOLDCRUSADER 0x00477710
    static bool string_prependUserPathToString(std::string& out, char const* path, int csidl)
    {
        if (DAT_ResourceManager.isConfigPathLoaded) {
            std::string localStr(DAT_ResourceManager.configPath);
            out = localStr;
            out += path;
        } else {
            // apparently, SHGetFolderPathW only returns a maximum of MAX_PATH, which is 260, so they overdid it
            WCHAR pszPath[2000];
            if (SHGetFolderPathW(NULL, csidl | CSIDL_FLAG_CREATE, NULL, NULL, pszPath) < S_OK) {
                return false;
            }

            WCHAR _wideCharStr[2000];
            GetShortPathNameW(pszPath, _wideCharStr, sizeof(_wideCharStr) / sizeof(WCHAR));

            CHAR _multiByteStr[2000];
            DAT_WideCharMultiByteState.wideCharToMultiByteWithSize(
                _multiByteStr, _wideCharStr, sizeof(_multiByteStr) - 1);

            out = _multiByteStr;
            out += path;
        }
        if (GetFileAttributesA(out.c_str()) == INVALID_FILE_ATTRIBUTES && !CreateDirectoryA(out.c_str(), NULL)) {
            return false;
        }
        return true;
    }

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00477AC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004778E0
    std::string ResourceManager::paths_getDocumentsFolderString(bool param_2)
    {
        std::string suffix(S__STRONGHOLD_CRUSADER__005A6434);
        std::string userPath;
        string_prependUserPathToString(userPath, suffix.c_str(), CSIDL_PERSONAL);
        if (param_2) {
            return userPath;
        } else {
            return suffix;
        }
    }

    // Return Value Optimization is not compatible with the resolver, therefore, the call needs to be direct.

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00477BD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004779F0
    std::string ResourceManager::paths_getSavesPath(bool param_2)
    {
        std::string suffix(this->paths_getDocumentsFolderString(false));
#ifdef OPENSHC_EXTREME
        suffix += S_SAVESEXTREME__005A6464;
#else
        suffix += S_SAVES__005A644C;
#endif
        std::string userPath;
        string_prependUserPathToString(userPath, suffix.c_str(), CSIDL_PERSONAL);
        if (param_2) {
            return userPath;
        } else {
            return suffix;
        }
    }

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00477CE0
    // FUNCTION: STRONGHOLDCRUSADER 0x00477B00
    std::string ResourceManager::paths_getDocumentsMapsFolderString(bool prependUserPath)
    {
        std::string suffix(this->paths_getDocumentsFolderString(false));
#ifdef OPENSHC_EXTREME
        // Crusader Extreme keeps its maps apart from the original's
        suffix += S_MAPSEXTREME__005A6474;
#else
        suffix += S_MAPS__005A6454;
#endif
        std::string userPath;
        string_prependUserPathToString(userPath, suffix.c_str(), CSIDL_PERSONAL);
        if (prependUserPath) {
            return userPath;
        } else {
            return suffix;
        }
    }

} // namespace IO
} // namespace OpenSHC
