// The runtime functions the game calls that lie behind _write in the original. OS.cpp explains the directives, and has
// the functions in front of these and the DLL's versions of all of them.

#ifdef OPEN_SHC_EXE

#ifdef OPENSHC_LINK_SYMBOLS_BEHIND_WRITE
// the runtime functions the layout's link-symbol-order.txt lists behind _write
#include "link-symbol-order-behind-write.inc"
#endif

#ifdef UNICODE
// _wfopen, which the language versions' file names use
#pragma comment(linker, "/alternatename:?_wfopen@OS@OpenSHC@@YAPAU_iobuf@@PB_W0@Z=__wfopen")
#pragma comment(linker, "/include:__wfopen")
#endif

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005824A0
// LIBRARY: STRONGHOLDCRUSADER 0x00582050
// memcpy
#pragma comment(linker, "/alternatename:?_memcpy@OS@OpenSHC@@YAPAXPAX0I@Z=_memcpy")
#pragma comment(linker, "/include:_memcpy")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058291D
// LIBRARY: STRONGHOLDCRUSADER 0x005824CD
// toupper
#pragma comment(linker, "/alternatename:?__toupper@OS@OpenSHC@@YAHH@Z=_toupper")
#pragma comment(linker, "/include:_toupper")

// The debug runtime does not have it
#ifndef _DEBUG
#pragma comment(linker, "/include:__invalid_parameter_noinfo")
#endif

#pragma comment(linker, "/include:??2@YAPAXI@Z")

#pragma comment(linker, "/include:__CxxThrowException@8")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00582B4B
// LIBRARY: STRONGHOLDCRUSADER 0x005826FB
// _tell
#pragma comment(linker, "/alternatename:?_ucrt_tell@OS@OpenSHC@@YAHH@Z=__tell")
#pragma comment(linker, "/include:__tell")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00582BCE
// LIBRARY: STRONGHOLDCRUSADER 0x0058277E
// _lseek
#pragma comment(linker, "/alternatename:?_ucrt_lseek@OS@OpenSHC@@YAHHJK@Z=__lseek")
#pragma comment(linker, "/include:__lseek")

#pragma comment(linker, "/include:___CxxFrameHandler3")

#pragma comment(linker, "/include:__alldiv")

#pragma comment(linker, "/include:__allmul")

#pragma comment(linker, "/include:_fgetc")

#pragma comment(linker, "/include:_fputc")

#pragma comment(linker, "/include:_ungetc")

#pragma comment(linker, "/include:_fflush")

#pragma comment(linker, "/include:_setvbuf")

#pragma comment(linker, "/include:_fgetpos")

#pragma comment(linker, "/include:_fsetpos")

#pragma comment(linker, "/include:__chkstk")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x005839DF
// LIBRARY: STRONGHOLDCRUSADER 0x005835BB
// _strnicmp
#pragma comment(linker, "/alternatename:?__strnicmp@OS@OpenSHC@@YAHPBD0I@Z=__strnicmp")
#pragma comment(linker, "/include:__strnicmp")

#pragma comment(linker, "/include:_atol")

// not in Extreme's language versions
#if !defined(OPENSHC_EXTREME) || !defined(UNICODE)
#pragma comment(linker, "/include:_strncpy")
#endif

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00583B90
// LIBRARY: STRONGHOLDCRUSADER 0x00583760
// memmove
#pragma comment(linker, "/alternatename:?_memmove@OS@OpenSHC@@YAPAXPAX0I@Z=_memmove")
#pragma comment(linker, "/include:_memmove")

// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x00584185
// LIBRARY: STRONGHOLDCRUSADER 0x00583D55
// exit
#pragma comment(linker, "/alternatename:?_exit@OS@OpenSHC@@YAXH@Z=_exit")
#pragma comment(linker, "/include:_exit")

#endif
