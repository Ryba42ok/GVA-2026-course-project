#include "stdafx.h"
#include <stack>
#include <vector>
#include <cstring>

namespace PolNot {

	int getPriority(char ch) {
		switch (ch) {
		case LEX_COR:       return 1;
		case LEX_CAND:      return 2;
		case LEX_OR:        return 3;
		case LEX_XOR:       return 4;
		case LEX_AND:       return 5;
		case LEX_CONDEQUAL:
		case LEX_NOTEQ:     return 6;
		case LEX_LESS:
		case LEX_LESSOREQ:
		case LEX_MORE:
		case LEX_MOREOREQ:  return 7;
		case LEX_PLUS:
		case LEX_MINUS:     return 8;
		case LEX_STAR:
		case LEX_DIRSLASH:  return 9;
		case LEX_DEGREE:    return 10;
		case LEX_CNOT:
		case LEX_NOT:
		case LEX_UNARMIN:   return 11;
		default:            return 0;
		}
	}

	
	bool PolishNotation(int pos, LT::LexTable& lt, IT::IdTable& it, char to, int endPosFixed = -1) {
		if (pos < 0 || pos >= lt.size)
			return false;

		int exprStart = pos;
		int endPos = -1;

		if (endPosFixed >= 0) {
			endPos = endPosFixed;
			if (endPos > lt.size)
				return false;
		}
		else {
			bool foundPrefix = false;
			for (int i = pos; i < lt.size; i++) {
				char lex = LT::GetEntry(lt, i).lexema;
				if (lex == LEX_SEMICOLON || (to != '\0' && lex == to))
					break;
				if (lex == LEX_EQUALS || lex == LEX_RETURN ||
					lex == LEX_REPEAT || lex == LEX_IF ||
					lex == LEX_UNTIL || lex == LEX_CYCLE) {
					exprStart = i + 1;
					foundPrefix = true;
					break;
				}
			}
			if (!foundPrefix && to == '\0')
				return false;

			for (int i = exprStart; i < lt.size; i++) {
				char lex = LT::GetEntry(lt, i).lexema;
				if (lex == LEX_SEMICOLON || (to != '\0' && lex == to)) {
					endPos = i;
					break;
				}
			}
		}

		if (endPos <= exprStart)
			return false;

		std::stack<LT::Entry> st;
		std::vector<LT::Entry> buf;
		std::stack<int> funcArgCounts;
		std::stack<bool> parenIsFunc;
		char prevLex = '\0';
		int sn = lt.table[exprStart].sn;

		for (int i = exprStart; i < endPos; i++) {
			LT::Entry cur = LT::GetEntry(lt, i);
			switch (cur.lexema)
			{
			case LEX_LEFTHESIS:
			{
				st.push(cur);
				bool callFlag = false;
				if (prevLex == LEX_ID && !buf.empty() &&
					buf.back().lexema == LEX_ID &&
					buf.back().idxTI != TI_NULLIDX && buf.back().idxTI < it.size &&
					(IT::GetEntry(it, buf.back().idxTI).idtype == IT::F ||
						IT::GetEntry(it, buf.back().idxTI).idtype == IT::STDL))
				{
					callFlag = true;
					funcArgCounts.push(1);
				}
				parenIsFunc.push(callFlag);
				prevLex = LEX_LEFTHESIS;
				break;
			}
			case LEX_COMMA:
			{
				while (!st.empty() && st.top().lexema != LEX_LEFTHESIS) {
					buf.push_back(st.top());
					st.pop();
				}
				if (!funcArgCounts.empty() && !parenIsFunc.empty() && parenIsFunc.top())
					funcArgCounts.top()++;
				prevLex = LEX_COMMA;
				break;
			}
			case LEX_RIGHTHESIS:
			{
				while (!st.empty() && st.top().lexema != LEX_LEFTHESIS) {
					buf.push_back(st.top());
					st.pop();
				}
				if (!st.empty()) st.pop();

				if (!parenIsFunc.empty()) {
					if (parenIsFunc.top() && !funcArgCounts.empty()) {
						int args = funcArgCounts.top();
						funcArgCounts.pop();
						if (prevLex == LEX_LEFTHESIS)      // f() без аргументов
							args = 0;
						buf.push_back(LT::Entry('@', sn));
						buf.push_back(LT::Entry((char)(args + '0'), sn));
					}
					parenIsFunc.pop();
				}
				prevLex = LEX_RIGHTHESIS;
				break;
			}
			case LEX_ID:
			case LEX_LITERAL:
				buf.push_back(cur);
				prevLex = cur.lexema;
				break;
			case LEX_DOT:
				buf.push_back(cur);
				prevLex = LEX_DOT;
				break;

			default:
			{
				bool unaryCtx = (prevLex == '\0' || prevLex == LEX_LEFTHESIS ||
					prevLex == LEX_COMMA || getPriority(prevLex) > 0);

				if (cur.lexema == LEX_PLUS && unaryCtx)
					break;
				if (cur.lexema == LEX_MINUS && unaryCtx)
					cur.lexema = LEX_UNARMIN;

				int curPrio = getPriority(cur.lexema);
				if (curPrio > 0) {
					bool isRightAs = (cur.lexema == LEX_CNOT || cur.lexema == LEX_NOT ||
						cur.lexema == LEX_UNARMIN || cur.lexema == LEX_DEGREE);
					while (!st.empty() && st.top().lexema != LEX_LEFTHESIS &&
						getPriority(st.top().lexema) > 0) {
						int topPrio = getPriority(st.top().lexema);
						bool popCond = isRightAs ? (topPrio > curPrio) : (topPrio >= curPrio);
						if (!popCond) break;
						buf.push_back(st.top());
						st.pop();
					}
					st.push(cur);
					prevLex = cur.lexema;
				}
				break;
			}
			}
		}

		while (!st.empty()) {
			if (st.top().lexema != LEX_LEFTHESIS)
				buf.push_back(st.top());
			st.pop();
		}

		if (buf.empty())
			return false;

		int writeLen = (int)buf.size();
		if (exprStart + writeLen > endPos)
			writeLen = endPos - exprStart;

		for (int i = 0; i < writeLen; i++)
			lt.table[exprStart + i] = buf[i];

		for (int i = exprStart + writeLen; i < endPos; i++) {
			lt.table[i].lexema = LEX_EMPTY;
			lt.table[i].idxTI = TI_NULLIDX;
		}
		return true;
	}

