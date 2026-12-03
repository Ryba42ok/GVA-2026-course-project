#pragma once
#include "stdafx.h"
#include <set>



struct ScopeBlock
{
	bool isFunctionBody = false;
	bool hasReturn = false;
	std::set<std::string> locals;
};

void SemanticCheck(Lexer::LEX& tables);