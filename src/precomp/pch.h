// MAIN PRECOMP HEADER
// Add files to precompile here:

#pragma once

#include "ArrayUtility.h"
#include "CompileMacros.h"
#include "Windows.h"
#include "addresses-SHC-3BB0A8C1.hpp"
#include "common.hpp"
#include "polyfills/assertion.h"

// <exception> gives every translation unit a static pointer _bad_alloc_Message. The original's copies lie among its
// globals, where cmake/data-order.txt places the PTR_ globals that stand for them, so the header's own go to
// UNUSED_CONSTANTS_SECTION (CompileMacros.h): in .data they would move the libraries' data that follows the game's.
// Only that header: the segment also holds for the static members of the templates it defines. The headers in front are
// the ones <ios> includes first.
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma section(UNUSED_CONSTANTS_SECTION, read)
#pragma data_seg(UNUSED_CONSTANTS_SECTION)
#include <exception>
#pragma data_seg()

// Every translation unit saw these through the former resolver headers; keep them so the code each one compiles to
// does not change with the declarations in front of it.
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
