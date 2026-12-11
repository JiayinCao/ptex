#ifndef PtexStatistics_h
#define PtexStatistics_h

#include "Ptexture.h"

// A custom header defines Ptex::StatisticsCollector with the static hooks below
// and a FileLoadHistory type. GatherUniqueLoadedMemory(history, offset, bytes)
// receives stable source offsets under the reader lock. Each history object
// belongs to one file reader and survives pruning and reopening.
// Hooks can run concurrently and must not throw or reenter PTex.
// Loads report decoded pixel bytes. Reductions report the bytes allocated for
// the published cache entry. Pruning reports reader allocation bytes released.
#ifdef PTEX_CUSTOM_STATISTICS_HEADER
#include PTEX_CUSTOM_STATISTICS_HEADER
#endif

PTEX_NAMESPACE_BEGIN

#ifndef PTEX_CUSTOM_STATISTICS_HEADER
struct StatisticsCollector {
    static void GatherSampledMemory(uint64_t) noexcept {}
    static void OnReductionCached(uint64_t) noexcept {}
    static void OnCachePruned(uint64_t) noexcept {}
};
#endif

PTEX_NAMESPACE_END

#endif
