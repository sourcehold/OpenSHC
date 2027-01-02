// The rest of the libraries linked into the image: the functions of the static runtime libraries (LIBCMT, LIBCPMT) of
// Visual C++ 2005 that the game reaches only through other runtime functions, and pklib's crc32, implode and explode.
// The original links the same libraries, so these are LIBRARY entries that pair each one with the same function in our
// image (OS.cpp has the runtime functions the game calls). Most pairs were found by searching the original for the
// bytes of our image's library functions, with the addresses in their operands masked, keeping the functions found at
// exactly one place. The others, and the variables at the end, were inferred from the functions already paired: where
// the original calls or reads an address and ours names a library function or variable at the same place.

// The Microsoft Layer for Unicode (unicows.lib, first in the exe's libraries), right after the game code in both
// images. The callers of these functions call through a pointer in .data (the __imp__ name, *_Ptr), which
// starts at the thunk: on the first call the thunk asks ResolveThunk for the function, from unicows.dll on Windows 9x
// and from the system DLL otherwise, stores it in the pointer and jumps there. The runtime calls ten more of them;
// their thunks follow the runtime (0x0059979E). The linker folds identical failure stubs. A folded stub has the
// names of both functions; its entry has the one reccmp takes from our PDB.

// thunk_kernel32_WideCharToMultiByte.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C815 SYMBOL
// _kernel32_WideCharToMultiByte_Thunk@0

// thunk_kernel32_MultiByteToWideChar.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C83A SYMBOL
// _kernel32_MultiByteToWideChar_Thunk@0

// thunk_kernel32_GetProcAddress.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C85F SYMBOL
// _kernel32_GetProcAddress_Thunk@0

// thunk_user32_SetWindowLongA.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C884 SYMBOL
// _user32_SetWindowLongA_Thunk@0

// thunk_kernel32_GetShortPathNameW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C8A9 SYMBOL
// _kernel32_GetShortPathNameW_Thunk@0

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C8CE SYMBOL
// _GetOrdinal@20

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C94B SYMBOL
// _ImageEntryToDataC@12

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C987 SYMBOL
// _strcmpiC@8

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C9AE SYMBOL
// _strncpyC@12

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057C9F0 SYMBOL
// _GetProcAddressInternal@8

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CA56 SYMBOL
// _driveandpathC@12

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CAF3 SYMBOL
// _LoadGodot@0

// resolve.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CCC0 SYMBOL
// _ResolveThunk@20

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CE07 SYMBOL
// _GodotFailCreateFileW@28

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CE15 SYMBOL
// _GodotFailFreeEnvironmentStringsW@4

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CE22 SYMBOL
// _GodotFailGetCPInfo@8

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CE52 SYMBOL
// _GodotFailGetEnvironmentStringsW@0

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CE5D SYMBOL
// _GodotFailGetStringTypeW@16

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CE6A SYMBOL
// _GodotFailGetProcAddress@8

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CEA9 SYMBOL
// _GodotFailGetShortPathNameW@12

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CEB6 SYMBOL
// _GodotFailIsValidCodePage@4

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CEE6 SYMBOL
// _GodotFailCompareStringW@24

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CEF3 SYMBOL
// _GodotFailMultiByteToWideChar@24

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CF23 SYMBOL
// _GodotFailWideCharToMultiByte@32

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CF53 SYMBOL
// _GodotFailWriteConsoleW@20

// failurestub.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CF60 SYMBOL
// _GodotFailSetWindowLongA@12

// The import thunks (jmp through the import table) of the DLL functions the game calls without dllimport:
// wsock32.dll, ddraw.dll and dplayx.dll, in front of pklib in both images.
// LIBRARY: STRONGHOLDCRUSADER 0x0057CF90 SYMBOL
// _WSACleanup@0

// LIBRARY: STRONGHOLDCRUSADER 0x0057CF96 SYMBOL
// _gethostbyname@4

// LIBRARY: STRONGHOLDCRUSADER 0x0057CF9C SYMBOL
// _gethostname@8

// LIBRARY: STRONGHOLDCRUSADER 0x0057CFA2 SYMBOL
// _WSAStartup@8

// LIBRARY: STRONGHOLDCRUSADER 0x0057CFA8 SYMBOL
// _DirectDrawCreate@12

// LIBRARY: STRONGHOLDCRUSADER 0x0057CFAE SYMBOL
// _DirectPlayCreate@12

// pklib: the original's was built by Visual C++ 2.0 (cl 9.00) with /O2. Its three objects carry no @comp.id, which the
// Rich header counts as id 0 (three of them), and of the compilers from 2.0 to 8.0 only 2.0 gives crc32_pklib, explode,
// DecodeDist and GenDecodeTabs as the original has them. dependencies/recreated/lib/pklib.lib is built from
// dependencies/pklib by that compiler (dependencies/recreated/README.md). Each object has its functions in
// definition order, the public one first. implode.obj has explode.obj's pk_memcpy too (implode_memcpy); the linker
// folds the two, and the Russian and Ukrainian exes keep implode.obj's.
// crc32.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057CFC0 SYMBOL
// _crc32_pklib

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D000 SYMBOL
// _implode

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D1A0 SYMBOL
// _WriteCmpData

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D520 SYMBOL
// _FindRep

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D860 SYMBOL
// _OutputBits

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D8F0 SYMBOL
// _pk_memset

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D960 SYMBOL
// _FlushBuf

// implode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057D9E0 SYMBOL
// _SortBuffer

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057DAA0 SYMBOL
// _explode

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057DC20 SYMBOL
// _Expand

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057DD20 SYMBOL
// _DecodeLit

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057DED0 SYMBOL
// _DecodeDist

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057DF50 SYMBOL
// _WasteBits

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057DFE0 SYMBOL
// _GenDecodeTabs

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E020 SYMBOL
// _GenAscTabs

// explode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E120 SYMBOL
// _pk_memcpy

// The import thunk of mss32.dll's AIL_shutdown, which MSS_auto_cleanup's atexit function jumps to (Audio/mss), between
// pklib and MSS_auto_cleanup in both images.
// LIBRARY: STRONGHOLDCRUSADER 0x0057E158 SYMBOL
// _AIL_shutdown@0

// _tolower.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E180 SYMBOL
// __Tolower

// _tolower.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E28F SYMBOL
// __Getctype

// xlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E2EA SYMBOL
// ??0_Init_locks@std@@QAE@XZ

// xlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E342 SYMBOL
// ??0_Lockit@std@@QAE@H@Z

// xlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E363 SYMBOL
// ??1_Lockit@std@@QAE@XZ

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E375 SYMBOL
// ??1_Fac_node@std@@QAE@XZ

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E38A SYMBOL
// __Deletegloballocale

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E3A6 SYMBOL
// _tidy_global

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E3D6 SYMBOL
// ?_Setgloballocale@locale@std@@CAXPAX@Z

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E3FB SYMBOL
// ?_Locimp_dtor@_Locimp@locale@std@@CAXPAV123@@Z

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E45B SYMBOL
// __Fac_tidy

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E49E SYMBOL
// ?facet_Register@facet@locale@std@@CAXPAV123@@Z

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E4D7 SYMBOL
// ?_Locinfo_dtor@_Locinfo@std@@SAXPAV12@@Z

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E4FA SYMBOL
// ??0_Locimp@locale@std@@AAE@_N@Z

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E543 SYMBOL
// ??1_Locimp@locale@std@@MAE@XZ

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E580 SYMBOL
// ??_G_Locimp@locale@std@@MAEPAXI@Z

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E59C SYMBOL
// ?_Init@locale@std@@CAPAV_Locimp@12@XZ

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E636 SYMBOL
// ?_Locinfo_ctor@_Locinfo@std@@SAXPAV12@PBD@Z

// ios.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E680 SYMBOL
// ?_Callfns@ios_base@std@@AAEXW4event@12@@Z

// ios.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E6A2 SYMBOL
// ?_Tidy@ios_base@std@@AAAXXZ

// ios.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E6E8 SYMBOL
// ?_Ios_base_dtor@ios_base@std@@CAXPAV12@@Z

// xmutex.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E726 SYMBOL
// ??0_Mutex@std@@QAE@XZ