	void PolishNotationAll(LT::LexTable& lt, IT::IdTable& it) {
		for (int i = 0; i < lt.size; ++i) {
			char ch = LT::GetEntry(lt, i).lexema;

			switch (ch)
			{
			case LEX_EQUALS:
			case LEX_RETURN:
			{
				PolishNotation(i, lt, it, '\0');
				while (i < lt.size && LT::GetEntry(lt, i).lexema != LEX_SEMICOLON)
					i++;
				break;
			}
			case LEX_REPEAT:
				PolishNotation(i, lt, it, LEX_TIMES);
				break;

			case LEX_IF:
			case LEX_UNTIL:
				PolishNotation(i, lt, it, LEX_LEFTBRACE);
				while (i < lt.size && LT::GetEntry(lt, i).lexema != LEX_LEFTBRACE)
					i++;
				break;

			case LEX_CYCLE:
			{
				int b = i;
				while (b < lt.size && LT::GetEntry(lt, b).lexema != LEX_LEFTBRACE) 
					b++;
				int close = b - 1;                    
				int c1 = -1, c2 = -1, depth = 0;
				for (int k = i + 2; k < close; k++) {
					char l = LT::GetEntry(lt, k).lexema;
					if (l == LEX_LEFTHESIS) depth++;
					else if (l == LEX_RIGHTHESIS) depth--;
					else if (l == LEX_COMMA && depth == 0) {
						if (c1 < 0) c1 = k; else if (c2 < 0) c2 = k;
					}
				}
				if (c1 > 0 && c2 > 0) {
					auto convertPart = [&](int a, int bnd) {
						int eq = -1, d = 0;
						for (int k = a; k < bnd; k++) {
							char l = LT::GetEntry(lt, k).lexema;
							if (l == LEX_LEFTHESIS) 
								d++;
							else if (l == LEX_RIGHTHESIS) 
								d--;
							else if (l == LEX_EQUALS && d == 0) { 
								eq = k;
								break; 
							}
						}
						if (eq >= 0)
							PolishNotation(eq + 1, lt, it, '\0', bnd);
					};
					convertPart(i + 2, c1);                             
					PolishNotation(c1 + 1, lt, it, '\0', c2);           
					convertPart(c2 + 1, close);
				}
				i = b;
				break;
			}
			case LEX_ID:
			{
				if (i + 1 >= lt.size || LT::GetEntry(lt, i + 1).lexema != LEX_LEFTHESIS) 
					break;
				char prev = i > 0 ? LT::GetEntry(lt, i - 1).lexema : '\0';
				if (prev != LEX_SEMICOLON && prev != LEX_LEFTBRACE && prev != LEX_BRACELET) 
					break;
				int idx = lt.table[i].idxTI;
				if (idx == TI_NULLIDX) 
					break;
				const char* nm = it.table[idx].id;
				if (strcmp(nm, "tell") == 0 || strcmp(nm, "swap") == 0) 
					break;
				int end = i;
				while (end < lt.size && LT::GetEntry(lt, end).lexema != LEX_SEMICOLON) 
					end++;
				PolishNotation(i, lt, it, '\0', end);
				i = end;
				break;
			}
			default:
				break;
			}
		}
	}
}