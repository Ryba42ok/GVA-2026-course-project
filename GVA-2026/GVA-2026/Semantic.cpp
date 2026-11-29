#include "stdafx.h"
#include <vector>
#include <set>
#include <string>


bool SemanticCheck(Lexer::LEX& tables)
{
	int braceDepth = 0;
	bool sem_ok = true;

	int baseCount = 0;
	bool inFunction = false;
	IT::IDDATATYPE currentFuncType = IT::IDDATATYPE::INT;

	std::set<std::string> globalVars;
	std::set<std::string> declaredFuncs;
	std::set<std::string> allVarNames;
	std::vector<ScopeBlock> scopes;
	std::set<std::string> currentLocals;

	LT::LexTable& lt = tables.lt;
	IT::IdTable& it = tables.it;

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
					if (!currentLocals.insert(name).second || globalVars.count(name))
					{
						sem_ok = false;
						throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
					}
					allVarNames.insert(name);
				}
				else
				{
					if (!globalVars.insert(name).second)
					{
						sem_ok = false;
						throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
					}
					allVarNames.insert(name);
				}
				break;

			}
		}
		case LEX_LEFTBRACE:
		{
			if (inFunction)
			{
				braceDepth++; // Углубляемся внутрь функции/блока
			}
			break;
		}
		case LEX_FUNC:
		{
			int idIndx = i + 2;
			IT::IDDATATYPE funcType = IT::IDDATATYPE::INT;
			
			if (i + 1 < lt.size && lt.table[i + 1].lexema == LEX_UNS)
			{
				idIndx = i + 3;
			}

			if (idIndx < lt.size && lt.table[idIndx - 1].lexema == LEX_TYPE && lt.table[idIndx - 1].idxTI != TI_NULLIDX)
			{
				funcType = it.table[lt.table[idIndx].idxTI].iddatatype;
			}

			if (idIndx < lt.size && lt.table[idIndx].lexema == LEX_ID && lt.table[idIndx].idxTI != TI_NULLIDX)
			{
				const char* funcName = it.table[lt.table[idIndx].idxTI].id;

				if (allVarNames.count(funcName))
				{
					sem_ok = false;
					throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
				}
				if (!declaredFuncs.insert(funcName).second)
				{
					sem_ok = false;
					throw ERROR_THROW_IN(407, lt.table[i].sn, 0);
				}
			}

			inFunction = true;
			currentFuncType = funcType;
			currentLocals.clear();
			break;
		}
		case LEX_RETURN:
		{
			if (!inFunction)
			{
				sem_ok = false;
				throw ERROR_THROW_IN(412, lt.table[i].sn, 0);
			}

			if (i + 2 < lt.size && lt.table[i + 1].idxTI != TI_NULLIDX)
			{
				IT::IDDATATYPE retType = it.table[lt.table[i + 1].idxTI].iddatatype;
				if (retType != currentFuncType)
				{
					if (currentFuncType == IT::IDDATATYPE::UNSINT && retType == IT::IDDATATYPE::INT)
					{
						int val = it.table[lt.table[i+1].idxTI].value.vint;
						if (val < 0)
						{
							throw ERROR_THROW_IN(411, lt.table[i].sn, 0);
						}
						break;
					}
					sem_ok = false;
					throw ERROR_THROW_IN(411, lt.table[i].sn, 0);
				}
			}
			break;
		}
		case LEX_BRACELET:
		{
			if (inFunction)
			{
				braceDepth--;

				// Функция завершилась ТОЛЬКО если закрылась самая внешняя скобка
				if (braceDepth == 0)
				{
					inFunction = false;
					currentLocals.clear();
				}
			}
			break;
		}
		case LEX_EQUALS:
		{
			if (i > 0 && lt.table[i - 1].idxTI != TI_NULLIDX)
			{
				IT::IDDATATYPE leftType = it.table[lt.table[i - 1].idxTI].iddatatype;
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
						if (leftType != rightType)
						{
							if (leftType == IT::IDDATATYPE::UNSINT && rightType == IT::IDDATATYPE::INT)
							{
								int val = it.table[lt.table[i + 1].idxTI].value.vint;
								if (val < 0)
								{
									throw ERROR_THROW_IN(411, lt.table[i].sn, 0);
								}
								break;
							}
							throw ERROR_THROW_IN(410, lt.table[k].sn, 0);
						}
					}
				}
			}
			break;
		}
		default:
			break;
		}
		
	}

	if (baseCount == 0)
	{
		throw ERROR_THROW_IN(401, 0, 0); // подставьте ваш код отсутствия base()
	}

	std::cout << "Без ошибок";
	return false;
}