// xmutex.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E73E SYMBOL
// ??1_Mutex@std@@QAE@XZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E765 SYMBOL
// ??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E79A SYMBOL
// ?what@logic_error@std@@UBEPBDXZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E7A8 SYMBOL
// ??1logic_error@std@@UAE@XZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E7C5 SYMBOL
// ??_Elogic_error@std@@UAEPAXI@Z

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E7E1 SYMBOL
// ??1length_error@std@@UAE@XZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E7EC SYMBOL
// ??_Elength_error@std@@UAEPAXI@Z

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E80E SYMBOL
// ??1out_of_range@std@@UAE@XZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E819 SYMBOL
// ??_Eout_of_range@std@@UAEPAXI@Z

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E83B SYMBOL
// ?_Xlen@_String_base@std@@SAXXZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E87A SYMBOL
// ??0logic_error@std@@QAE@ABV01@@Z

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E8B4 SYMBOL
// ??0length_error@std@@QAE@ABV01@@Z

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E8CC SYMBOL
// ?_Xran@_String_base@std@@SAXXZ

// string.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E90B SYMBOL
// ??0out_of_range@std@@QAE@ABV01@@Z

// _toupper.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057E923 SYMBOL
// __Toupper

// fiopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EA37 SYMBOL
// ?_Xfsopen@std@@YAPAU_iobuf@@PB_W0H@Z

// fiopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EAEC SYMBOL
// ?_Fiopen@std@@YAPAU_iobuf@@PB_WHH@Z

// fiopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EBA1 SYMBOL
// ?_Fiopen@std@@YAPAU_iobuf@@PBDHH@Z

// xmtx.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC01 SYMBOL
// __Mtxinit

// xmtx.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC0C SYMBOL
// __Mtxdst

// xmtx.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC17 SYMBOL
// __Mtxlock

// xmtx.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC22 SYMBOL
// __Mtxunlock

// iosptrs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC2D SYMBOL
// ?_Atexit@@YAXP6AXXZ@Z

// iosptrs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC4D SYMBOL
// ??1_Init_atexit@@QAE@XZ

// fpinit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC72 SYMBOL
// __fpclear

// fpinit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EC73 SYMBOL
// __cfltcvt_init

// fpinit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057ECD3 SYMBOL
// __fpmath

// ieeemisc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057ECF1 SYMBOL
// __isnan

// ftol2.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057ED20 SYMBOL
// __ftol2_sse

// ftol2.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057ED29 SYMBOL
// __ftol2_pentium4

// ftol2.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057ED3C SYMBOL
// __ftol2_sse_excpt

// ftol2.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057ED56 SYMBOL
// __ftol2

// atan.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EE10 SYMBOL
// __CIatan

// atan.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EE4B SYMBOL
// __CIatan_default

// sqrt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EEF0 SYMBOL
// __CIsqrt

// tan.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057EFF0 SYMBOL
// __CItan

// tan.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F02B SYMBOL
// __CItan_default

// cos.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F120 SYMBOL
// __CIcos

// cos.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F15B SYMBOL
// __CIcos_default

// sin.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F250 SYMBOL
// __CIsin

// sin.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F28B SYMBOL
// __CIsin_default

// loctim64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F339 SYMBOL
// __localtime64_s

// secchk.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F755 SYMBOL
// @__security_check_cookie@4

// stricmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F764 SYMBOL
// ??0_LocaleUpdate@@QAE@PAUlocaleinfo_struct@@@Z

// stricmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F7E6 SYMBOL
// ___ascii_stricmp

// stricmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F81B SYMBOL
// __stricmp_l

// onexit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F93E SYMBOL
// __onexit_nolock

// onexit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057F9F7 SYMBOL
// ___onexitinit

// onexit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057FA26 SYMBOL
// __onexit

// tolower.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057FB02 SYMBOL
// __tolower_l

// fclose.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057FC40 SYMBOL
// __fclose_nolock

// fread.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057FD2E SYMBOL
// __fread_nolock_s

// fread.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057FF34 SYMBOL
// _fread_s

// malloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0057FFE5 SYMBOL
// _V6_HeapAlloc

// ftell.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005800F7 SYMBOL
// __ftell_nolock

// fseek.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005802FD SYMBOL
// __fseek_nolock

// fopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580409 SYMBOL
// __fsopen

// vswprint.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005804E0 SYMBOL
// __vswprintf_l

// fgetwc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058058E SYMBOL
// __fgetwc_nolock

// fwrite.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058083C SYMBOL
// __fwrite_nolock

// wcsicmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580A5A SYMBOL
// __wcsicmp_l

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580C10 SYMBOL
// ??0exception@std@@QAE@XZ

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580C21 SYMBOL
// ??0exception@std@@QAE@ABQBD@Z

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580C6F SYMBOL
// ??0exception@std@@QAE@ABQBDH@Z

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580C87 SYMBOL
// ??0exception@std@@QAE@ABV01@@Z

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580CDF SYMBOL
// ??1exception@std@@UAE@XZ

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580CF5 SYMBOL
// ?what@exception@std@@UBEPBDXZ

// stdexcpt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580D3E SYMBOL
// ??_Gexception@std@@UAEPAXI@Z

// typinfo.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580DA6 SYMBOL
// ??8type_info@@QBE_NABV0@@Z

// memmove_s.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580E41 SYMBOL
// _memmove_s

// close.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00580EA1 SYMBOL
// __close_nolock

// read.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00581005 SYMBOL
// __read_nolock

// strlwr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058171D SYMBOL
// __freea

// strlwr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00581738 SYMBOL
// ?_strlwr_s_l_stat@@YAHPADIPAUlocaleinfo_struct@@@Z

// strlwr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005818B9 SYMBOL
// __strlwr_s_l

// write.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058194D SYMBOL
// __write_nolock

// toupper.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005823B5 SYMBOL
// __toupper_l

// invarg.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005824F4 SYMBOL
// __initp_misc_invarg

// invarg.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005824FE SYMBOL
// __invoke_watson

// invarg.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005825FA SYMBOL
// __invalid_parameter

// invarg.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058261E SYMBOL
// __invalid_parameter_noinfo

// new.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058262E SYMBOL
// ??0bad_alloc@std@@QAE@XZ

// new.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582647 SYMBOL
// ??2@YAPAXI@Z

// throw.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005826B1 SYMBOL
// __CxxThrowException@8

// lseek.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058270C SYMBOL
// __lseek_nolock

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058285A SYMBOL
// ?_JumpToContinuation@@YGXPAXPAUEHRegistrationNode@@@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058288A SYMBOL
// ?_CallMemberFunction0@@YGXPAX0@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582891 SYMBOL
// ?_UnwindNestedFrames@@YGXPAUEHRegistrationNode@@PAUEHExceptionRecord@@@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582919 SYMBOL
// ?CatchGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUCatchGuardRN@@PAX2@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582949 SYMBOL
// ?_CallSETranslator@@YAHPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAX2PBU_s_FuncInfo@@H1@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582A1E SYMBOL
// ?TranslatorGuardHandler@@YA?AW4_EXCEPTION_DISPOSITION@@PAUEHExceptionRecord@@PAUTranslatorGuardRN@@PAX2@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582ABB SYMBOL
// ?_GetRangeOfTrysToCheck@@YAPBU_s_TryBlockMapEntry@@PBU_s_FuncInfo@@HHPAI1@Z

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582B2E SYMBOL
// __CreateFrameInfo

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582B56 SYMBOL
// __IsExceptionObjectToBeDestroyed

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582B77 SYMBOL
// __FindAndUnlinkFrame

// trnsctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582BC3 SYMBOL
// ?_CallCatchBlock2@@YAPAXPAUEHRegistrationNode@@PBU_s_FuncInfo@@PAXHK@Z

// lldiv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582C30 SYMBOL
// __alldiv

// llmul.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582CE0 SYMBOL
// __allmul

// fgetc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582D14 SYMBOL
// _fgetc

// fputc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582E4B SYMBOL
// _fputc

// ungetc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00582F8A SYMBOL
// __ungetc_nolock

// ungetc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005830A8 SYMBOL
// _ungetc

// fflush.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058311A SYMBOL
// __flush

// fflush.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058317C SYMBOL
// __fflush_nolock

// fflush.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005831BE SYMBOL
// _flsall

// fflush.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583298 SYMBOL
// _fflush

// fflush.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005832EB SYMBOL
// __flushall

// setvbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005832F4 SYMBOL
// _setvbuf

// fgetpos.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005833F2 SYMBOL
// _fgetpos

// fsetpos.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058345D SYMBOL
// _fsetpos

// chkstk.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005834A0 SYMBOL
// __chkstk

// strnicmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005834CB SYMBOL
// __strnicmp_l

// atox.obj (atoi is one jump to atol)
// LIBRARY: STRONGHOLDCRUSADER 0x00583617 SYMBOL
// _atol

// LIBRARY: STRONGHOLDCRUSADER 0x00583628 SYMBOL
// _atoi

// strncpy.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583630 SYMBOL
// _strncpy

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583AC5 SYMBOL
// __amsg_exit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583AE9 SYMBOL
// ___crtCorExitProcess

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583B0F SYMBOL
// ___crtExitProcess

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583B24 SYMBOL
// __lockexit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583B2D SYMBOL
// __unlockexit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583B36 SYMBOL
// __initterm

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583B4E SYMBOL
// __initterm_e

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583B6E SYMBOL
// __get_osplatform

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583BA5 SYMBOL
// __get_winmajor

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583BE1 SYMBOL
// __cinit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583C73 SYMBOL
// _doexit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583D66 SYMBOL
// __exit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583D77 SYMBOL
// __cexit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583D86 SYMBOL
// __c_exit

// crt0dat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583D95 SYMBOL
// __init_pointers

// wincrt0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583DE1 SYMBOL
// _fast_error_exit

// wincrt0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583E05 SYMBOL
// _check_managed_app

// wincrt0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00583E46 SYMBOL
// ___tmainCRTStartup

// wincrt0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584026 SYMBOL
// _WinMainCRTStartup

// a_map.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584030 SYMBOL
// ?__crtLCMapStringA_stat@@YAHPAUlocaleinfo_struct@@KKPBDHPADHHH@Z

// a_map.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005843D2 SYMBOL
// ___crtLCMapStringA

// ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584415 SYMBOL
// ___pctype_func

// _ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058443E SYMBOL
// __isupper_l

// _ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058448D SYMBOL
// _isupper

// _ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005844B6 SYMBOL
// __islower_l

// _ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584505 SYMBOL
// _islower

// _ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058452E SYMBOL
// __isdigit_l

// _ctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058457D SYMBOL
// _isdigit

// initctyp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005845A6 SYMBOL
// ___init_ctype

// initctyp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058493B SYMBOL
// ____lc_codepage_func

// initctyp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584961 SYMBOL
// ____lc_handle_func

// crtheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584987 SYMBOL
// __malloc_crt

// crtheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005849C7 SYMBOL
// __calloc_crt

// crtheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584A0F SYMBOL
// __realloc_crt

// crtheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584A5A SYMBOL
// __recalloc_crt

// strlen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584AB0 SYMBOL
// _strlen

// ehprolg3.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584B3B SYMBOL
// __EH_prolog3

// ehprolg3.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584B6E SYMBOL
// __EH_prolog3_catch

// ehprolg3.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584BA4 SYMBOL
// __EH_epilog3

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584BB8 SYMBOL
// ___freetlocinfo

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584CF8 SYMBOL
// ___addlocaleref

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584D7E SYMBOL
// ___removelocaleref

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584E0A SYMBOL
// __copytlocinfo_nolock

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584E2E SYMBOL
// __updatetlocinfoEx_nolock

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584E6C SYMBOL
// ___updatetlocinfo

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584EE2 SYMBOL
// _sync_legacy_variables_lk

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584F35 SYMBOL
// __strcats

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00584F73 SYMBOL
// ___lc_strtolc

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058509C SYMBOL
// ___lc_lctostr

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585107 SYMBOL
// __setlocale_get_all

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585278 SYMBOL
// __expandlocale

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058544C SYMBOL
// __setlocale_set_cat

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585742 SYMBOL
// __setlocale_nolock

// setlocal.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585910 SYMBOL
// _setlocale

// wcstombs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585A80 SYMBOL
// __wcstombs_l_helper

// wcstombs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585CC6 SYMBOL
// __wcstombs_s_l

// wcstombs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585D77 SYMBOL
// _wcstombs_s

// wfopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585D95 SYMBOL
// __wfsopen

// mbstowcs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585E5B SYMBOL
// __mbstowcs_l_helper

// mbstowcs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00585FE3 SYMBOL
// __mbstowcs_s_l

// mbstowcs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005860D9 SYMBOL
// _mbstowcs_s

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586124 SYMBOL
// ___TypeMatch

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586180 SYMBOL
// ___FrameUnwindFilter

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005861C4 SYMBOL
// ___FrameUnwindToState

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005862A5 SYMBOL
// ?ExFilterRethrow@@YAHPAU_EXCEPTION_POINTERS@@@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005862EA SYMBOL
// ___DestructExceptionObject

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058633E SYMBOL
// ___AdjustPointer

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586363 SYMBOL
// ?__uncaught_exception@@YA_NXZ

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586376 SYMBOL
// ?IsInExceptionSpec@@YAEPAUEHExceptionRecord@@PBU_s_ESTypeList@@@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005863EF SYMBOL
// ?CallUnexpected@@YAXPBU_s_ESTypeList@@@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586420 SYMBOL
// __catch$?CallUnexpected@@YAXPBU_s_ESTypeList@@@Z$0

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586438 SYMBOL
// ?CallCatchBlock@@YAPAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PBU_s_FuncInfo@@PAXHK@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005865D4 SYMBOL
// ___BuildCatchObjectHelper

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586753 SYMBOL
// ___BuildCatchObject

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005867E4 SYMBOL
// ?CatchIt@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@PBU_s_HandlerType@@PBU_s_CatchableType@@PBU_s_TryBlockMapEntry@@H1E@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586850 SYMBOL
// ?FindHandlerForForeignException@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@HH1@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586942 SYMBOL
// ?FindHandler@@YAXPAUEHExceptionRecord@@PAUEHRegistrationNode@@PAU_CONTEXT@@PAXPBU_s_FuncInfo@@EH1@Z

// frame.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586CB0 SYMBOL
// ___InternalCxxFrameHandler

// abort.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586D94 SYMBOL
// _abort

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586E87 SYMBOL
// __forcdecpt_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586EF8 SYMBOL
// __cropzeros_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586F78 SYMBOL
// __positive

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586F8E SYMBOL
// __fassign_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00586FE5 SYMBOL
// __shift

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058701E SYMBOL
// __cftoe2_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058718B SYMBOL
// __cftoe_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587259 SYMBOL
// __cftoe

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587277 SYMBOL
// __cftoa_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005875E8 SYMBOL
// __cftof2_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005876DD SYMBOL
// __cftof_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587796 SYMBOL
// __cftog_l

// cvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058788E SYMBOL
// __cfltcvt_l

// cmiscdat.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587935 SYMBOL
// __initp_misc_cfltcvt_tab

// fp8.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587954 SYMBOL
// __setdefaultprecision

// testfdiv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058797D SYMBOL
// __ms_p5_test_fdiv

// testfdiv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005879B9 SYMBOL
// __ms_p5_mp_test_fdiv

// util.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005879E2 SYMBOL
// __set_exp

// util.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587A0C SYMBOL
// __decomp

// fpexcept.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587ABB SYMBOL
// __raise_exc_ex

// fpexcept.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587D95 SYMBOL
// __raise_exc

// fpexcept.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587DB6 SYMBOL
// __handle_exc

// fpexcept.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587F97 SYMBOL
// __set_errno_from_matherr

// fpctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587FBF SYMBOL
// __statfp

// fpctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587FCA SYMBOL
// __clrfp

// fpctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587FD6 SYMBOL
// __ctrlfp

// fpctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00587FFD SYMBOL
// __set_statfp

// fpctrl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588053 SYMBOL
// ___set_fpsr_sse2

// mathfcns.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005880C5 SYMBOL
// __sse2_mathfcns_init

// atan_pentium4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005880E0 SYMBOL
// __CIatan_pentium4

// 87disp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005883D0 SYMBOL
// __trandisp1

