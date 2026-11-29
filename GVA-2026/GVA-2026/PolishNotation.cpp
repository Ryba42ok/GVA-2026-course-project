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
			if (LT::GetEntry(lt, i).lexema == LEX_EQUALS) {
				isExpr = true;
				break;
			}
			TransfPos++;
		}

		if (!isExpr)
			return false;

		std::stack<LT::Entry> st;
		std::vector<LT::Entry> buf;

		int commaCount = 1;
		int semicomaPos = -1;
		bool isFunc = false;


		for (int i = pos + TransfPos; i < lt.size; i++) {

			LT::Entry cur = LT::GetEntry(lt, i);

			if (cur.lexema == LEX_SEMICOLON) {
				semicomaPos = i;
				while (!st.empty())
				{
					buf.push_back(st.top());
					st.pop();
				}
				break;
			}

			if (cur.lexema == LEX_LEFTHESIS || cur.lexema == '[')
			{

				st.push(cur);
			}
			else if (cur.lexema == LEX_COMMA)
			{
				while (!st.empty() && st.top().lexema != '[' && st.top().lexema != LEX_LEFTHESIS)
				{
					buf.push_back(st.top());
					st.pop();
				}
				if (isFunc)
				{
					commaCount++;
				}
			}
			else if (cur.lexema == LEX_RIGHTHESIS)
			{

				while (!st.empty() && st.top().lexema != LEX_LEFTHESIS)
				{
					buf.push_back(st.top());
					st.pop();
				}
				if (!st.empty())
					st.pop();

				if (isFunc)
				{
					LT::Entry ent1('@', lt.table[pos].sn);
					LT::Entry ent2((char)(commaCount + '0'), lt.table[pos].sn);

					buf.push_back(ent1);
					buf.push_back(ent2);

					commaCount = 1;
					isFunc = false;
				}
			}
			else if (cur.lexema == LEX_ID || cur.lexema == LEX_LITERAL) {
				buf.push_back(cur);
				if (IT::GetEntry(it, cur.idxTI).idtype == IT::F)
				{
					isFunc = true;
				}
			}
			else {
				while (!st.empty() && (getPriority(st.top().lexema) >= getPriority(cur.lexema)))
				{
					buf.push_back(st.top());
					st.pop();
				}
				st.push(cur);
			}
		}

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
			if (LT::GetEntry(lt, i).lexema == LEX_EQUALS) {

				int start = i - 1;
				PolishNotation(start, lt, it);
				while (i < lt.size && LT::GetEntry(lt, i).lexema != LEX_SEMICOLON) i++;
			}
		}
	}
}