#ifdef _MSC_VER
#define SP_MSVC
#pragma push_macro("_MSC_VER")
#undef _MSC_VER
#endif

#include "external/incbin.h"

#ifdef SP_MSVC
#pragma pop_macro("_MSC_VER")
#undef SP_MSVC
#endif

// OpenBench supplies the network via `make EVALFILE=<path>`, which the Makefile forwards as
// NNUE_FILE. Keeping the weights out of the repo matters at this size: a 16-bucket net is
// 25MB, and committing one per branch grew the repo past 950MB, at which point GitHub zipball
// downloads slowed to a crawl and workers hung in the download step instead of building.
#ifndef NNUE_FILE
#define NNUE_FILE "alcaeus-buckets16-1024.nnue"
#endif

extern "C" {
  INCBIN(networkData, NNUE_FILE);
}