// 87disp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588437 SYMBOL
// __trandisp2

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005885A0 SYMBOL
// __twoToTOS

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005885B5 SYMBOL
// __load_CW

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005885CC SYMBOL
// __convertTOStoQNaN

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005885E5 SYMBOL
// __fload_withFB

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588628 SYMBOL
// __checkTOS_withFB

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058863E SYMBOL
// __fast_exit

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058864B SYMBOL
// __math_exit

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588675 SYMBOL
// __check_overflow_exit

// common.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588689 SYMBOL
// __check_range_exit

// genexcep.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588730 SYMBOL
// __startTwoArgErrorHandling

// genexcep.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588747 SYMBOL
// __startOneArgErrorHandling

// tan_pentium4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588790 SYMBOL
// __CItan_pentium4

// cos_pentium4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005889F0 SYMBOL
// __CIcos_pentium4

// sin_pentium4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588BA0 SYMBOL
// __CIsin_pentium4

// tzset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00588D68 SYMBOL
// __tzset_nolock

// tzset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005890B1 SYMBOL
// _cvtdate

// tzset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005892A6 SYMBOL
// __isindst_nolock

// tzset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058947C SYMBOL
// ___tzset

// tzset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005894CB SYMBOL
// __isindst

// gmtime64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058950C SYMBOL
// __gmtime64_s

// timeset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589748 SYMBOL
// __get_daylight

// timeset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058977C SYMBOL
// __get_dstbias

// timeset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005897B0 SYMBOL
// __get_timezone

// dosmap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005897FC SYMBOL
// __get_errno_from_oserr

// dosmap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589837 SYMBOL
// __errno

// dosmap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058984A SYMBOL
// ___doserrno

// dosmap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058985D SYMBOL
// __dosmaperr

// llrem.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589880 SYMBOL
// __allrem

// gmtime.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589932 SYMBOL
// ___getgmtimebuf

// ulldiv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589980 SYMBOL
// __aulldiv

// p4_memset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005899E8 SYMBOL
// _fastzero_I

// p4_memset.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589A3F SYMBOL
// __VEC_memzero

// _flsbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589ACE SYMBOL
// __flsbuf

// outputp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589C2E SYMBOL
// _write_char

// outputp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589C61 SYMBOL
// _write_multi_char

// outputp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589C85 SYMBOL
// _write_string

// output.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00589CCF SYMBOL
// __output_l

// gs_report.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058A663 SYMBOL
// ___report_gsfailure

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058A767 SYMBOL
// ?CPtoLCID@@YAHH@Z

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058A796 SYMBOL
// ?setSBCS@@YAXPAUthreadmbcinfostruct@@@Z

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058A7EB SYMBOL
// ?setSBUpLow@@YAXPAUthreadmbcinfostruct@@@Z

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058A975 SYMBOL
// ___updatetmbcinfo

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AA19 SYMBOL
// ?getSystemCP@@YAHH@Z

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AA93 SYMBOL
// __setmbcp_nolock

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AC6C SYMBOL
// __setmbcp

// mbctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AE06 SYMBOL
// ___initmbctable

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AE24 SYMBOL
// __use_encode_pointer

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AE90 SYMBOL
// __encode_pointer

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AEFE SYMBOL
// __encoded_null

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AF07 SYMBOL
// __decode_pointer

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AF7E SYMBOL
// ___set_flsgetvalue

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AFB0 SYMBOL
// __mtterm

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058AFED SYMBOL
// __initptd

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B0AC SYMBOL
// __getptd_noexit

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B123 SYMBOL
// __getptd

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B13B SYMBOL
// __freefls@4

// tidtable.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B25C SYMBOL
// __mtinit

// msize.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B3E0 SYMBOL
// __msize

// sehprolg4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B484 SYMBOL
// __SEH_prolog4

// sehprolg4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B4C9 SYMBOL
// __SEH_epilog4

// chandler4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B4E0 SYMBOL
// __except_handler4

// heapinit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B676 SYMBOL
// ___heap_select

// heapinit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B6D1 SYMBOL
// __heap_init

// mlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B72B SYMBOL
// __mtinitlocks

// mlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B774 SYMBOL
// __mtdeletelocks

// mlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B7C9 SYMBOL
// __unlock

// mlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B7DE SYMBOL
// __mtinitlocknum

// mlock.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B8A1 SYMBOL
// __lock

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B8D2 SYMBOL
// ___sbh_heap_init

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B91A SYMBOL
// ___sbh_find_block

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058B945 SYMBOL
// ___sbh_free_block

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058BC59 SYMBOL
// ___sbh_alloc_new_region

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058BD09 SYMBOL
// ___sbh_alloc_new_group

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058BE0F SYMBOL
// ___sbh_resize_block

// sbheap.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C0EE SYMBOL
// ___sbh_alloc_block

// _wctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C3D1 SYMBOL
// __isleadbyte_l

// _wctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C407 SYMBOL
// _isleadbyte

// isctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C415 SYMBOL
// __isctype_l

// fileno.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C4CB SYMBOL
// __fileno

// _freebuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C4F8 SYMBOL
// __freebuf

// _file.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C524 SYMBOL
// ___iob_func

// _file.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C5DB SYMBOL
// ___endstdio

// _file.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C5FB SYMBOL
// __lock_file

// _file.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C637 SYMBOL
// __lock_file2

// _file.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C665 SYMBOL
// __unlock_file

// _file.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C69B SYMBOL
// __unlock_file2

// _filbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C6C5 SYMBOL
// __filbuf

// crt0msg.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C7E5 SYMBOL
// __NMSG_WRITE

// crt0msg.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C985 SYMBOL
// __FF_MSGBANNER

// handler.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C9BE SYMBOL
// __initp_heap_handler

// handler.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058C9C8 SYMBOL
// __callnewh

// _open.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058CC3E SYMBOL
// __openfile

// stream.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058CEDE SYMBOL
// __getstream

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D014 SYMBOL
// __local_unwind4

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D0A4 SYMBOL
// __unwind_handler4

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D0EA SYMBOL
// __seh_longjmp_unwind4@4

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D106 SYMBOL
// @_EH4_CallFilterFunc@8

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D11D SYMBOL
// @_EH4_TransferToHandler@8

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D136 SYMBOL
// @_EH4_GlobalUnwind@4

// exsup4.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D150 SYMBOL
// @_EH4_LocalUnwind@16

// woutput.obj
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058D597 SYMBOL
// LIBRARY: STRONGHOLDCRUSADER 0x0058D167 SYMBOL
// _write_char

// woutputs.obj
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058D5BC SYMBOL
// LIBRARY: STRONGHOLDCRUSADER 0x0058D18C SYMBOL
// _write_multi_char

// woutputp.obj
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058D5E1 SYMBOL
// LIBRARY: STRONGHOLDCRUSADER 0x0058D1B1 SYMBOL
// _write_string

// woutput.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058D200 SYMBOL
// __woutput_l

// _filwbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DB10 SYMBOL
// __filwbuf

// mbtowc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DC42 SYMBOL
// __mbtowc_l

// mbtowc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DD55 SYMBOL
// _mbtowc

// _sftbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DD6C SYMBOL
// __stbuf

// _sftbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DE02 SYMBOL
// __ftbuf

// towlower.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DE31 SYMBOL
// __towlower_l

// wcstol.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058DEDE SYMBOL
// ?wcstoxl@@YAKPAUlocaleinfo_struct@@PB_WPAPB_WHH@Z

// wcstol.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E0D5 SYMBOL
// _wcstol

// strcpy_s.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E0FE SYMBOL
// _strcpy_s

// strcmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E1E0 SYMBOL
// _strcmp

// osfinfo.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E2E5 SYMBOL
// __free_osfhnd

// osfinfo.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E366 SYMBOL
// __get_osfhandle

// osfinfo.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E3D7 SYMBOL
// ___lock_fhandle

// osfinfo.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E477 SYMBOL
// __unlock_fhandle

// lseeki64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E633 SYMBOL
// __lseeki64_nolock

// lseeki64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E6B6 SYMBOL
// __lseeki64

// open.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058E7CF SYMBOL
// __tsopen_nolock

// open.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058EF28 SYMBOL
// __sopen_helper

// open.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058EFF4 SYMBOL
// __sopen_s

// wopen.obj
// LIBRARY: STRONGHOLDCRUSADEREXTREME 0x0058F442 SYMBOL
// LIBRARY: STRONGHOLDCRUSADER 0x0058F012 SYMBOL
// __tsopen_nolock

// wopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F76C SYMBOL
// __wsopen_helper

// wopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F838 SYMBOL
// __wsopen_s

// strlen_s.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F856 SYMBOL
// _strnlen

// alloca16.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F870 SYMBOL
// __alloca_probe_16

// putwch.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F89C SYMBOL
// __putwch_nolock

// isatty.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F95E SYMBOL
// __isatty

// p4_memcpy.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058F9BC SYMBOL
// _fastcopy_I

// p4_memcpy.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FA43 SYMBOL
// __VEC_memcpy

// dbghook.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FB26 SYMBOL
// __crt_debugger_hook

// hooks.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FB2E SYMBOL
// ?terminate@@YAXXZ

// hooks.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FB67 SYMBOL
// ?unexpected@@YAXXZ

// hooks.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FB7A SYMBOL
// ?_inconsistency@@YAXXZ

// hooks.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FBB1 SYMBOL
// __initp_eh_hooks

// lowhelpr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FBD0 SYMBOL
// __CallSettingFrame@12

// _getbuf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FC1C SYMBOL
// __getbuf

// commit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FC60 SYMBOL
// __commit

// ftelli64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0058FD41 SYMBOL
// __ftelli64_nolock

// ftelli64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059001B SYMBOL
// __ftelli64

// fseeki64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590065 SYMBOL
// __fseeki64_nolock

// fseeki64.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005900FE SYMBOL
// __fseeki64

// _strnicm.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590150 SYMBOL
// ___ascii_strnicmp

// strtol.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005901B1 SYMBOL
// ?strtoxl@@YAKPAUlocaleinfo_struct@@PBDPAPBDHH@Z

// pesect.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590450 SYMBOL
// __ValidateImageBase

// pesect.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590480 SYMBOL
// __FindPESection

// pesect.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005904D0 SYMBOL
// __IsNonwritableInCurrentImage

// winxfltr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059058B SYMBOL
// __XcptFilter

// winsig.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005906E9 SYMBOL
// __initp_misc_winsig

// winsig.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590702 SYMBOL
// _siglookup

// winsig.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590736 SYMBOL
// ___get_sigabrt

// winsig.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590743 SYMBOL
// _raise

// rand_s.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005908F3 SYMBOL
// __initp_misc_rand_s

// inithelp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005908FD SYMBOL
// ___getlocaleinfo

// inithelp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590A57 SYMBOL
// __initp_misc_purevirt

// initcrit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590A61 SYMBOL
// __initp_misc_initcrit

// initcrit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590A6B SYMBOL
// ___crtInitCritSecNoSpinCount@8

// initcrit.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590A7B SYMBOL
// ___crtInitCritSecAndSpinCount

// unhandld.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590B40 SYMBOL
// ?__CxxUnhandledExceptionFilter@@YGJPAU_EXCEPTION_POINTERS@@@Z

// unhandld.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590B7D SYMBOL
// ___CxxSetUnhandledExceptionFilter

// wincmdln.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590B8B SYMBOL
// __wincmdln

// stdenvp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590BE8 SYMBOL
// __setenvp

// stdargv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590CC3 SYMBOL
// _parse_cmdline

// stdargv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590E5B SYMBOL
// __setargv

// a_env.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00590F14 SYMBOL
// ___crtGetEnvironmentStringsA

// gs_support.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591049 SYMBOL
// ___security_init_cookie

// convrtcp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005910DD SYMBOL
// ___ansicp

// convrtcp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591124 SYMBOL
// ___convertcp

// a_str.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005912D6 SYMBOL
// ?__crtGetStringTypeA_stat@@YAHPAUlocaleinfo_struct@@KPBDHPAGHHH@Z

// a_str.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059148E SYMBOL
// ___crtGetStringTypeA

// calloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005914CE SYMBOL
// __calloc_impl

// realloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005915EC SYMBOL
// _realloc

// realloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591807 SYMBOL
// __recalloc

// inittime.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591880 SYMBOL
// __get_lc_time

// inittime.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591C99 SYMBOL
// ___free_lc_time

// inittime.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591E29 SYMBOL
// ___init_time

// initnum.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591E9C SYMBOL
// ___free_lconv_num

// initnum.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00591EDC SYMBOL
// ___init_numeric

// initmon.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005920A4 SYMBOL
// ___free_lconv_mon

// initmon.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059212D SYMBOL
// ___init_monetary

// matherr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005923F1 SYMBOL
// __matherr

// strcat_s.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005923F4 SYMBOL
// _strcat_s

// strcspn.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592470 SYMBOL
// _strcspn

// strncpy_s.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005924B6 SYMBOL
// _strncpy_s

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592569 SYMBOL
// _TranslateName

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005925C9 SYMBOL
// _ProcessCodePage

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592640 SYMBOL
// _TestDefaultCountry

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059265E SYMBOL
// _LcidFromHexString

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592690 SYMBOL
// _GetPrimaryLen

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005926AB SYMBOL
// _CountryEnumProc@4

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592741 SYMBOL
// _TestDefaultLanguage

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005927B3 SYMBOL
// _LangCountryEnumProc@4

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592983 SYMBOL
// _LanguageEnumProc@4

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592A42 SYMBOL
// _GetLcidFromLangCountry

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592AA7 SYMBOL
// _GetLcidFromLanguage

// getqloc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592AE3 SYMBOL
// ___get_qualified_locale

// memcmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00592CC6 SYMBOL
// _memcmp

// strncmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594346 SYMBOL
// _strncmp

// strpbrk.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594410 SYMBOL
// _strpbrk

// wcslen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594450 SYMBOL
// _wcslen

// _wopen.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594466 SYMBOL
// __wopenfile

// validate.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005946F2 SYMBOL
// ?_ValidateExecute@@YAHP6GHXZ@Z

// strrchr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594700 SYMBOL
// _strrchr

// atodbl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059472D SYMBOL
// __atodbl_l

// atodbl.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005947D3 SYMBOL
// __atoflt_l

// _fptostr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594879 SYMBOL
// __fptostr

// cfout.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594936 SYMBOL
// ___dtold

// cfout.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005949F1 SYMBOL
// __fltout2

// lldvrm.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594A80 SYMBOL
// __alldvrm

// ullshr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594B60 SYMBOL
// __aullshr

// crt0fp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594B7F SYMBOL
// __fptrap

// contrlfp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594B88 SYMBOL
// __controlfp_s

// cpu_disp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594BF2 SYMBOL
// _has_osfxsr_set

// cpu_disp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594C42 SYMBOL
// __get_sse2_info

// libm_error.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594CAF SYMBOL
// ___libm_error_support

// 87except.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00594F5F SYMBOL
// __87except

// getenv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059505B SYMBOL
// __getenv_helper_nolock

// printf.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005950DC SYMBOL
// __get_printf_count_output

// wctomb.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005950F2 SYMBOL
// __wctomb_s_l

// wctomb.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595251 SYMBOL
// _wctomb_s

// ulldvrm.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595270 SYMBOL
// __aulldvrm

// iswctype.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595305 SYMBOL
// __iswctype_l

// closeall.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595387 SYMBOL
// __fcloseall

// crtmbox.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595426 SYMBOL
// ___crtMessageBoxA

// errmode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005955E3 SYMBOL
// __set_error_mode

// mbsicmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595629 SYMBOL
// __mbsicmp_l

// mbsicmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595843 SYMBOL
// __mbsicmp

// mbsnbcmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595856 SYMBOL
// __mbsnbcmp_l

// mbsnbcmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005959BF SYMBOL
// __mbsnbcmp

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005959D8 SYMBOL
// __global_unwind2

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005959F8 SYMBOL
// __unwind_handler

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595A3D SYMBOL
// __local_unwind2

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595AC1 SYMBOL
// __abnormal_termination

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595AE4 SYMBOL
// __NLG_Notify1

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595AED SYMBOL
// __NLG_Notify

// exsup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595B0C SYMBOL
// __NLG_Call

// w_map.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595CED SYMBOL
// ?__crtLCMapStringW_stat@@YAHPAUlocaleinfo_struct@@KKPB_WHPA_WHH@Z

// w_map.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595F4E SYMBOL
// ___crtLCMapStringW

// wchtodig.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00595F8E SYMBOL
// __wchartodigit

