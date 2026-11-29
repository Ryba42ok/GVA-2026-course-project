#pragma once
#include "stdafx.h"

namespace PolNot {
	bool PolishNotation(int pos, LT::LexTable& lt, IT::IdTable& it);
	void PolishNotationAll(LT::LexTable& lt, IT::IdTable& it);
}