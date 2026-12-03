#include "stdafx.h"
#include <vector>
#include <set>
#include <string>
#include <map>

std::string getCleanId(std::string itId, std::string currentFuncName, bool inFunction)
{
	if (inFunction && !currentFuncName.empty() &&
		itId.size() > currentFuncName.size() &&
		itId.compare(0, currentFuncName.size(), currentFuncName) == 0)
	{
		return itId.substr(currentFuncName.size());
	}
	return itId;
}
void checkNumberBounds(IT::Entry& e, int line, bool isNegative) {
	if (e.idtype != IT::L)
		return;

	long long val = (e.value.vint);
	if (isNegative && val > 0)
		val = -val;

	if (e.iddatatype == IT::INT)
	{
		if (val < (INT_MIN) || val > (INT_MAX))
			throw ERROR_THROW_IN(418, line, 0);
	}
	else if (e.iddatatype == IT::UNSINT)
	{
		if (isNegative || val < 0 || val > 4294967295 )
			throw ERROR_THROW_IN(419, line, 0);
	}
};



void SemanticCheck(Lexer::LEX& tables)
{
	int braceDepth = 0;

	int baseCount = 0;
	bool inFunction = false;
	IT::IDDATATYPE currentFuncType = IT::IDDATATYPE::INT;

	std::set<std::string> globalVars;
	std::set<std::string> declaredFuncs;
	std::vector<std::set<std::string>> scopes;
	std::set<std::string> currentLocals;

	std::set<std::string> funcParams;

	typedef std::set<IT::IDDATATYPE> ParamAllowedTypes;
	typedef std::vector<ParamAllowedTypes> FuncSignature;

	std::map<std::string, FuncSignature> stdLibSignatures = {
		{ "log",     { { IT::STR, IT::INT, IT::UNSINT } } },
		{ "logLine", { { IT::STR, IT::INT, IT::UNSINT } } },
		{ "tell",    { { IT::STR, IT::INT, IT::UNSINT } } },
		{ "date",    {} },
		{ "time",    {} },
		{ "swap",    { { IT::INT, IT::UNSINT }, { IT::INT, IT::UNSINT } } },
		{ "max",     { { IT::INT, IT::UNSINT }, { IT::INT, IT::UNSINT } } },
		{ "min",     { { IT::INT, IT::UNSINT }, { IT::INT, IT::UNSINT } } }
	};
	std::map<std::string, FuncSignature> funcSignatures;

	std::string currentFuncName;

	LT::LexTable& lt = tables.lt;
	IT::IdTable& it = tables.it;

	for (const auto& entry : stdLibSignatures)
	{
		declaredFuncs.insert(entry.first);
		funcSignatures[entry.first] = entry.second;
	}

	for (int i = 0; i < tables.lt.size; i++)
	{	
		LT::Entry ent = tables.lt.table[i];
		switch (ent.lexema)
		{
		case LEX_BASE:
		{
			
			baseCount++;
			if (baseCount > 1)
			{
				throw ERROR_THROW_IN(402, lt.table[i].sn, 0);
			}
			currentLocals.clear();
			currentFuncType = IT::INT;
			inFunction = true;
		} break;

		case LEX_DECLARE:
		{
			int idIndx = i + 2;
			if (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_UNS)
			{
				idIndx = i + 3;
			}

			if (idIndx < lt.size && lt.table[idIndx].idxTI != TI_NULLIDX)
			{
				const char* name = it.table[lt.table[idIndx].idxTI].id;

				if (inFunction)
				{
					if (scopes.empty())
					{
						scopes.emplace_back();
					}
					if (!scopes.back().insert(name).second)
					{
						throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
					}
					if (globalVars.count(name))
					{
						throw ERROR_THROW_IN(408, lt.table[i].sn, 0);
					}
				}
				else
				{
					if (!globalVars.insert(name).second)
					{
						
						throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
					}
				}
			}
			break;
		}
		case LEX_FUNC:
		{
			int idIndx = i + 2;
			IT::IDDATATYPE funcType = IT::IDDATATYPE::INT;

			if (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_UNS)
				idIndx = i + 3;

			if (idIndx < lt.size && lt.table[idIndx - 1].lexema == LEX_TYPE &&
				lt.table[idIndx].lexema == LEX_ID && lt.table[idIndx].idxTI != TI_NULLIDX)
			{
				funcType = it.table[lt.table[idIndx].idxTI].iddatatype;
			}

			currentFuncName.clear();
			funcParams.clear();
			scopes.clear();
			braceDepth = 0;

			std::string funcKey;

			if (idIndx < lt.size && lt.table[idIndx].lexema == LEX_ID && lt.table[idIndx].idxTI != TI_NULLIDX)
			{
				funcKey = it.table[lt.table[idIndx].idxTI].id;
				if (!declaredFuncs.insert(funcKey).second)
					throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
			}

			inFunction = true;
			currentFuncType = funcType;

			FuncSignature paramTypes;
			int p = idIndx + 1;
			while (p < lt.size && lt.table[p].lexema != LEX_LEFTHESIS && lt.table[p].lexema != LEX_LEFTBRACE)
				p++;

			if (p < lt.size && lt.table[p].lexema == LEX_LEFTHESIS)
			{
				p++;
				while (p < lt.size && lt.table[p].lexema != LEX_RIGHTHESIS)
				{
					if (lt.table[p].lexema == LEX_ID && lt.table[p].idxTI != TI_NULLIDX)
					{
						IT::Entry pe = it.table[lt.table[p].idxTI];
						std::string cleanParam = getCleanId(pe.id, currentFuncName, true);

						if (globalVars.count(cleanParam))
							throw ERROR_THROW_IN(408, lt.table[p].sn, 0);
						if (!funcParams.insert(cleanParam).second)
							throw ERROR_THROW_IN(407, lt.table[p].sn, 0);

						paramTypes.push_back({ pe.iddatatype });
					}
					p++;
				}
			}

			if (!funcKey.empty())
				funcSignatures[funcKey] = paramTypes;
			break;
		}
		case LEX_LEFTBRACE:
		{
			if (inFunction)
			{
				scopes.emplace_back();
				if (braceDepth == 0 && !funcParams.empty())
				{
					scopes.back().insert(funcParams.begin(), funcParams.end());
				}
				braceDepth++;
			}
			break;
		}
		case LEX_BRACELET:
		{
			if (inFunction)
			{
				if (!scopes.empty())
					scopes.pop_back();
				braceDepth--;

				if (braceDepth == 0)
				{
					inFunction = false;
					currentFuncName.clear();
					funcParams.clear();
					scopes.clear();
				}
			}
			break;
		}
		
		case LEX_RETURN:
		{
			if (!inFunction)
			{
				throw ERROR_THROW_IN(412, lt.table[i].sn, 0);
			}
			if (i + 2 < lt.size && lt.table[i + 1].idxTI != TI_NULLIDX)
			{
				for (int k = i + 1; k < lt.size; k++)
				{
					char lex = lt.table[k].lexema;
					if (lex == LEX_SEMICOLON)
					{
						break;
					}
					if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
					{
						IT::IDDATATYPE rightType = it.table[lt.table[k].idxTI].iddatatype;
						if (currentFuncType != rightType)
						{
							throw ERROR_THROW_IN(411, lt.table[k].sn, 0);
						}
					}
				}
			}
			break;
		}
		case LEX_DIRSLASH:
		{
			int j = i + 1;
			int brDepth = 0;

			while (j < lt.size &&
				(lt.table[j].lexema == LEX_LEFTHESIS ||
					lt.table[j].lexema == LEX_PLUS ||
					lt.table[j].lexema == LEX_MINUS))
			{
				if (lt.table[j].lexema == LEX_LEFTHESIS)
					brDepth++;
				j++;
			}

			if (j < lt.size && lt.table[j].lexema == LEX_LITERAL && lt.table[j].idxTI != TI_NULLIDX)
			{
				bool isStandaloneLiteral = true;

				int k = j + 1;
				for (int d = 0; d < brDepth; d++)
				{
					if (k >= lt.size || lt.table[k].lexema != LEX_RIGHTHESIS)
					{
						isStandaloneLiteral = false;
						break;
					}
					k++;
				}

				if (isStandaloneLiteral && k < lt.size)
				{
					char nextLex = lt.table[k].lexema;
					if (nextLex == LEX_PLUS || nextLex == LEX_MINUS ||
						nextLex == LEX_STAR || nextLex == LEX_DIRSLASH ||
						nextLex == LEX_DEGREE)
					{
						isStandaloneLiteral = false;
					}
				}

				if (isStandaloneLiteral)
				{
					IT::Entry e = it.table[lt.table[j].idxTI];
					if ((e.iddatatype == IT::INT || e.iddatatype == IT::UNSINT) && e.value.vint == 0)
						throw ERROR_THROW_IN(417, lt.table[i].sn, 0);
				}
			}
			break;
		}
		case LEX_EQUALS:
		{
			if (i > 0 && lt.table[i - 1].idxTI != TI_NULLIDX)
			{
				bool isBitOp = false;
				IT::IDDATATYPE leftType = it.table[lt.table[i - 1].idxTI].iddatatype;
				for (int k = i + 1; k < lt.size; k++)
				{
					char lex = lt.table[k].lexema;
					if (lex == LEX_SEMICOLON)
						break;
					if ((lex == LEX_XOR || lex == LEX_AND || lex == LEX_OR || lex == LEX_NOT) && !isBitOp)
					{
						isBitOp = true;
					}
					if (lt.table[k].idxTI != TI_NULLIDX && it.table[lt.table[k].idxTI].idtype == IT::P)
						continue;

					if (lt.table[k].idxTI != TI_NULLIDX && it.table[lt.table[k].idxTI].idtype == IT::P)
						continue;

					if (lex == LEX_ID && k + 1 < lt.size && lt.table[k + 1].lexema == LEX_LEFTHESIS)
					{
						k += 2; // встаЄм на первый токен после открывающей '('
						int callDepth = 1;
						while (k < lt.size && callDepth > 0)
						{
							if (lt.table[k].lexema == LEX_LEFTHESIS)
								callDepth++;
							else if (lt.table[k].lexema == LEX_RIGHTHESIS)
								callDepth--;
							k++;
						}
						k--; // компенсируем k++ на следующей итерации цикла for
						continue;
					}

					if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
					{
						IT::IDDATATYPE rightType = it.table[lt.table[k].idxTI].iddatatype;
						if (isBitOp && rightType == IT::STR)
							throw ERROR_THROW_IN(424, lt.table[k].sn, 0);
						if (leftType != rightType)
						{
							throw ERROR_THROW_IN(410, lt.table[k].sn, 0);
						}
						
					}
				}
			}
			break;
		}
		case LEX_ID: {
			if (ent.idxTI == TI_NULLIDX) {
				break;
			}

			bool isFuncHeaderName =
				(i >= 2 && lt.table[i - 1].lexema == LEX_TYPE && lt.table[i - 2].lexema == LEX_FUNC) ||
				(i >= 3 && lt.table[i - 1].lexema == LEX_TYPE && lt.table[i - 2].lexema == LEX_UNS && lt.table[i - 3].lexema == LEX_FUNC);
			if (isFuncHeaderName)
				break;

			bool isDeclareName =
				(i >= 2 && lt.table[i - 1].lexema == LEX_TYPE && lt.table[i - 2].lexema == LEX_DECLARE) ||
				(i >= 3 && lt.table[i - 1].lexema == LEX_TYPE && lt.table[i - 2].lexema == LEX_UNS && lt.table[i - 3].lexema == LEX_DECLARE);
			if (isDeclareName)
				break;

			bool isParamDeclName =
				(i >= 2 && lt.table[i - 1].lexema == LEX_TYPE &&
					(lt.table[i - 2].lexema == LEX_LEFTHESIS || lt.table[i - 2].lexema == LEX_COMMA));
			if (isParamDeclName)
				break;

			std::string rawId = it.table[lt.table[i].idxTI].id;
			std::string cleanName = getCleanId(rawId, currentFuncName, inFunction);

			if (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_LEFTHESIS)
			{
				if (!declaredFuncs.count(rawId) && it.table[lt.table[i].idxTI].idtype != IT::STDL) {
					throw ERROR_THROW_IN(406, ent.sn, 0);
				}

				auto sigIt = funcSignatures.find(rawId);
				if (sigIt != funcSignatures.end())
				{
					FuncSignature expected = sigIt->second;
					std::vector<IT::IDDATATYPE> actualArgTypes;

					int pos = i + 2;
					int depth = 1;
					IT::IDDATATYPE currentExprType = IT::INT;
					bool hasTokenInArg = false;

					while (pos < lt.size && depth > 0)
					{
						char lex = lt.table[pos].lexema;

						if (lex == LEX_LEFTHESIS)
						{
							depth++;
						}
						else if (lex == LEX_RIGHTHESIS)
						{
							depth--;
							if (depth == 0)
							{
								if (hasTokenInArg)
									actualArgTypes.push_back(currentExprType);
								break;
							}
						}
						else if (lex == LEX_COMMA && depth == 1)
						{
							if (hasTokenInArg)
								actualArgTypes.push_back(currentExprType);
							currentExprType = IT::INT;
							hasTokenInArg = false;
							pos++;
							continue;
						}

						if (depth == 1 && (lex == LEX_ID || lex == LEX_LITERAL) && lt.table[pos].idxTI != TI_NULLIDX)
						{
							if (!hasTokenInArg)
								currentExprType = it.table[lt.table[pos].idxTI].iddatatype;
							hasTokenInArg = true;
						}

						pos++;
					}

					if (actualArgTypes.size() != expected.size())
					{
						throw ERROR_THROW_IN(415, ent.sn, 0);
					}

					for (int idx = 0; idx < expected.size(); ++idx)
					{
						if (expected[idx].count(actualArgTypes[idx]) == 0)
						{
							throw ERROR_THROW_IN(416, ent.sn, 0);
						}
					}
				}
			}
			else {
				bool isDeclaredVar = false;
				for (auto el = scopes.rbegin(); el != scopes.rend(); ++el)
				{
					if (el->count(cleanName)) {
						isDeclaredVar = true;
						break;
					}
				}
				if (!isDeclaredVar && globalVars.count(cleanName) > 0) {
					isDeclaredVar = true;
				}

				if (!isDeclaredVar) {
					throw ERROR_THROW_IN(406, ent.sn, 0);
				}
			}

			break;
		}
		case LEX_LITERAL:
		{
			if (ent.idxTI != TI_NULLIDX)
			{
				bool isNegative = false;
				if (i > 0 && lt.table[i - 1].lexema == LEX_MINUS)
				{
					if (i == 1)
					{
						isNegative = true;
					}
					else
					{
						char beforeMinus = lt.table[i - 2].lexema;
						if (beforeMinus != LEX_ID &&
							beforeMinus != LEX_LITERAL &&
							beforeMinus != LEX_RIGHTHESIS)
						{
							isNegative = true;
						}
					}
				}

				checkNumberBounds(it.table[ent.idxTI], ent.sn, isNegative);
			}
			break;
		}
		case LEX_REPEAT:
		{
			int k = i + 1;
			while (k < lt.size && lt.table[k].lexema != LEX_TIMES && lt.table[k].lexema != LEX_LEFTBRACE)
			{
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (e.iddatatype == IT::STR)
						throw ERROR_THROW_IN(420, lt.table[k].sn, 0);
				}
				k++;
			}
			break;
		}
		case LEX_UNTIL:
		{
			int k = i + 1;
			while (k < lt.size && lt.table[k].lexema != LEX_LEFTBRACE && lt.table[k].lexema != LEX_SEMICOLON)
			{
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (e.iddatatype == IT::STR)
						throw ERROR_THROW_IN(421, lt.table[k].sn, 0);
				}
				k++;
			}
			break;
		}
		case LEX_IF:
		{
			// ¬ условии if провер€ем идентичность типов операндов (строки допустимы, но только со строками)
			int k = i + 1;
			bool hasType = false;
			IT::IDDATATYPE condType = IT::INT;

			while (k < lt.size && lt.table[k].lexema != LEX_LEFTBRACE)
			{
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (!hasType)
					{
						condType = e.iddatatype;
						hasType = true;
					}
					else if (condType != e.iddatatype)
					{
						bool bothNumeric = (condType != IT::STR && e.iddatatype != IT::STR);
						if (!bothNumeric)
							throw ERROR_THROW_IN(423, lt.table[k].sn, 0);
					}
				}
				k++;
			}
			break;
		}
		case LEX_CYCLE:
		{
			int k = i + 1;
			while (k < lt.size && lt.table[k].lexema != LEX_LEFTBRACE)
			{
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (e.iddatatype == IT::STR)
						throw ERROR_THROW_IN(422, lt.table[k].sn, 0);
				}
				k++;
			}
			break;
		}
		
		default:
			break;
		}
		
	}
	if (baseCount == 0)
	{
		throw ERROR_THROW_IN(401, 0, 0);
	}

	std::cout << "Ѕез ошибок\n";
}
