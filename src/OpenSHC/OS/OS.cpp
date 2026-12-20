// The OS functions are the C runtime's own: the original links the static runtime of Visual C++ 2005 (LIBCMT), the
// same one this project builds with, and calls its functions directly. So none of them is defined here. Each name the
// game calls through OpenSHC::OS is an alternate name for the runtime function at that address (the linker uses an
// /alternatename only for a symbol nothing defines), and each address is a LIBRARY entry that reccmp pairs with the
// runtime function in our image. The C functions are paired by name: reccmp takes the alternate name as the linker
// symbol of a runtime function it is set for, so `_atexit` would not be found. The pairs were found by searching the
// original for the bytes of our image's runtime functions, with the addresses in their operands masked.
//
// The linker turns to an alternate name only when nothing else is left unresolved, so the runtime function would be
// taken from the library after all the others and lie at the end of the runtime's code. The original calls these
// functions by their own names and has them among the others, so each is also an /include: an ordinary reference of
// this object, resolved with the rest.
//
// The linker takes the runtime functions in the order of these /include directives, which follows the original's
// addresses. The runtime functions the game reaches through the compiler's code or the C++ library's inline code (the
// cookie check, operator new, the exception handler, the 64-bit division, the stream functions) have a bare /include
// at their place among them, so that they are taken in the original's order too.

// localtime() is an inline function of time.h that calls _localtime64
// LIBRARY: STRONGHOLDCRUSADER 0x0057F5FE
// _localtime64
#pragma comment(linker, "/alternatename:?_localtime@OS@OpenSHC@@YAPAUtm@@PA_J@Z=__localtime64")
#pragma comment(linker, "/include:__localtime64")

// LIBRARY: STRONGHOLDCRUSADER 0x0057F622
// _time64
#pragma comment(linker, "/alternatename:?__time64@OS@OpenSHC@@YA_JPA_J@Z=__time64")
#pragma comment(linker, "/include:__time64")

// LIBRARY: STRONGHOLDCRUSADER 0x0057F660
// memset
#pragma comment(linker, "/alternatename:?_memset@OS@OpenSHC@@YAPAXPAXHI@Z=_memset")
#pragma comment(linker, "/include:_memset")

// LIBRARY: STRONGHOLDCRUSADER 0x0057F6DA
// sprintf
#pragma comment(linker, "/alternatename:?_sprintf@OS@OpenSHC@@YAHPADPBDZZ=_sprintf")
#pragma comment(linker, "/include:_sprintf")

#pragma comment(linker, "/include:@__security_check_cookie@4")

// LIBRARY: STRONGHOLDCRUSADER 0x0057F8EE
// _stricmp
#pragma comment(linker, "/alternatename:?__stricmp@OS@OpenSHC@@YAHPBD0@Z=__stricmp")
#pragma comment(linker, "/include:__stricmp")

// LIBRARY: STRONGHOLDCRUSADER 0x0057FA62
// atexit
#pragma comment(linker, "/alternatename:?_atexit@OS@OpenSHC@@YAHP6AXXZ@Z=_atexit")
#pragma comment(linker, "/include:_atexit")

// free(); operator delete jumps to it
// LIBRARY: STRONGHOLDCRUSADER 0x0057FA74
// free
#pragma comment(linker, "/alternatename:?_free_base@OS@OpenSHC@@YAXPAX@Z=_free")
#pragma comment(linker, "/include:_free")

// LIBRARY: STRONGHOLDCRUSADER 0x0057FC19
// tolower
#pragma comment(linker, "/alternatename:?__tolower@OS@OpenSHC@@YAHH@Z=_tolower")
#pragma comment(linker, "/include:_tolower")

// LIBRARY: STRONGHOLDCRUSADER 0x0057FCB2
// fclose
#pragma comment(linker, "/alternatename:?_fclose@OS@OpenSHC@@YAHPAU_iobuf@@@Z=_fclose")
#pragma comment(linker, "/include:_fclose")

// LIBRARY: STRONGHOLDCRUSADER 0x0057FFCA
// fread
#pragma comment(linker, "/alternatename:?_fread@OS@OpenSHC@@YAIPAXIIPAU_iobuf@@@Z=_fread")
#pragma comment(linker, "/include:_fread")