// chsize.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00596110 SYMBOL
// __chsize_nolock

// setmode.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005962C4 SYMBOL
// __setmode_nolock

// initcon.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005963B4 SYMBOL
// ___initconout

// initcon.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005963D3 SYMBOL
// ___termcon

// w_loc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00596400 SYMBOL
// ?__crtGetLocaleInfoW_stat@@YAHPAUlocaleinfo_struct@@KKPA_WHH@Z

// w_loc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059653B SYMBOL
// ___crtGetLocaleInfoW

// a_loc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00596576 SYMBOL
// ?__crtGetLocaleInfoA_stat@@YAHPAUlocaleinfo_struct@@KKPADHH@Z

// a_loc.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005966B3 SYMBOL
// ___crtGetLocaleInfoA

// ismbbyte.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005966EE SYMBOL
// ?x_ismbbtype_l@@YAHPAUlocaleinfo_struct@@IHH@Z

// ismbbyte.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059673F SYMBOL
// __ismbblead

// xtoas.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00596752 SYMBOL
// _xtoa_s@20

// xtoas.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059682D SYMBOL
// __itoa_s

// wcsncmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00596855 SYMBOL
// _wcsncmp

// intrncvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059688A SYMBOL
// __ld12tod

// intrncvt.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00596DCC SYMBOL
// __ld12tof

// strgtold.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059730E SYMBOL
// ___strgtold12_l

// x10fout.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005979CE SYMBOL
// _$I10_OUTPUT

// ieee87.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00598294 SYMBOL
// __hw_cw

// ieee87.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00598322 SYMBOL
// ___hw_cw_sse2

// ieee87.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005983C2 SYMBOL
// __control87

// mbsnbico.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005986C5 SYMBOL
// __mbsnbicoll_l

// mbsnbico.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005987B1 SYMBOL
// __mbsnbicoll

// wtombenv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005987C8 SYMBOL
// ___wtomb_environ

// w_str.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059885D SYMBOL
// ?__crtGetStringTypeW_stat@@YAHPAUlocaleinfo_struct@@KPB_WHPAGHH@Z

// w_str.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00598A81 SYMBOL
// ___crtGetStringTypeW

// mantold.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00598C2F SYMBOL
// ___mtold12

// a_cmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00598DFB SYMBOL
// ?__crtCompareStringA_stat@@YAHPAUlocaleinfo_struct@@KKPBDH1HH@Z

// a_cmp.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00599184 SYMBOL
// ___crtCompareStringA

// strnicol.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005991C4 SYMBOL
// __strnicoll_l

// setenv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005992BC SYMBOL
// _findenv

// setenv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00599309 SYMBOL
// _copy_environ

// setenv.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00599366 SYMBOL
// ___crtsetenv

// strdup.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005995B2 SYMBOL
// __strdup

// mbschr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00599602 SYMBOL
// __mbschr_l

// mbschr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005996BC SYMBOL
// __mbschr

// strchr.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005996E0 SYMBOL
// _strchr

// The thunks of the Microsoft Layer for Unicode functions that only the runtime calls (see the top of the file).
// thunk_kernel32_LCMapStringW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059979E SYMBOL
// _kernel32_LCMapStringW_Thunk@0

// thunk_kernel32_GetCPInfo.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005997C3 SYMBOL
// _kernel32_GetCPInfo_Thunk@0

// thunk_kernel32_IsValidCodePage.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005997E8 SYMBOL
// _kernel32_IsValidCodePage_Thunk@0

// thunk_kernel32_CreateFileW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059980D SYMBOL
// _kernel32_CreateFileW_Thunk@0

// thunk_kernel32_WriteConsoleW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00599832 SYMBOL
// _kernel32_WriteConsoleW_Thunk@0

// thunk_kernel32_FreeEnvironmentStringsW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x00599857 SYMBOL
// _kernel32_FreeEnvironmentStringsW_Thunk@0

// thunk_kernel32_GetEnvironmentStringsW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059987C SYMBOL
// _kernel32_GetEnvironmentStringsW_Thunk@0

// thunk_kernel32_GetStringTypeW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005998A1 SYMBOL
// _kernel32_GetStringTypeW_Thunk@0

// thunk_kernel32_GetLocaleInfoW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005998C6 SYMBOL
// _kernel32_GetLocaleInfoW_Thunk@0

// thunk_kernel32_CompareStringW.obj
// LIBRARY: STRONGHOLDCRUSADER 0x005998EB SYMBOL
// _kernel32_CompareStringW_Thunk@0

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059A076 SYMBOL
// __unwindfunclet$??1_Locimp@locale@std@@MAE@XZ$1

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059A0AE SYMBOL
// __ehhandler$?_Init@locale@std@@CAPAV_Locimp@12@XZ

// The dynamic initializers of two of the C++ library's static objects, among the game's own, and the atexit
// destructors they register. In the original they lie 0xAD8 (0x0059CCFC to 0x0059D7D4) and 0xACA (0x0059CD1E to
// 0x0059D7E8) apart. (Each of xlock.obj and iosptrs.obj also has a
// ??__Einitlocks@std@@YAXXZ, at 0x0059CCE6 and 0x0059CD08 in the original: one name for two functions.)
// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059CCFC SYMBOL
// ??__Eclassic_locale@std@@YAXXZ

// iosptrs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059CD1E SYMBOL
// ??__Einit_atexit@@YAXXZ

// locale0.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059D7D4 SYMBOL
// ??__Fclassic_locale@std@@YAXXZ

// iosptrs.obj
// LIBRARY: STRONGHOLDCRUSADER 0x0059D7E8 SYMBOL
// ??__Finit_atexit@@YAXXZ

// The runtime's data, paired the same way: an address the original uses where our runtime function uses the variable.

// GLOBAL: STRONGHOLDCRUSADER 0x005AC148
// std::_BADOFF

// GLOBAL: STRONGHOLDCRUSADER 0x005AC228
// _FPinit

// GLOBAL: STRONGHOLDCRUSADER 0x005ACBCC
// _pDestructExceptionObject

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACD50
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD00
// _mexp

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACD60
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD10
// _mabs

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACD80
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD30
// _d1400

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACD90
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD40
// _d1213

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACDA0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD50
// _d1011

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACDB0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD60
// _d89

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACDC0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD70
// _d67

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACDD0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD80
// _d45

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACDE0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACD90
// _d23

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACDF0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACDA0
// _d01

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE00
// GLOBAL: STRONGHOLDCRUSADER 0x005ACDB0
// _p60

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE10
// GLOBAL: STRONGHOLDCRUSADER 0x005ACDC0
// _p45

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE20
// GLOBAL: STRONGHOLDCRUSADER 0x005ACDD0
// _p23

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE30
// GLOBAL: STRONGHOLDCRUSADER 0x005ACDE0
// _p01

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE40
// GLOBAL: STRONGHOLDCRUSADER 0x005ACDF0
// _cntshf

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE50
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE00
// _onen

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE58
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE08
// _one

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE60
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE10
// _cnst8

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE68
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE18
// _in3

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE70
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE20
// _in2

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE78
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE28
// _in1

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE80
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE30
// _in0

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE88
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE38
// _in

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE90
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE40
// _minval

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACE98
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE48
// libm_small

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACEA0
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE50
// One

// GLOBAL: STRONGHOLDCRUSADER 0x005ACE58
// _DEFAULT_CW_in_mem

// GLOBAL: STRONGHOLDCRUSADER 0x005ACE5A
// _pi_by_2_to_61

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACEB4
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE64
// DblMax

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACEBC
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE6C
// DblMin

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACEC4
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE74
// IeeeAdjO

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACECC
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE7C
// IeeeAdjU

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005ACED4
// GLOBAL: STRONGHOLDCRUSADER 0x005ACE84
// _infinity

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005AE540
// GLOBAL: STRONGHOLDCRUSADER 0x005AE4F0
// QQ_2

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005AE550
// GLOBAL: STRONGHOLDCRUSADER 0x005AE500
// MASK_35

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x005AF6C0
// GLOBAL: STRONGHOLDCRUSADER 0x005AF670
// ALL_ONES

// GLOBAL: STRONGHOLDCRUSADER 0x005B3844
// __TI3?AVlength_error@std@@

