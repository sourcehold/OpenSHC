// The C++ standard library's inline and template functions that the game's own translation units instantiate
// (std::string, std::ofstream and the locale facets they use): the linker keeps one copy of each, from the first
// object that emits it, so in both images they sit between game functions. These LIBRARY entries pair each with
// the same instantiation in our image. The pairs were found where the original calls an unnamed address and ours
// calls the instantiation, and every one was checked instruction by instruction against our copy. Where the linker
// folds identical functions (/OPT:ICF) into one address, the entry names the alias of that address that reccmp pairs.

// LIBRARY: STRONGHOLDCRUSADER 0x00467670 SYMBOL
// ??1bad_alloc@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00467680 SYMBOL
// ??_Ebad_alloc@std@@UAEPAXI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x004676B0 SYMBOL
// ?_Incref@facet@locale@std@@QAEXXZ

// LIBRARY: STRONGHOLDCRUSADER 0x004676E0 SYMBOL
// ?_Decref@facet@locale@std@@QAEPAV123@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00467720 SYMBOL
// ??1codecvt_base@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00467730 SYMBOL
// ??1locale@std@@QAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00467780 SYMBOL
// ?do_always_noconv@codecvt_base@std@@MBE_NXZ

// LIBRARY: STRONGHOLDCRUSADER 0x00467790 SYMBOL
// ?do_encoding@codecvt_base@std@@MBEHXZ

// LIBRARY: STRONGHOLDCRUSADER 0x004677A0 SYMBOL
// ?getloc@ios_base@std@@QBE?AVlocale@2@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x004677E0 SYMBOL
// ??_G?$basic_ios@DU?$char_traits@D@std@@@std@@UAEPAXI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x0046F610 SYMBOL
// ??1?$basic_ostream@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x0046F620 SYMBOL
// ??1?$basic_ios@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x0046F630 SYMBOL
// ?_Pnavail@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IBEHXZ

// LIBRARY: STRONGHOLDCRUSADER 0x0046F650 SYMBOL
// ?getloc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QBE?AVlocale@2@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x0046F6B0 SYMBOL
// ??$_Allocate@D@std@@YAPADIPAD@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00472680 SYMBOL
// ??1?$basic_streambuf@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x004727F0 SYMBOL
// ??_E?$basic_ostream@DU?$char_traits@D@std@@@std@@UAEPAXI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00472890 SYMBOL
// ?_Chassign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEXIID@Z

// LIBRARY: STRONGHOLDCRUSADER 0x004728F0 SYMBOL
// ?_Init@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAEXXZ

// LIBRARY: STRONGHOLDCRUSADER 0x00473E30 SYMBOL
// ?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00473EC0 SYMBOL
// ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEX_NI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00473F10 SYMBOL
// ??0?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00473FC0 SYMBOL
// ?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEXII@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00475880 SYMBOL
// ??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00475A80 SYMBOL
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00475BE0 SYMBOL
// ??1_Locinfo@std@@QAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00475E90 SYMBOL
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ID@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00475F40 SYMBOL
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476020 SYMBOL
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476110 SYMBOL
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x004762C0 SYMBOL
// ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476650 SYMBOL
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBD@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476680 SYMBOL
// ?_Endwrite@?$basic_filebuf@DU?$char_traits@D@std@@@std@@IAE_NXZ

// LIBRARY: STRONGHOLDCRUSADER 0x004769A0 SYMBOL
// ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476A50 SYMBOL
// ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00477030 SYMBOL
// ?close@?$basic_filebuf@DU?$char_traits@D@std@@@std@@QAEPAV12@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00477080 SYMBOL
// ??0_Locinfo@std@@QAE@PBD@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00477150 SYMBOL
// ??0runtime_error@std@@QAE@ABV01@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x004771D0 SYMBOL
// ??0?$ctype@D@std@@QAE@PBF_NI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x004774C0 SYMBOL
// ?_Getcat@?$ctype@D@std@@SAIPAPBVfacet@locale@2@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00477540 SYMBOL
// ?clear@ios_base@std@@QAEXH_N@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00477690 SYMBOL
// ?_Init@ios_base@std@@IAEXXZ

// LIBRARY: STRONGHOLDCRUSADER 0x00477C10 SYMBOL
// ??1?$basic_filebuf@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00477CA0 SYMBOL
// ??$use_facet@V?$ctype@D@std@@@std@@YAABV?$ctype@D@0@ABVlocale@0@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00477DD0 SYMBOL
// ??0?$codecvt@DDH@std@@QAE@I@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00477EC0 SYMBOL
// ??_E?$codecvt@DDH@std@@MAEPAXI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00478920 SYMBOL
// ??1?$basic_ofstream@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00478990 SYMBOL
// ?widen@?$basic_ios@DU?$char_traits@D@std@@@std@@QBEDD@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00478A50 SYMBOL
// ?_Getcat@?$codecvt@DDH@std@@SAIPAPBVfacet@locale@2@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00478D30 SYMBOL
// ?flush@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00478DC0 SYMBOL
// ??0sentry@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAE@AAV12@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00478E50 SYMBOL
// ?_Osfx@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEXXZ

// LIBRARY: STRONGHOLDCRUSADER 0x00478EB0 SYMBOL
// ??$use_facet@V?$codecvt@DDH@std@@@std@@YAABV?$codecvt@DDH@0@ABVlocale@0@@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00479020 SYMBOL
// ?open@?$basic_filebuf@DU?$char_traits@D@std@@@std@@QAEPAV12@PBDHH@Z

// LIBRARY: STRONGHOLDCRUSADER 0x004791B0 SYMBOL
// ??$?6U?$char_traits@D@std@@@std@@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@0@AAV10@D@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00479400 SYMBOL
// ??0?$basic_ofstream@DU?$char_traits@D@std@@@std@@QAE@PBDHH@Z

// The vtables of the standard library classes whose functions are paired above.

// VTABLE: STRONGHOLDCRUSADER 0x005A59B0
// class std::bad_alloc

// VTABLE: STRONGHOLDCRUSADER 0x005A59BC
// class std::locale::facet

// VTABLE: STRONGHOLDCRUSADER 0x005A59C4
// class std::ios_base

// VTABLE: STRONGHOLDCRUSADER 0x005A61FC
// class std::basic_ostream<char, struct std::char_traits<char>>

// VTABLE: STRONGHOLDCRUSADER 0x005A6204
// class std::basic_ios<char, struct std::char_traits<char>>