// LIBRARY: STRONGHOLDCRUSADER 0x00580034
// malloc
#pragma comment(linker, "/alternatename:?_malloc@OS@OpenSHC@@YAPAXI@Z=_malloc")
#pragma comment(linker, "/include:_malloc")

// LIBRARY: STRONGHOLDCRUSADER 0x0058028F
// ftell
#pragma comment(linker, "/alternatename:?_ftell@OS@OpenSHC@@YAJPAU_iobuf@@@Z=_ftell")
#pragma comment(linker, "/include:_ftell")

// LIBRARY: STRONGHOLDCRUSADER 0x00580384
// fseek
#pragma comment(linker, "/alternatename:?_fseek@OS@OpenSHC@@YAHPAU_iobuf@@JK@Z=_fseek")
#pragma comment(linker, "/include:_fseek")

// LIBRARY: STRONGHOLDCRUSADER 0x005804CD
// fopen
#pragma comment(linker, "/alternatename:?_fopen@OS@OpenSHC@@YAPAU_iobuf@@PBD0@Z=_fopen")
#pragma comment(linker, "/include:_fopen")

// LIBRARY: STRONGHOLDCRUSADER 0x00580577
// _vswprintf
#pragma comment(linker, "/alternatename:?__vswprintf@OS@OpenSHC@@YAHPA_W0PAD@Z=__vswprintf")
#pragma comment(linker, "/include:__vswprintf")

// LIBRARY: STRONGHOLDCRUSADER 0x00580735
// fgetwc
#pragma comment(linker, "/alternatename:?_fgetwc@OS@OpenSHC@@YAGPAU_iobuf@@@Z=_fgetwc")
#pragma comment(linker, "/include:_fgetwc")

// LIBRARY: STRONGHOLDCRUSADER 0x005807A8
// fwprintf
#pragma comment(linker, "/alternatename:?_fwprintf@OS@OpenSHC@@YAHPAU_iobuf@@PB_WZZ=_fwprintf")
#pragma comment(linker, "/include:_fwprintf")

// LIBRARY: STRONGHOLDCRUSADER 0x0058099B
// fwrite
#pragma comment(linker, "/alternatename:?_fwrite@OS@OpenSHC@@YAIPAXIIPAU_iobuf@@@Z=_fwrite")
#pragma comment(linker, "/include:_fwrite")

// LIBRARY: STRONGHOLDCRUSADER 0x00580A1D
// wcsncpy
#pragma comment(linker, "/alternatename:?_wcsncpy@OS@OpenSHC@@YAPA_WPA_W0I@Z=_wcsncpy")
#pragma comment(linker, "/include:_wcsncpy")

// LIBRARY: STRONGHOLDCRUSADER 0x00580B69
// _wcsicmp
#pragma comment(linker, "/alternatename:?__wcsicmp@OS@OpenSHC@@YAHPB_W0@Z=__wcsicmp")
#pragma comment(linker, "/include:__wcsicmp")

// _wtol(), which _wtoi() below jumps to; the game calls only _wtoi()
// LIBRARY: STRONGHOLDCRUSADER 0x00580BFA
// _wtol

// _wtoi()
// LIBRARY: STRONGHOLDCRUSADER 0x00580C0B
// _wtoi
#pragma comment(linker, "/alternatename:?__wtol@OS@OpenSHC@@YAJPB_W@Z=__wtoi")
#pragma comment(linker, "/include:__wtoi")

#pragma comment(linker, "/include:??0exception@std@@QAE@XZ")

#pragma comment(linker, "/include:??_7type_info@@6B@")

// operator delete, which jumps to free()
// LIBRARY: STRONGHOLDCRUSADER 0x00580DC1 SYMBOL
// ??3@YAXPAX@Z
#pragma comment(linker, "/alternatename:?_free@OS@OpenSHC@@YAXPAX@Z=??3@YAXPAX@Z")
#pragma comment(linker, "/include:??3@YAXPAX@Z")

// LIBRARY: STRONGHOLDCRUSADER 0x00580DC6
// memcpy_s
#pragma comment(linker, "/alternatename:?_memcpy_s@OS@OpenSHC@@YAHPAXI0I@Z=_memcpy_s")
#pragma comment(linker, "/include:_memcpy_s")

#pragma comment(linker, "/include:_memmove_s")

