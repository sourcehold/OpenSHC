#include "../Global.func.hpp"

#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/IID_IDirectDraw7.hpp"

namespace OpenSHC {

typedef HRESULT(WINAPI* DirectDrawCreateExFunc)(GUID* guid, void** directDraw, REFIID iid, IUnknown* unkOuter);

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046F710
// FUNCTION: STRONGHOLDCRUSADER 0x0046F4F0
Global::DirectDrawStatus Global::DetectDXVersionByLoadingDDRAW()
{
    // "DDRAW.DLL"
    HMODULE const ddrawModule = LoadLibraryA(S_DDRAW_DLL_005A61EC);
    if (ddrawModule == NULL) {
        return Rendering::Enums::DD7_NOT_LOADED;
    }
    IUnknown* directDraw;
    // "DirectDrawCreate"
    if (GetProcAddress(ddrawModule, S_DIRECTDRAWCREATE_005A61D8) == NULL) {
        FreeLibrary(ddrawModule);
        return Rendering::Enums::DD7_NOT_LOADED;
    }
    // "DirectDrawCreateEx"
    DirectDrawCreateExFunc const directDrawCreateEx
        = (DirectDrawCreateExFunc)GetProcAddress(ddrawModule, S_DIRECTDRAWCREATEEX_005A61C4);
    if (directDrawCreateEx == NULL) {
        FreeLibrary(ddrawModule);
        return Rendering::Enums::DD7_NOT_LOADED;
    }
    if (directDrawCreateEx(NULL, (void**)&directDraw, IID_IDirectDraw7, NULL) < 0) {
        FreeLibrary(ddrawModule);
        return Rendering::Enums::DD7_NOT_LOADED;
    }
    directDraw->Release();
    FreeLibrary(ddrawModule);
    return Rendering::Enums::DD7_LOADED;
}

}
