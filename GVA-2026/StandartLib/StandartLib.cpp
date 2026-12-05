#include "StandartLib.h"
#include <cstdlib>
#include <cstring>

namespace {
	const char* safe(const char* s) { return s ? s : ""; }

	const char* heapStr(const std::string& s) {
		char* p = (char*)std::malloc(s.size() + 1);
		if (!p) return "";
		std::memcpy(p, s.c_str(), s.size() + 1);
		return p;
	}
}

extern "C" {


	const char* __stdcall rt_logInt(int v) { return heapStr(gva_std::log(v)); }
	const char* __stdcall rt_logUns(unsigned int v) { return heapStr(gva_std::log(v)); }
	const char* __stdcall rt_logStr(const char* s) { gva_std::log(std::string(safe(s))); return safe(s); }
	const char* __stdcall rt_logCh(int v) { return heapStr(gva_std::log((char)v)); }

	const char* __stdcall rt_logLineInt(int v) { return heapStr(gva_std::logLine(v)); }
	const char* __stdcall rt_logLineUns(unsigned int v) { return heapStr(gva_std::logLine(v)); }
	const char* __stdcall rt_logLineStr(const char* s) { gva_std::logLine(std::string(safe(s))); return safe(s); }
	const char* __stdcall rt_logLineCh(int v) { return heapStr(gva_std::logLine((char)v)); }

	const char* __stdcall rt_tell(const char*) { return heapStr(gva_std::tell()); }

	const char* __stdcall rt_date(void) { return heapStr(gva_std::date()); }
	const char* __stdcall rt_time(void) { return heapStr(gva_std::time()); }

	int __stdcall rt_swap(int* a, int* b) { gva_std::swap(*a, *b); return 0; }

	int          __stdcall rt_maxInt(int a, int b) { return gva_std::max(a, b); }
	unsigned int __stdcall rt_maxUns(unsigned int a, unsigned int b) { return gva_std::max(a, b); }
	int          __stdcall rt_minInt(int a, int b) { return gva_std::min(a, b); }
	unsigned int __stdcall rt_minUns(unsigned int a, unsigned int b) { return gva_std::min(a, b); }

	const char* __stdcall rt_concat(const char* a, const char* b) {
		return heapStr(std::string(safe(a)) + safe(b));
	}
	int __stdcall rt_strcmp(const char* a, const char* b) {
		return std::strcmp(safe(a), safe(b));
	}
}