// GLOBAL: STRONGHOLDCRUSADER 0x005B38F4
// __TI3?AVout_of_range@std@@

// GLOBAL: STRONGHOLDCRUSADER 0x00B93208
// m_rgDLLMap

// pklib's tables: crc32.obj, implode.obj and explode.obj each have their own (dependencies/pklib).

// GLOBAL: STRONGHOLDCRUSADER 0x00B93368
// _crc_table

// GLOBAL: STRONGHOLDCRUSADER 0x00B93768
// _implode_DistBits

// GLOBAL: STRONGHOLDCRUSADER 0x00B937A8
// _implode_DistCode

// GLOBAL: STRONGHOLDCRUSADER 0x00B937E8
// _implode_ExLenBits

// GLOBAL: STRONGHOLDCRUSADER 0x00B937F8
// _implode_LenBits

// GLOBAL: STRONGHOLDCRUSADER 0x00B93808
// _implode_LenCode

// GLOBAL: STRONGHOLDCRUSADER 0x00B93818
// _implode_ChBitsAsc

// GLOBAL: STRONGHOLDCRUSADER 0x00B93918
// _implode_ChCodeAsc

// GLOBAL: STRONGHOLDCRUSADER 0x00B93BE0
// _explode_DistBits

// GLOBAL: STRONGHOLDCRUSADER 0x00B93C20
// _explode_DistCode

// GLOBAL: STRONGHOLDCRUSADER 0x00B93C60
// _explode_ExLenBits

// GLOBAL: STRONGHOLDCRUSADER 0x00B93C70
// _explode_LenBase

// GLOBAL: STRONGHOLDCRUSADER 0x00B93C90
// _explode_LenBits

// GLOBAL: STRONGHOLDCRUSADER 0x00B93CA0
// _explode_LenCode

// GLOBAL: STRONGHOLDCRUSADER 0x00B93CB0
// _explode_ChBitsAsc

// GLOBAL: STRONGHOLDCRUSADER 0x00B93DB0
// _explode_ChCodeAsc

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B942E4
// GLOBAL: STRONGHOLDCRUSADER 0x00B94154
// atcount_cdecl

// GLOBAL: STRONGHOLDCRUSADER 0x00B941C0
// _HUGE

// GLOBAL: STRONGHOLDCRUSADER 0x00B94220
// __security_cookie

// GLOBAL: STRONGHOLDCRUSADER 0x00B94224
// __security_cookie_complement

// GLOBAL: STRONGHOLDCRUSADER 0x00B94360
// _aexit_rtn

// GLOBAL: STRONGHOLDCRUSADER 0x00B94364
// __app_type

// GLOBAL: STRONGHOLDCRUSADER 0x00B9436C
// _pwctype

// GLOBAL: STRONGHOLDCRUSADER 0x00B94398
// __abort_behavior

// GLOBAL: STRONGHOLDCRUSADER 0x00B9439C
// _cfltcvt_tab

// GLOBAL: STRONGHOLDCRUSADER 0x00B943C8
// _d_inf

// GLOBAL: STRONGHOLDCRUSADER 0x00B943D8
// _d_max

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B94668
// GLOBAL: STRONGHOLDCRUSADER 0x00B944D8
// over

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B94674
// GLOBAL: STRONGHOLDCRUSADER 0x00B944E4
// under

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B94680
// GLOBAL: STRONGHOLDCRUSADER 0x00B944F0
// __DAZ_ENABLED

// GLOBAL: STRONGHOLDCRUSADER 0x00B94500
// _indefinite

// GLOBAL: STRONGHOLDCRUSADER 0x00B9450A
// _piby2

// GLOBAL: STRONGHOLDCRUSADER 0x00B94548
// _timezone

// GLOBAL: STRONGHOLDCRUSADER 0x00B9454C
// _daylight

// GLOBAL: STRONGHOLDCRUSADER 0x00B94550
// _dstbias

// GLOBAL: STRONGHOLDCRUSADER 0x00B94750
// __nullstring

// GLOBAL: STRONGHOLDCRUSADER 0x00B94754
// __wnullstring

// GLOBAL: STRONGHOLDCRUSADER 0x00B94B80
// __ptmbcinfo

// GLOBAL: STRONGHOLDCRUSADER 0x00B94C78
// __globallocalestatus

// GLOBAL: STRONGHOLDCRUSADER 0x00B94D60
// __ptlocinfo

// GLOBAL: STRONGHOLDCRUSADER 0x00B94D70
// __flsindex

// GLOBAL: STRONGHOLDCRUSADER 0x00B94D74
// __getvalueindex

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B953B0
// GLOBAL: STRONGHOLDCRUSADER 0x00B95220
// use_w

// GLOBAL: STRONGHOLDCRUSADER 0x00B952A8
// _First_FPE_Indx

// GLOBAL: STRONGHOLDCRUSADER 0x00B952AC
// _Num_FPE

// GLOBAL: STRONGHOLDCRUSADER 0x00B952B4
// _XcptActTabCount

// GLOBAL: STRONGHOLDCRUSADER 0x00B95378
// __lconv_c

// GLOBAL: STRONGHOLDCRUSADER 0x00B953C0
// _matherr_flag

// GLOBAL: STRONGHOLDCRUSADER 0x00B95440
// _coninpfh

// GLOBAL: STRONGHOLDCRUSADER 0x00B95444
// _confh

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B955D8
// GLOBAL: STRONGHOLDCRUSADER 0x00B95448
// DoubleFormat

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x00B955F0
// GLOBAL: STRONGHOLDCRUSADER 0x00B95460
// FloatFormat

// GLOBAL: STRONGHOLDCRUSADER 0x00B95740
// kernel32_CompareStringW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95744
// kernel32_CreateFileW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95748
// kernel32_FreeEnvironmentStringsW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B9574C
// kernel32_GetCPInfo_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95750
// kernel32_GetEnvironmentStringsW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95754
// kernel32_GetLocaleInfoW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95758
// kernel32_GetProcAddress_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B9575C
// kernel32_GetShortPathNameW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95760
// kernel32_GetStringTypeW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95764
// kernel32_IsValidCodePage_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95768
// kernel32_LCMapStringW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B9576C
// kernel32_MultiByteToWideChar_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95770
// kernel32_WideCharToMultiByte_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95774
// kernel32_WriteConsoleW_Ptr

// GLOBAL: STRONGHOLDCRUSADER 0x00B95778
// user32_SetWindowLongA_Ptr

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F64838
// GLOBAL: STRONGHOLDCRUSADER 0x02427478
// UniPlatform

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F648A4
// GLOBAL: STRONGHOLDCRUSADER 0x024274E4
// _Fac_head

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F648A8
// GLOBAL: STRONGHOLDCRUSADER 0x024274E8
// global_locale

// GLOBAL: STRONGHOLDCRUSADER 0x024274EC
// std::locale::_Locimp::_Clocptr

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F648C4
// GLOBAL: STRONGHOLDCRUSADER 0x02427504
// classic_locale

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F648CC
// GLOBAL: STRONGHOLDCRUSADER 0x0242750C
// registered

// GLOBAL: STRONGHOLDCRUSADER 0x0242759C
// __fastflag

// GLOBAL: STRONGHOLDCRUSADER 0x024275A0
// _adjust_fdiv

// GLOBAL: STRONGHOLDCRUSADER 0x024275A4
// __pInvalidArgHandler

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F64974
// GLOBAL: STRONGHOLDCRUSADER 0x024275B4
// S1

// GLOBAL: STRONGHOLDCRUSADER 0x024275BC
// _osplatform

// GLOBAL: STRONGHOLDCRUSADER 0x024275C8
// _winmajor

// GLOBAL: STRONGHOLDCRUSADER 0x024275D0
// __argc

// GLOBAL: STRONGHOLDCRUSADER 0x024275D4
// __argv

// GLOBAL: STRONGHOLDCRUSADER 0x024275DC
// _environ

// GLOBAL: STRONGHOLDCRUSADER 0x024275E0
// __initenv

// GLOBAL: STRONGHOLDCRUSADER 0x024275E4
// _wenviron

// GLOBAL: STRONGHOLDCRUSADER 0x024275EC
// _pgmptr

// GLOBAL: STRONGHOLDCRUSADER 0x024275F4
// _exitflag

// GLOBAL: STRONGHOLDCRUSADER 0x02427600
// _aenvptr

