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
bool checkNumberBounds(IT::Entry& e, int line, bool isNegative, Log::LOG log) {
	if (e.idtype != IT::L)
		return false;

	long long val = (e.value.vint);
	if (isNegative && val > 0)
		val = -val;

	if (e.iddatatype == IT::INT)
	{
		if (val < (INT_MIN) || val >(INT_MAX))
		{
			Log::WriteError(log, Error::getterrorin(418, line, 0));
			return false;
		}
	}
	else if (e.iddatatype == IT::UNSINT)
	{
		if (isNegative || val < 0 || val > 4294967295)
		{
			Log::WriteError(log, Error::getterrorin(419, line, 0));
			return false;
		}
	}
	else if (e.iddatatype == IT::CH) 
	{ 
		if (isNegative) {
			Log::WriteError(log, Error::getterrorin(425, line, 0));
			return false; 
		} 
	}

	return true;
};



bool SemanticCheck(Lexer::LEX& tables, Log::LOG log)
{
	bool isValid = true;
	int braceDepth = 0;

	int baseCount = 0;
	bool inFunction = false;
	IT::IDDATATYPE currentFuncType = IT::IDDATATYPE::INT;

	std::set<std::string> globalVars;
	std::set<std::string> declaredFuncs;
	std::vector<std::set<std::string>> scopes;
	std::set<std::string> currentLocals;

	std::set<std::string> declaredStructs;
	std::set<int> structFieldIdx;
	bool structPending = false;   
	bool inStruct = false;        

	std::set<std::string> funcParams;

	typedef std::set<IT::IDDATATYPE> ParamAllowedTypes;
	typedef std::vector<ParamAllowedTypes> FuncSignature;

	std::map<std::string, FuncSignature> stdLibSignatures = {
		{ "log",     { { IT::STR, IT::INT, IT::UNSINT, IT::CH } } },
		{ "logLine", { { IT::STR, IT::INT, IT::UNSINT, IT::CH } } },
		{ "tell",    { { IT::STR, IT::INT, IT::UNSINT, IT::CH } } },
		{ "date",    {} },
		{ "time",    {} },
		{ "swap",    { { IT::INT, IT::UNSINT }, { IT::INT, IT::UNSINT } } },
		{ "max",     { { IT::INT, IT::UNSINT }, { IT::INT, IT::UNSINT } } },
		{ "min",     { { IT::INT, IT::UNSINT }, { IT::INT, IT::UNSINT } } }
	};
	std::map<std::string, FuncSignature> funcSignatures;

	std::string currentFuncName;
	std::string currentFuncKey;

	LT::LexTable& lt = tables.lt;
	IT::IdTable& it = tables.it;

	auto isStructVarBeforeDot = [&](int k) -> bool {
		return lt.table[k].lexema == LEX_ID && k + 1 < lt.size &&
			lt.table[k + 1].lexema == LEX_DOT;
		};
	auto isVoidCall = [&](int k) -> bool {
		return k + 1 < lt.size &&
			lt.table[k].lexema == LEX_ID &&
			lt.table[k].idxTI != TI_NULLIDX &&
			lt.table[k + 1].lexema == LEX_LEFTHESIS &&
			it.table[lt.table[k].idxTI].iddatatype == IT::VOID;
		};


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
			currentFuncKey.clear();
			if (baseCount > 1)
			{
				Log::WriteError(log, Error::getterrorin(402, lt.table[i].sn, 0));
				isValid = false;
			}
			currentLocals.clear();
			currentFuncType = IT::INT;
			inFunction = true;
		} break;

		case LEX_DECLARE:
		{
			if (inStruct)
			{
				int fi = (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_UNS) ? i + 3 : i + 2;
				if (fi < lt.size && lt.table[fi].lexema == LEX_ID && lt.table[fi].idxTI != TI_NULLIDX)
				{
					if (!structFieldIdx.insert(lt.table[fi].idxTI).second)
					{
						Log::WriteError(log, Error::getterrorin(431, lt.table[i].sn, 0));
						isValid = false;
					}
				}
				break;
			}

			int idIndx = i + 2;
			if (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_UNS)
				idIndx = i + 3;

			if (idIndx < lt.size && lt.table[idIndx].idxTI != TI_NULLIDX &&
				it.table[lt.table[idIndx].idxTI].idtype == IT::STDL)   // FIX-15: declare integer max;
			{
				Log::WriteError(log, Error::getterrorin(434, lt.table[i].sn, 0));
				isValid = false;
				break;
			}

			if (idIndx < lt.size && lt.table[idIndx].idxTI != TI_NULLIDX)
			{
				std::string name = getCleanId(it.table[lt.table[idIndx].idxTI].id, currentFuncName, inFunction);

				if (inFunction)
				{
					if (scopes.empty())
						scopes.emplace_back();
					if (!scopes.back().insert(name).second)
					{
						Log::WriteError(log, Error::getterrorin(407, lt.table[i].sn, 0));
						isValid = false;
					}
					if (globalVars.count(name))
					{
						Log::WriteError(log, Error::getterrorin(408, lt.table[i].sn, 0));
						isValid = false;
					}
				}
				else
				{
					if (declaredStructs.count(name))
					{
						Log::WriteError(log, Error::getterrorin(407, lt.table[i].sn, 0));
						isValid = false;
					}
					if (!globalVars.insert(name).second)
					{
						Log::WriteError(log, Error::getterrorin(407, lt.table[i].sn, 0));
						isValid = false;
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
				if (!declaredFuncs.insert(funcKey).second || declaredStructs.count(funcKey))
				{
					Log::WriteError(log, Error::getterrorin(407, lt.table[i].sn, 0));
					isValid = false;
				}
			}

			inFunction = true;
			currentFuncType = funcType;
			currentFuncKey = funcKey;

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
						if (pe.idtype == IT::STDL)   // FIX-15: параметр с именем функции библиотеки
						{
							Log::WriteError(log, Error::getterrorin(434, lt.table[i].sn, 0));
							isValid = false;
						}
						std::string cleanParam = getCleanId(pe.id, currentFuncName, true);

						if (globalVars.count(cleanParam))
						{
							Log::WriteError(log, Error::getterrorin(408, lt.table[i].sn, 0));
							isValid = false;
						}
						if (!funcParams.insert(cleanParam).second)
						{
							Log::WriteError(log, Error::getterrorin(407, lt.table[i].sn, 0));
							isValid = false;
						}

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
			else if (structPending) { 
				inStruct = true; 
				structPending = false; 
			}
			break;
		}
		case LEX_BRACELET:
		{
			if (inStruct) { 
				inStruct = false; 
				break; 
			}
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
					currentFuncKey.clear();
				}
			}
			break;
		}
		
		case LEX_RETURN:
		{
			if (!inFunction)
			{
				Log::WriteError(log, Error::getterrorin(412, lt.table[i].sn, 0));
				isValid = false;
			}
			if (i + 2 < lt.size)
			{
				for (int k = i + 1; k < lt.size; k++)
				{
					if (isStructVarBeforeDot(k)) 
					{ 
						continue; 
					}
					char lex = lt.table[k].lexema;
					if (lex == LEX_SEMICOLON)
					{
						break;
					}
					if (lex == LEX_ID && k + 1 < lt.size && lt.table[k + 1].lexema == LEX_LEFTHESIS)
					{
						if (lt.table[k].idxTI != TI_NULLIDX && it.table[lt.table[k].idxTI].iddatatype != currentFuncType)
						{
							Log::WriteError(log, Error::getterrorin(411, lt.table[i].sn, 0));
							isValid = false;
						}
						int d = 0;
						for (k = k + 1; k < lt.size; k++)
						{
							if (lt.table[k].lexema == LEX_LEFTHESIS) d++;
							else if (lt.table[k].lexema == LEX_RIGHTHESIS && --d == 0) break;
						}
						continue;
					}
					if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
					{
						IT::IDDATATYPE rightType = it.table[lt.table[k].idxTI].iddatatype;
						if (currentFuncType != rightType)
						{
							Log::WriteError(log, Error::getterrorin(411, lt.table[i].sn, 0));
							isValid = false;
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
					{
						Log::WriteError(log, Error::getterrorin(417, lt.table[i].sn, 0));
						isValid = false;
					}
				}
			}
			break;
		}
		case LEX_EQUALS:
		{

			if (i > 0 && lt.table[i - 1].idxTI != TI_NULLIDX)
			{
				bool isBitOp = false;
				bool hasSym = false, hasArith = false;
				IT::IDDATATYPE leftType = it.table[lt.table[i - 1].idxTI].iddatatype;
				bool hasStr = false, hasNonConcat = false;

				int exprEnd = i + 1, depth = 0;
				while (exprEnd < lt.size)
				{
					char l = lt.table[exprEnd].lexema;
					if (l == LEX_SEMICOLON || l == LEX_LEFTBRACE) break;
					if (l == LEX_LEFTHESIS) depth++;
					else if (l == LEX_RIGHTHESIS) { if (depth == 0) break; depth--; }
					else if (l == LEX_COMMA && depth == 0) break;
					exprEnd++;
				}

				for (int k = i + 1; k < exprEnd; k++)
				{
					if (isStructVarBeforeDot(k)) 
						continue;
					char lex = lt.table[k].lexema;
					if (lex == LEX_SEMICOLON)
						break;
					if ((lex == LEX_XOR || lex == LEX_AND || lex == LEX_OR || lex == LEX_NOT) && !isBitOp)
					{
						isBitOp = true;
					}

					if (lex == LEX_PLUS || lex == LEX_MINUS || lex == LEX_STAR || lex == LEX_DIRSLASH ||
						lex == LEX_DEGREE || lex == LEX_AND || lex == LEX_OR || lex == LEX_XOR || lex == LEX_NOT)
						hasArith = true;

					if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX &&
						it.table[lt.table[k].idxTI].iddatatype == IT::CH)
						hasSym = true;

					if (lex == LEX_MINUS || lex == LEX_STAR || lex == LEX_DIRSLASH || lex == LEX_DEGREE)
						hasNonConcat = true;                                   // для строк допустим только '+'
					if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX &&
						it.table[lt.table[k].idxTI].iddatatype == IT::STR)
						hasStr = true;

					if (lex == LEX_ID && k + 1 < lt.size && lt.table[k + 1].lexema == LEX_LEFTHESIS)
					{
						// тип возврата функции сравниваем с левой частью
						IT::IDDATATYPE retType = it.table[lt.table[k].idxTI].iddatatype;
						if (retType == IT::VOID)
						{
							Log::WriteError(log, Error::getterrorin(433, lt.table[i].sn, 0));
							isValid = false;
						}
						else {
							if (isBitOp && retType == IT::STR)
							{
								Log::WriteError(log, Error::getterrorin(424, lt.table[i].sn, 0));
								isValid = false;
							}
							if (leftType != retType)
							{
								Log::WriteError(log, Error::getterrorin(410, lt.table[i].sn, 0));
								isValid = false;
							}
						}
						k += 2;
						int callDepth = 1;
						while (k < lt.size && callDepth > 0)
						{
							if (lt.table[k].lexema == LEX_LEFTHESIS) 
								callDepth++;
							else if (lt.table[k].lexema == LEX_RIGHTHESIS) 
								callDepth--;
							k++;
						}
						k--;
						continue;
					}
					
					if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
					{
						IT::IDDATATYPE rightType = it.table[lt.table[k].idxTI].iddatatype;
						if (isBitOp && rightType == IT::STR)
						{
							Log::WriteError(log, Error::getterrorin(424, lt.table[i].sn, 0));
							isValid = false;
						}
						if (leftType != rightType)
						{
							Log::WriteError(log, Error::getterrorin(410, lt.table[i].sn, 0));
							isValid = false;
						}
						
					}
				}
				if (hasStr && hasNonConcat)
				{
					Log::WriteError(log, Error::getterrorin(424, lt.table[i].sn, 0));
					isValid = false;
				}
				if (hasSym && hasArith)
				{
					Log::WriteError(log, Error::getterrorin(425, lt.table[i].sn, 0));
					isValid = false;
				}
			}
			break;
		}
		case LEX_ID: {
			if (ent.idxTI == TI_NULLIDX) {
				break;
			}

			{
				IT::Entry& cur = it.table[ent.idxTI];
				char prev1 = i >= 1 ? lt.table[i - 1].lexema : '\0';
				char prev2 = i >= 2 ? lt.table[i - 2].lexema : '\0';

				// поле после точки: его уже проверил case LEX_DOT
				if (prev1 == LEX_DOT)
					break;

				// имя структуры допустимо только после 'structure' и 'declare'
				if (cur.idtype == IT::S)
				{
					if (prev1 != LEX_STRUCTURE && prev1 != LEX_DECLARE)
					{
						Log::WriteError(log, Error::getterrorin(428, lt.table[i].sn, 0));
						isValid = false;
					}
					break;
				}

				// имя переменной в 'declare point p;' - это объявление, его обработал LEX_DECLARE
				if (prev2 == LEX_DECLARE && prev1 == LEX_ID &&
					lt.table[i - 1].idxTI != TI_NULLIDX &&
					it.table[lt.table[i - 1].idxTI].idtype == IT::S)
					break;

				// переменная-структура допустима только перед точкой
				if (cur.iddatatype == IT::STRUCT && !isStructVarBeforeDot(i))
				{
					Log::WriteError(log, Error::getterrorin(427, lt.table[i].sn, 0));
					isValid = false;
					// проверка «объявлена ли» ниже всё равно выполнится
				}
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
					(lt.table[i - 2].lexema == LEX_LEFTHESIS || lt.table[i - 2].lexema == LEX_COMMA)) ||
				(i >= 3 && lt.table[i - 1].lexema == LEX_TYPE && lt.table[i - 2].lexema == LEX_UNS &&  
					(lt.table[i - 3].lexema == LEX_LEFTHESIS || lt.table[i - 3].lexema == LEX_COMMA));
			if (isParamDeclName)
				break;

			std::string rawId = it.table[lt.table[i].idxTI].id;
			std::string cleanName = getCleanId(rawId, currentFuncName, inFunction);
			if (rawId == "tell")
			{
				char before = i > 0 ? lt.table[i - 1].lexema : '\0';
				bool asStatement = before == LEX_SEMICOLON || before == LEX_LEFTBRACE || before == LEX_BRACELET;
				bool argIsVar = i + 3 < lt.size && lt.table[i + 2].lexema == LEX_ID &&
					(lt.table[i + 3].lexema == LEX_RIGHTHESIS ||
						(lt.table[i + 3].lexema == LEX_DOT && i + 5 < lt.size && lt.table[i + 5].lexema == LEX_RIGHTHESIS));
				if (!asStatement || !argIsVar)
				{
					Log::WriteError(log, Error::getterrorin(432, lt.table[i].sn, 0)); // tell: аргумент должен быть переменной, вызов только оператором
					isValid = false;
				}
			}
			if (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_LEFTHESIS)
			{
				if (!declaredFuncs.count(rawId) && it.table[lt.table[i].idxTI].idtype != IT::STDL) {
					Log::WriteError(log, Error::getterrorin(406, lt.table[i].sn, 0));
					isValid = false;
				}
				if (inFunction && braceDepth > 0 && !currentFuncKey.empty() && rawId == currentFuncKey)
				{
					Log::WriteError(log, Error::getterrorin(435, lt.table[i].sn, 0));
					isValid = false;
				}

				{
					bool hasS = false, hasBad = false;
					int d2 = 1;
					for (int q = i + 2; q < lt.size && d2 > 0; q++)
					{
						char l = lt.table[q].lexema;
						if (l == LEX_LEFTHESIS) 
							d2++;
						else if (l == LEX_RIGHTHESIS) 
							d2--;
						else if (l == LEX_COMMA && d2 == 1) { 
							if (hasS && hasBad) 
								break; 
							hasS = hasBad = false; }
						else if ((l == LEX_ID || l == LEX_LITERAL) && lt.table[q].idxTI != TI_NULLIDX &&
							it.table[lt.table[q].idxTI].iddatatype == IT::STR) 
							hasS = true;
						else if (l == LEX_MINUS || l == LEX_STAR || l == LEX_DIRSLASH || l == LEX_DEGREE) 
							hasBad = true;
					}
					if (hasS && hasBad)
					{
						Log::WriteError(log, Error::getterrorin(424, lt.table[i].sn, 0));
						isValid = false;
					}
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

						if (depth == 1 && isStructVarBeforeDot(pos)) { 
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
						Log::WriteError(log, Error::getterrorin(415, lt.table[i].sn, 0));
						isValid = false;
					}
					else
						for (int idx = 0; idx < expected.size(); ++idx)
						{
							if (expected[idx].count(actualArgTypes[idx]) == 0)
							{
								Log::WriteError(log, Error::getterrorin(416, lt.table[i].sn, 0));
								isValid = false;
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
					Log::WriteError(log, Error::getterrorin(406, lt.table[i].sn, 0));
					isValid = false;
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

				if (!checkNumberBounds(it.table[ent.idxTI], ent.sn, isNegative, log))
				{
					isValid = false;
				}
			}
			break;
		}
		case LEX_STRUCTURE:
		{
			structPending = true;
			structFieldIdx.clear();
			if (i + 1 < lt.size && lt.table[i + 1].idxTI != TI_NULLIDX)
			{
				std::string sname = it.table[lt.table[i + 1].idxTI].id;
				// имя структуры не должно совпадать с функцией, глобальной переменной
				// или другой структурой
				if (declaredFuncs.count(sname) || globalVars.count(sname) || !declaredStructs.insert(sname).second)
				{
					Log::WriteError(log, Error::getterrorin(407, lt.table[i].sn, 0));
					isValid = false;
				}
			}
			break;
		}
		case LEX_DOT:
		{
			bool ok = i > 0 && i + 1 < lt.size &&
				lt.table[i - 1].lexema == LEX_ID && lt.table[i - 1].idxTI != TI_NULLIDX &&
				lt.table[i + 1].lexema == LEX_ID && lt.table[i + 1].idxTI != TI_NULLIDX;
			if (ok)
			{
				IT::Entry& var = it.table[lt.table[i - 1].idxTI];
				IT::Entry& fld = it.table[lt.table[i + 1].idxTI];
				ok = var.iddatatype == IT::STRUCT && var.idtype != IT::S &&
					fld.idtype == IT::FIELD;
				if (ok && strcmp(var.structType, fld.structType) != 0)
				{
					Log::WriteError(log, Error::getterrorin(430, lt.table[i].sn, 0)); // поле другой структуры
					isValid = false;
					break;
				}
			}
			if (!ok)
			{
				Log::WriteError(log, Error::getterrorin(429, lt.table[i].sn, 0));     // '.' не у переменной-структуры
				isValid = false;
			}
			break;
		}
		case LEX_REPEAT:
		{
			int k = i + 1;
			while (k < lt.size && lt.table[k].lexema != LEX_TIMES && lt.table[k].lexema != LEX_LEFTBRACE)
			{
				if (isVoidCall(k))
				{
					Log::WriteError(log, Error::getterrorin(433, lt.table[i].sn, 0));
					isValid = false;
				}
				if (isStructVarBeforeDot(k)) 
				{ 
					k++; 
					continue; 
				}
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (e.iddatatype == IT::STR || e.iddatatype == IT::CH)
					{
						Log::WriteError(log, Error::getterrorin(420, lt.table[i].sn, 0));
						isValid = false;
					}	
				}
				k++;
			}
			//ЗДЕСЬ ЕСТЬ ЕЩЁ БАГ 5-8 не ошибка хотя должно
			int a = i + 1, b = k - 1;                      
			while (a < b && lt.table[a].lexema == LEX_LEFTHESIS && lt.table[b].lexema == LEX_RIGHTHESIS) 
			{ 
				a++;
				b--;
			}
			bool neg = (a < b && lt.table[a].lexema == LEX_MINUS);
			if (neg) a++;
			if (a == b && lt.table[a].lexema == LEX_LITERAL)  
			{
				long long val = it.table[lt.table[a].idxTI].value.vint;
				if (neg) val = -val;
				if (val < 1)
				{
					Log::WriteError(log, Error::getterrorin(426, lt.table[i].sn, 0));
					isValid = false;
				}
			}
			break;
		}
		case LEX_UNTIL:
		{
			int k = i + 1;
			while (k < lt.size && lt.table[k].lexema != LEX_LEFTBRACE && lt.table[k].lexema != LEX_SEMICOLON)
			{
				if (isVoidCall(k))
				{
					Log::WriteError(log, Error::getterrorin(433, lt.table[i].sn, 0));
					isValid = false;
				}
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (e.iddatatype == IT::STR || e.iddatatype == IT::CH)
					{
						Log::WriteError(log, Error::getterrorin(421, lt.table[i].sn, 0));
						isValid = false;
					}
				}
				k++;
			}
			break;
		}
		case LEX_IF:
		{
			// В условии if проверяем идентичность типов операндов (строки допустимы, но только со строками)
			int k = i + 1;
			bool hasType = false;
			IT::IDDATATYPE condType = IT::INT;

			while (k < lt.size && lt.table[k].lexema != LEX_LEFTBRACE)
			{
				if (isVoidCall(k))
				{
					Log::WriteError(log, Error::getterrorin(433, lt.table[i].sn, 0));
					isValid = false;
				}
				if (isStructVarBeforeDot(k)) { 
					k++; 
					continue; 
				}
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
						auto isNum = [](IT::IDDATATYPE t) { return t == IT::INT || t == IT::UNSINT; };
						bool compatible = (isNum(condType) && isNum(e.iddatatype));
						if (!compatible)
						{
							Log::WriteError(log, Error::getterrorin(423, lt.table[i].sn, 0));
							isValid = false;
						}
					}
				}
				k++;
			}
			break;
		}
		case LEX_CYCLE:
		{
			int k = i + 1;
			if (isVoidCall(k))
			{
				Log::WriteError(log, Error::getterrorin(433, lt.table[i].sn, 0));
				isValid = false;
			}
			while (k < lt.size && lt.table[k].lexema != LEX_LEFTBRACE)
			{
				char lex = lt.table[k].lexema;
				if ((lex == LEX_ID || lex == LEX_LITERAL) && lt.table[k].idxTI != TI_NULLIDX)
				{
					IT::Entry e = it.table[lt.table[k].idxTI];
					if (e.iddatatype == IT::STR || e.iddatatype == IT::CH)
					{
						Log::WriteError(log, Error::getterrorin(422, lt.table[i].sn, 0));
						isValid = false;
					}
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
		Log::WriteError(log, Error::getterrorin(401, 0, 0));
		isValid = false;
	}

	return isValid;
}
