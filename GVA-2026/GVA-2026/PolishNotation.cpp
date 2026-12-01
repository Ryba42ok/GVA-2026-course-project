#include "stdafx.h"
#include <stack>
#include <vector>

namespace PolNot {

	int getPriority(char ch) {
		if (ch == LEX_PLUS || ch == LEX_MINUS)
			return 1;
		if (ch == LEX_STAR || ch == LEX_DIRSLASH)
			return 2;
		if (ch == LEX_DEGREE)
			return 3;

		return 0;
	}
	
	bool PolishNotation(int pos, LT::LexTable& lt, IT::IdTable& it) {
		bool isExpr = false;
		int TransfPos = 1;
		for (int i = pos; i < lt.size && LT::GetEntry(lt, i).lexema != LEX_SEMICOLON; i++)
		{
			if (LT::GetEntry(lt, i).lexema == LEX_EQUALS || LT::GetEntry(lt, i).lexema == LEX_RETURN) {
				isExpr = true;
				break;
			}
			TransfPos++;
		}

		if (!isExpr)
			return false;

		std::stack<LT::Entry> st;
		std::vector<LT::Entry> buf;
		std::stack<int> funcArgCounts;
		std::stack<bool> parenIsFunc;

		int commaCount = 1;
		int semicomaPos = -1;
		bool isFunc = false;


		for (int i = pos + TransfPos; i < lt.size; i++) {

			LT::Entry cur = LT::GetEntry(lt, i);
			switch (cur.lexema)
			{
			case LEX_SEMICOLON: {
				semicomaPos = i;
				while (!st.empty())
				{
					buf.push_back(st.top());
					st.pop();
				}
				goto redactLT;
			}
			case LEX_LEFTHESIS:
			{
				st.push(cur);
				bool callFlag = false;
				if (!buf.empty() && buf.back().lexema == LEX_ID &&
					buf.back().idxTI != TI_NULLIDX && buf.back().idxTI < it.size &&
					(IT::GetEntry(it, buf.back().idxTI).idtype == IT::F ||
					IT::GetEntry(it, buf.back().idxTI).idtype == IT::STDL))
				{
					callFlag = true;
					funcArgCounts.push(1);
				}
				parenIsFunc.push(callFlag);
				break;
			}
			case LEX_COMMA:
			{
				while (!st.empty() && st.top().lexema != LEX_LEFTHESIS)
				{
					buf.push_back(st.top());
					st.pop();
				}
				if (!funcArgCounts.empty() && !parenIsFunc.empty() && parenIsFunc.top())
				{
					funcArgCounts.top()++;
				}
				break;
			}
			case LEX_RIGHTHESIS:
			{
				while (!st.empty() && st.top().lexema != LEX_LEFTHESIS)
				{
					buf.push_back(st.top());
					st.pop();
				}
				if (!st.empty() && st.top().lexema == LEX_LEFTHESIS)
				{
					st.pop();
				}

				if (!parenIsFunc.empty())
				{
					if (parenIsFunc.top() && !funcArgCounts.empty())
					{
						int args = funcArgCounts.top();
						funcArgCounts.pop();

						LT::Entry ent1('@', lt.table[pos].sn);
						LT::Entry ent2((char)(args + '0'), lt.table[pos].sn);

						buf.push_back(ent1);
						buf.push_back(ent2);
					}
					parenIsFunc.pop();
				}
				break;
			}
			case LEX_ID:
			case LEX_LITERAL:
			{
				buf.push_back(cur);
				if (IT::GetEntry(it, cur.idxTI).idtype == IT::F || IT::GetEntry(it, cur.idxTI).idtype == IT::STDL)
				{
					isFunc = true;
				}
				break;
			}
			default: {
				while (!st.empty() && (getPriority(st.top().lexema) >= getPriority(cur.lexema)))
				{
					buf.push_back(st.top());
					st.pop();
				}
				st.push(cur);
				break;
			}
			}
		}

		redactLT:

		for (int i = 0; i < buf.size(); i++)
		{
			lt.table[i + pos + TransfPos] = buf[i];
		}

		for (int i = buf.size() + pos + TransfPos; i < semicomaPos; i++)
		{
			lt.table[i].lexema = LEX_EMPTY;
		}

		for (int i = pos; lt.table[i].lexema != LEX_SEMICOLON; i++)
		{
			std::cout << lt.table[i].lexema << ' ';
		}

		return true;
	}

	void PolishNotationAll(LT::LexTable& lt, IT::IdTable& it) {
		for (int i = 0; i < lt.size; ++i) {
			if (LT::GetEntry(lt, i).lexema == LEX_CYCLE) {
				while (i < lt.size && LT::GetEntry(lt, i).lexema != LEX_RIGHTHESIS) {
					i++;
				}
				continue;
			}
			char ch = LT::GetEntry(lt, i).lexema;
			switch (ch)
			{
			case LEX_EQUALS:
			{
				int start = i - 1;
				PolishNotation(start, lt, it);
				while (i < lt.size && LT::GetEntry(lt, i).lexema != LEX_SEMICOLON) 
					i++;
				break;
			}
			case LEX_RETURN: 
			{
				int start = i;
				PolishNotation(start, lt, it);
				while (i < lt.size && LT::GetEntry(lt, i).lexema != LEX_SEMICOLON)
					i++;
				break;
			}
			default:
				break;
			}
		}
	}
}