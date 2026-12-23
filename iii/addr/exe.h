// exe.h -- which gta3.exe this build of the plugin is for. The sources name every place in the exe by its 1.0 address; a build for the
// 1.1 exe (COOP_EXE_11, core/tools/asi-build.sh with GAME_EXE=11) looks each one up in exe11.h while it compiles, and an address the
// table lacks is a compile error.
//   EXE_AT(0x1.0 address)        the address in this build's exe
//   EXE_PICK(for 1.0, for 1.1)   what an address does not say: bytes a patch expects that hold an address or a call's distance
#pragma once
#include <stdint.h>

#ifdef COOP_EXE_11
struct ExePair {
	uint32_t v10, v11;
};
#include "exe11.h"
constexpr uintptr_t
ExeFind(uint32_t v10)
{
	int lo = 0, hi = sizeof(exe11) / sizeof(*exe11);
	while(lo < hi){
		int mid = (lo + hi) / 2;
		if(exe11[mid].v10 < v10) lo = mid + 1;
		else hi = mid;
	}
	return lo < (int)(sizeof(exe11) / sizeof(*exe11)) && exe11[lo].v10 == v10 ? exe11[lo].v11 : 0;
}
template<uint32_t V10> struct ExeAt {
	static constexpr uintptr_t value = ExeFind(V10);
	static_assert(value != 0, "no 1.1 address: run tools/addr11.py (iii/addr/exe11.h)");
};
#define EXE_AT(v10) (ExeAt<(v10)>::value)
#define EXE_PICK(for10, for11) for11
#else
#define EXE_AT(v10) (v10)
#define EXE_PICK(for10, for11) for10
#endif
