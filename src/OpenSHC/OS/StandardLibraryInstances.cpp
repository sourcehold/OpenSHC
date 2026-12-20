// The C++ standard library's inline and template functions that the game's own translation units instantiate
// (std::string, std::ofstream and the locale facets they use): the linker keeps one copy of each, from the first
// object that emits it, so in both images they sit between game functions. These LIBRARY entries pair each with
// the same instantiation in our image. The pairs were found where the original calls an unnamed address and ours
// calls the instantiation, and every one was checked instruction by instruction against our copy.

// LIBRARY: STRONGHOLDCRUSADER 0x004676B0 SYMBOL
// ?_Incref@facet@locale@std@@QAEXXZ

// LIBRARY: STRONGHOLDCRUSADER 0x004676E0 SYMBOL
// ?_Decref@facet@locale@std@@QAEPAV123@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00472680 SYMBOL
// ??1?$basic_streambuf@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00473EC0 SYMBOL
// ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@IAEX_NI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00475880 SYMBOL
// ??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x00475F40 SYMBOL
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476020 SYMBOL
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476110 SYMBOL
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476650 SYMBOL
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBD@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00476680 SYMBOL
// ?_Endwrite@?$basic_filebuf@DU?$char_traits@D@std@@@std@@IAE_NXZ

// LIBRARY: STRONGHOLDCRUSADER 0x00478920 SYMBOL
// ??1?$basic_ofstream@DU?$char_traits@D@std@@@std@@UAE@XZ

// LIBRARY: STRONGHOLDCRUSADER 0x004791B0 SYMBOL
// ??$?6U?$char_traits@D@std@@@std@@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@0@AAV10@D@Z

// LIBRARY: STRONGHOLDCRUSADER 0x00479400 SYMBOL
// ??0?$basic_ofstream@DU?$char_traits@D@std@@@std@@QAE@PBDHH@Z