// operator delete[], which jumps to operator delete
// LIBRARY: STRONGHOLDCRUSADER 0x00580E9C SYMBOL
// ??_V@YAXPAX@Z
#pragma comment(linker, "/alternatename:?_free_cpp@OS@OpenSHC@@YAXPAX@Z=??_V@YAXPAX@Z")
#pragma comment(linker, "/include:??_V@YAXPAX@Z")

// LIBRARY: STRONGHOLDCRUSADER 0x00580F38
// _close
#pragma comment(linker, "/alternatename:?_ucrt_close@OS@OpenSHC@@YAHH@Z=__close")
#pragma comment(linker, "/include:__close")

// LIBRARY: STRONGHOLDCRUSADER 0x005815C6
// _read
#pragma comment(linker, "/alternatename:?_ucrt_read@OS@OpenSHC@@YAHHPAXI@Z=__read")
#pragma comment(linker, "/include:__read")

// io.h's C++ overload _open(char const*, int, int); the C _open is not linked (/OPT:REF), so it has the name alone
// LIBRARY: STRONGHOLDCRUSADER 0x005816C3
// _open
#pragma comment(linker, "/alternatename:?_ucrt_open@OS@OpenSHC@@YAHPBDHH@Z=?_open@@YAHPBDHH@Z")
#pragma comment(linker, "/include:?_open@@YAHPBDHH@Z")

// LIBRARY: STRONGHOLDCRUSADER 0x005816EE
// srand
#pragma comment(linker, "/alternatename:?_srand@OS@OpenSHC@@YAXK@Z=_srand")
#pragma comment(linker, "/include:_srand")

// LIBRARY: STRONGHOLDCRUSADER 0x005816FB
// rand
#pragma comment(linker, "/alternatename:?_rand@OS@OpenSHC@@YAHXZ=_rand")
#pragma comment(linker, "/include:_rand")

// LIBRARY: STRONGHOLDCRUSADER 0x005818EB
// _strlwr
#pragma comment(linker, "/alternatename:?__strlwr@OS@OpenSHC@@YAPADPAD@Z=__strlwr")
#pragma comment(linker, "/include:__strlwr")

// LIBRARY: STRONGHOLDCRUSADER 0x00581F6F
// _write
#pragma comment(linker, "/alternatename:?_ucrt_write@OS@OpenSHC@@YAHHPBXI@Z=__write")
#pragma comment(linker, "/include:__write")

// LIBRARY: STRONGHOLDCRUSADER 0x00582050
// memcpy
#pragma comment(linker, "/alternatename:?_memcpy@OS@OpenSHC@@YAPAXPAX0I@Z=_memcpy")
#pragma comment(linker, "/include:_memcpy")

// LIBRARY: STRONGHOLDCRUSADER 0x005824CD
// toupper
#pragma comment(linker, "/alternatename:?__toupper@OS@OpenSHC@@YAHH@Z=_toupper")
#pragma comment(linker, "/include:_toupper")

#pragma comment(linker, "/include:__invalid_parameter_noinfo")

#pragma comment(linker, "/include:??2@YAPAXI@Z")

#pragma comment(linker, "/include:__CxxThrowException@8")

// LIBRARY: STRONGHOLDCRUSADER 0x005826FB
// _tell
#pragma comment(linker, "/alternatename:?_ucrt_tell@OS@OpenSHC@@YAHH@Z=__tell")
#pragma comment(linker, "/include:__tell")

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

// LIBRARY: STRONGHOLDCRUSADER 0x005835BB
// _strnicmp
#pragma comment(linker, "/alternatename:?__strnicmp@OS@OpenSHC@@YAHPBD0I@Z=__strnicmp")
#pragma comment(linker, "/include:__strnicmp")

#pragma comment(linker, "/include:_atol")

#pragma comment(linker, "/include:_strncpy")

// LIBRARY: STRONGHOLDCRUSADER 0x00583760
// memmove
#pragma comment(linker, "/alternatename:?_memmove@OS@OpenSHC@@YAPAXPAX0I@Z=_memmove")
#pragma comment(linker, "/include:_memmove")

// LIBRARY: STRONGHOLDCRUSADER 0x00583D55
// exit
#pragma comment(linker, "/alternatename:?_exit@OS@OpenSHC@@YAXH@Z=_exit")
#pragma comment(linker, "/include:_exit")