// GLOBAL: STRONGHOLDCRUSADER 0x02427608
// __error_mode

// GLOBAL: STRONGHOLDCRUSADER 0x02427610
// _maxwait

// GLOBAL: STRONGHOLDCRUSADER 0x02427614
// __locale_changed

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F64A8C
// GLOBAL: STRONGHOLDCRUSADER 0x024276CC
// first_time

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F64AE0
// GLOBAL: STRONGHOLDCRUSADER 0x02427720
// DebuggerWasPresent

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F64AE8
// GLOBAL: STRONGHOLDCRUSADER 0x02427728
// GS_ContextRecord

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F64DB4
// GLOBAL: STRONGHOLDCRUSADER 0x024279F4
// fSystemSet

// GLOBAL: STRONGHOLDCRUSADER 0x02427A04
// __mbcodepage

// GLOBAL: STRONGHOLDCRUSADER 0x02427A08
// __ismbcodepage

// GLOBAL: STRONGHOLDCRUSADER 0x02427A0C
// __mblcid

// GLOBAL: STRONGHOLDCRUSADER 0x02427A30
// gpFlsAlloc

// GLOBAL: STRONGHOLDCRUSADER 0x02427A34
// gpFlsGetValue

// GLOBAL: STRONGHOLDCRUSADER 0x02427A38
// gpFlsSetValue

// GLOBAL: STRONGHOLDCRUSADER 0x02427A3C
// gpFlsFree

// GLOBAL: STRONGHOLDCRUSADER 0x02427A40
// _crtheap

// GLOBAL: STRONGHOLDCRUSADER 0x02427B98
// __sbh_pHeaderDefer

// GLOBAL: STRONGHOLDCRUSADER 0x02427B9C
// _cflush

// GLOBAL: STRONGHOLDCRUSADER 0x02427EB4
// _pnhHeap

// GLOBAL: STRONGHOLDCRUSADER 0x02427EB8
// _newmode

// GLOBAL: STRONGHOLDCRUSADER 0x02427ECC
// __pInconsistency

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F65290
// GLOBAL: STRONGHOLDCRUSADER 0x02427ED0
// ctrlc_action

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F65294
// GLOBAL: STRONGHOLDCRUSADER 0x02427ED4
// ctrlbreak_action

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F65298
// GLOBAL: STRONGHOLDCRUSADER 0x02427ED8
// abort_action

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F6529C
// GLOBAL: STRONGHOLDCRUSADER 0x02427EDC
// term_action

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F652A4
// GLOBAL: STRONGHOLDCRUSADER 0x02427EE4
// g_pfnRtlGenRandom

// GLOBAL: STRONGHOLDCRUSADER 0x02427EF0
// __pPurecall

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F652B4
// GLOBAL: STRONGHOLDCRUSADER 0x02427EF4
// __pfnInitCritSecAndSpinCount

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653C0
// GLOBAL: STRONGHOLDCRUSADER 0x02428000
// f_use

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653D0
// GLOBAL: STRONGHOLDCRUSADER 0x02428010
// _pmatherr_set

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653D4
// GLOBAL: STRONGHOLDCRUSADER 0x02428014
// __enable_percent_n

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653D8
// GLOBAL: STRONGHOLDCRUSADER 0x02428018
// pfnMessageBox

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653DC
// GLOBAL: STRONGHOLDCRUSADER 0x0242801C
// pfnGetActiveWindow

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653E0
// GLOBAL: STRONGHOLDCRUSADER 0x02428020
// pfnGetLastActivePopup

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653E4
// GLOBAL: STRONGHOLDCRUSADER 0x02428024
// pfnGetProcessWindowStation

// GLOBAL: STRONGHOLDCRUSADEREXTREME 0x02F653E8
// GLOBAL: STRONGHOLDCRUSADER 0x02428028
// pfnGetUserObjectInformation

// GLOBAL: STRONGHOLDCRUSADER 0x0242802C
// _commode

// GLOBAL: STRONGHOLDCRUSADER 0x02428084
// Unicows_CompareStringW

// GLOBAL: STRONGHOLDCRUSADER 0x02428088
// Unicows_GetLocaleInfoW

// GLOBAL: STRONGHOLDCRUSADER 0x0242808C
// Unicows_GetStringTypeW

// GLOBAL: STRONGHOLDCRUSADER 0x02428090
// Unicows_GetEnvironmentStringsW

// GLOBAL: STRONGHOLDCRUSADER 0x02428094
// Unicows_FreeEnvironmentStringsW

// GLOBAL: STRONGHOLDCRUSADER 0x02428098
// Unicows_WriteConsoleW

// GLOBAL: STRONGHOLDCRUSADER 0x0242809C
// Unicows_CreateFileW

// GLOBAL: STRONGHOLDCRUSADER 0x024280A0
// Unicows_IsValidCodePage

// GLOBAL: STRONGHOLDCRUSADER 0x024280A4
// Unicows_GetCPInfo

// GLOBAL: STRONGHOLDCRUSADER 0x024280A8
// Unicows_LCMapStringW

// GLOBAL: STRONGHOLDCRUSADER 0x024280AC
// _PfnLoadUnicows

// GLOBAL: STRONGHOLDCRUSADER 0x024280B0
// Unicows_GetShortPathNameW

// GLOBAL: STRONGHOLDCRUSADER 0x024280B4
// Unicows_SetWindowLongA

// GLOBAL: STRONGHOLDCRUSADER 0x024280B8
// Unicows_GetProcAddress

// GLOBAL: STRONGHOLDCRUSADER 0x024280BC
// Unicows_MultiByteToWideChar

// GLOBAL: STRONGHOLDCRUSADER 0x024280C0
// Unicows_WideCharToMultiByte

// GLOBAL: STRONGHOLDCRUSADER 0x024280C4
// _pmatherr

// GLOBAL: STRONGHOLDCRUSADER 0x024280C8
// _debugger_hook_dummy

// GLOBAL: STRONGHOLDCRUSADER 0x024280CC
// _nhandle

// GLOBAL: STRONGHOLDCRUSADER 0x024280E0
// __pioinfo

// GLOBAL: STRONGHOLDCRUSADER 0x024281E0
// __piob

// GLOBAL: STRONGHOLDCRUSADER 0x02429200
// _nstream

// GLOBAL: STRONGHOLDCRUSADER 0x02429204
// __sbh_cntHeaderList

// GLOBAL: STRONGHOLDCRUSADER 0x02429208
// __sbh_pHeaderList

// GLOBAL: STRONGHOLDCRUSADER 0x0242920C
// __sbh_threshold

// GLOBAL: STRONGHOLDCRUSADER 0x02429210
// __sbh_pHeaderScan

// GLOBAL: STRONGHOLDCRUSADER 0x02429214
// __sbh_sizeHeaderList

// GLOBAL: STRONGHOLDCRUSADER 0x02429218
// __sbh_indGroupDefer

// GLOBAL: STRONGHOLDCRUSADER 0x0242921C
// __active_heap

// GLOBAL: STRONGHOLDCRUSADER 0x02429220
// __use_sse2_mathfcns

// GLOBAL: STRONGHOLDCRUSADER 0x02429224
// __sse2_available

// GLOBAL: STRONGHOLDCRUSADER 0x02429228
// _acmdln

// GLOBAL: STRONGHOLDCRUSADER 0x0242922C
// __env_initialized

// GLOBAL: STRONGHOLDCRUSADER 0x02429230
// __onexitend

// GLOBAL: STRONGHOLDCRUSADER 0x02429234
// __onexitbegin

// GLOBAL: STRONGHOLDCRUSADER 0x02429238
// __mbctype_initialized

// GLOBAL: STRONGHOLDCRUSADER 0x0242923C
// __dyn_tls_init_callback

// The vtables of the runtime's classes whose functions are paired above.

// VTABLE: STRONGHOLDCRUSADER 0x005AC150
// class std::logic_error

// VTABLE: STRONGHOLDCRUSADER 0x005AC15C
// class std::length_error

// VTABLE: STRONGHOLDCRUSADER 0x005AC168
// class std::out_of_range

// VTABLE: STRONGHOLDCRUSADER 0x005AC140
// class std::locale::_Locimp

// VTABLE: STRONGHOLDCRUSADER 0x005AC238
// class std::exception
