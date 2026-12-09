#pragma once

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace gva_std {

	inline std::string date() {
		auto now = std::chrono::system_clock::now();
		std::time_t t = std::chrono::system_clock::to_time_t(now);
		std::tm tm_buf{};
		localtime_s(&tm_buf, &t);
		std::ostringstream oss;
		oss << std::put_time(&tm_buf, "%Y-%m-%d");
		return oss.str();
	}

	inline std::string time() {
		auto now = std::chrono::system_clock::now();
		std::time_t t = std::chrono::system_clock::to_time_t(now);
		std::tm tm_buf{};
		localtime_s(&tm_buf, &t);
		std::ostringstream oss;
		oss << std::put_time(&tm_buf, "%H:%M:%S");
		return oss.str();
	}

	inline void swap(int& a, int& b) { 
		int tmp = a;
		a = b; 
		b = tmp; 
	}
	inline void swap(unsigned int& a, unsigned int& b) 
	{ unsigned int tmp = a; 
	a = b; 
	b = tmp; 
	}

	inline int          max(int a, int b) { 
		return (a > b) ? a : b; 
	}
	inline unsigned int max(unsigned int a, unsigned int b) {
		return (a > b) ? a : b; 
	}
	inline int          min(int a, int b) {
		return (a < b) ? a : b;
	}
	inline unsigned int min(unsigned int a, unsigned int b) 
	{
		return (a < b) ? a : b;
	}

	inline void tell(int& a) { 
		std::string s; 
		std::getline(std::cin, s); 
		try {	
			a = std::stoi(s); 
		} 
		catch (...) { 
			a = 0; 
		} 
	}
	inline void tell(unsigned int& a) { 
		std::string s; 
		std::getline(std::cin, s); 
		try { 
			a = (unsigned)std::stoul(s);
		} 
		catch (...) {
			a = 0; 
		} 
	}
	inline void tell(std::string& a) { 
		std::getline(std::cin, a);
	}
	inline void tell(char& a) 
	{ 
		std::string s; 
		std::getline(std::cin, s); 
		a = s.empty() ? 0 : s[0]; 
	}

	inline std::string log(int value) {
		std::string out = std::to_string(value);
		std::cout << out << std::flush;
		return out;
	}
	inline std::string log(unsigned int value) {
		std::string out = std::to_string(value);
		std::cout << out << std::flush;
		return out;
	}
	inline std::string log(const std::string& value) {
		std::cout << value << std::flush;
		return value;
	}
	inline std::string log(char value) {
		std::string out(1, value);
		std::cout << out << std::flush;
		return out;
	}
	
	inline std::string logLine(int value) {
		std::string out = log(value);
		std::cout << '\n' << std::flush;
		return out;
	}
	inline std::string logLine(unsigned int value) {
		std::string out = log(value);
		std::cout << '\n' << std::flush;
		return out;
	}
	inline std::string logLine(const std::string& value) {
		std::string out = log(value);
		std::cout << '\n' << std::flush;
		return out;
	}
	inline std::string logLine(char value) {
		std::string out = log(value);
		std::cout << '\n' << std::flush;
		return out;
	}
}