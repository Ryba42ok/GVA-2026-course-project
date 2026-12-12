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

    // максимальная длина string в GVA-2026
const size_t STR_MAX = 255;
void strOverflow() {
	std::cout << "Error: string overflow (max = 255)" << std::endl;
	std::exit(1);
}
void inputErr(const char* msg) { std::cout << msg << std::endl; std::exit(1); }
bool onlySpacesFrom(const std::string& s, size_t pos) {
	while (pos < s.size() && std::isspace((unsigned char)s[pos])) pos++;
	return pos == s.size();
}

extern "C" {

	const char* __stdcall rt_logInt(int v) { 
		return heapStr(gva_std::log(v)); 
	}
	const char* __stdcall rt_logUns(unsigned int v) {
		return heapStr(gva_std::log(v)); 
	}
	const char* __stdcall rt_logStr(const char* s) {
		gva_std::log(std::string(safe(s)));
		return safe(s); 
	}
	const char* __stdcall rt_logCh(int v) { 
		return heapStr(gva_std::log((char)v));
	}

	const char* __stdcall rt_logLineInt(int v) { 
		return heapStr(gva_std::logLine(v)); 
	}
	const char* __stdcall rt_logLineUns(unsigned int v) { 
		return heapStr(gva_std::logLine(v)); 
	}
	const char* __stdcall rt_logLineStr(const char* s) { 
		gva_std::logLine(std::string(safe(s))); 
		return safe(s);
	}
	const char* __stdcall rt_logLineCh(int v) { 
		return heapStr(gva_std::logLine((char)v));
	}

	void __stdcall rt_tellInt(int* p) {
		std::string s; std::getline(std::cin, s);
		size_t pos = 0; long long v = 0;
		try 
		{ 
			v = std::stoll(s, &pos);
		}
		catch (const std::out_of_range&) 
		{ 
			inputErr("Error: integer overflow on input"); 
		}
		catch (...) 
		{
			inputErr("Error: input is not an integer number"); 
		}
		if (!onlySpacesFrom(s, pos)) 
			inputErr("Error: input is not an integer number");
		if (v < INT_MIN || v > INT_MAX) 
			inputErr("Error: integer overflow on input");
		*p = (int)v;
	}
	void __stdcall rt_tellUns(unsigned int* p) {
		std::string s; 
		std::getline(std::cin, s);
		size_t pos = 0;
		unsigned long long v = 0;
		if (s.find('-') != std::string::npos) 
			inputErr("Error: uns integer overflow on input");
		try {
			v = std::stoull(s, &pos); 
		}
		catch (const std::out_of_range&) { 
			inputErr("Error: uns integer overflow on input"); 
		}
		catch (...) { 
			inputErr("Error: input is not an unsigned integer number");
		}
		if (!onlySpacesFrom(s, pos))
			inputErr("Error: input is not an unsigned integer number");
		if (v > UINT_MAX)
			inputErr("Error: uns integer overflow on input");
		*p = (unsigned int)v;
	}
	void __stdcall rt_tellCh(int* p) {
		std::string s; std::getline(std::cin, s);
		*p = s.empty() ? 0 : (unsigned char)s[0];
	}
	void __stdcall rt_tellStr(char** p) {
		std::string s; std::getline(std::cin, s);
		if (s.size() > STR_MAX)
			strOverflow();
		*p = _strdup(s.c_str());
	}

	const char* __stdcall rt_date(void) { return heapStr(gva_std::date()); }
	const char* __stdcall rt_time(void) { return heapStr(gva_std::time()); }

	int __stdcall rt_swap(int* a, int* b) { gva_std::swap(*a, *b); return 0; }

	int          __stdcall rt_maxInt(int a, int b) { return gva_std::max(a, b); }
	unsigned int __stdcall rt_maxUns(unsigned int a, unsigned int b) { return gva_std::max(a, b); }
	int          __stdcall rt_minInt(int a, int b) { return gva_std::min(a, b); }
	unsigned int __stdcall rt_minUns(unsigned int a, unsigned int b) { return gva_std::min(a, b); }

	const char* __stdcall rt_concat(const char* a, const char* b) {
		std::string r = std::string(safe(a)) + safe(b);
		if (r.size() > STR_MAX)
			strOverflow();
		return heapStr(r);
	}

	int __stdcall rt_strcmp(const char* a, const char* b) {
		return std::strcmp(safe(a), safe(b));
	}
}