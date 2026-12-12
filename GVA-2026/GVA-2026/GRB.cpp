#include "stdafx.h"

#define GRB_ERROR_SERIES 600

namespace GRB {
	//цепочка
	Rule::Chain::Chain(
		short psize,                 // количество символов в цепочке
		GRBALPHABET s, ...           // символы  (терминал или нетерминал)
	) {
		size = psize;
		nt = new GRBALPHABET[size];
		int* p = (int*)&s;
		for (short i = 0; i < psize; ++i) {
			nt[i] = (GRBALPHABET)p[i];
		}
	}
	Rule::Chain::Chain() { size = 0; nt = 0; }

	char* Rule::Chain::getCChain(char* b) {   // получить правую сторону правила
		for (short i = 0; i < size; i++) {
			b[i] = Chain::alphabet_to_char(nt[i]);
		}
		b[size] = 0;
		return b;
	}

	//правило

	Rule::Rule(
		GRBALPHABET pnn,         // нетерминал  ( < 0 )
		int iderrorP,             // идентификатор диагностического сообщения (Error)
		short psize,             // количество цепочек - правых частей правила
		Chain c, ...             // множество цепочек - правых частей правила
	)
	{
		nn = pnn;
		iderror = iderrorP;
		size = psize;
		chains = new Chain[size];
		Chain* cur = &c;
		for (int i = 0; i < psize; i++) {
			chains[i] = cur[i];
		}
	}
	Rule::Rule() { nn = 0x00; size = 0; };

	char* Rule::getCRule(              // получить правило в виде N->цепочка (для распечатки)
		char* b,                 // буфер
		short nchain             // номер цепочки (правой части) в правиле
	) {
		char buf[200];
		b[0] = Chain::alphabet_to_char(nn);
		b[1] = '-';
		b[2] = '>';
		b[3] = 0x0;
		chains[nchain].getCChain(buf);

		strcat_s(b, sizeof(buf) + 5, buf);
		return b;
	}

	short Rule::getNextChain(    // получить следующую за j подходящую цепочку, вернуть ее номер или -1
		GRBALPHABET t,           // первый символ цепочки
		Rule::Chain& pchain,     // возвращаемая цепочка
		short j                  // номер цепочки
	) {
		short rs = -1;
		while (j < size)
		{
			if (chains[j].size > 0 && chains[j].nt != nullptr && chains[j].nt[0] == t)
			{
				rs = j;
				pchain = chains[rs];
				break;
			}
			j++;
		}
		return rs;
	}

	Greibach::Greibach(
		GRBALPHABET pstartN,     // стартовый символ
		GRBALPHABET pstbottomT,  // дно стека
		short psize,             // количество правил
		Rule r, ...              // правила
	) {
		size = psize;
		startN = pstartN;
		stbottomT = pstbottomT;
		rules = new Rule[size];
		Rule* cur = &r;
		for (int i = 0; i < psize; i++) {
			rules[i] = cur[i];
		}
	}
	Greibach::Greibach() {
		size = 0; startN = 0;  stbottomT = 0;  rules = 0;
	}


	short Greibach::getRule(               // получить  правило, возвращается номер правила или -1
		GRBALPHABET pnn,         // левый символ правила
		Rule& prule              // возвращаемое правило грамматики
	) {
		short rc = -1;
		short k = 0;
		while (k < size && rules[k].nn != pnn)
			k++;
		if (k < size)
			prule = rules[rc = k];
		return rc;
	}
	Rule Greibach::getRule(short n) {
		Rule rs;
		if (n < size)
			rs = rules[n];
		return rs;
	}



	Greibach getGreibach()
	{
		return Greibach(
			NS('S'), TS('$'),
			12,
			Rule(NS('S'), 600,
				21,
				// с параметрами (как было)
				Rule::Chain(12, TS('f'), TS('t'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),
				Rule::Chain(13, TS('f'), TS('t'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),

				Rule::Chain(13, TS('f'), TS('u'), TS('t'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),
				Rule::Chain(14, TS('f'), TS('u'), TS('t'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),
				// без параметров
				Rule::Chain(11, TS('f'), TS('t'), TS('i'), TS('('), TS(')'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),
				Rule::Chain(12, TS('f'), TS('t'), TS('i'), TS('('), TS(')'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),

				Rule::Chain(12, TS('f'), TS('u'), TS('t'), TS('i'), TS('('), TS(')'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),
				Rule::Chain(13, TS('f'), TS('u'), TS('t'), TS('i'), TS('('), TS(')'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}'), NS('S')),

				Rule::Chain(11, TS('f'), TS('t'), TS('b'), TS('('), TS(')'), TS('{'), NS('N'), TS('r'), NS('E'), TS(';'), TS('}')),
				Rule::Chain(10, TS('f'), TS('t'), TS('b'), TS('('), TS(')'), TS('{'), TS('r'), NS('E'), TS(';'), TS('}')),

				Rule::Chain(5, TS('d'), TS('t'), TS('i'), TS(';'), NS('S')),
				Rule::Chain(7, TS('d'), TS('t'), TS('i'), TS('='), NS('E'), TS(';'), NS('S')),

				Rule::Chain(6, TS('d'), TS('u'), TS('t'), TS('i'), TS(';'), NS('S')),
				Rule::Chain(8, TS('d'), TS('u'), TS('t'), TS('i'), TS('='), NS('E'), TS(';'), NS('S')),

				Rule::Chain(4, TS('d'), TS('t'), TS('i'), TS(';')),
				Rule::Chain(6, TS('d'), TS('t'), TS('i'), TS('='), NS('E'), TS(';')),

				Rule::Chain(5, TS('d'), TS('u'), TS('t'), TS('i'), TS(';')),
				Rule::Chain(7, TS('d'), TS('u'), TS('t'), TS('i'), TS('='), NS('E'), TS(';')),

				Rule::Chain(6, TS('z'), TS('i'), TS('{'), NS('P'), TS('}'), NS('S')),

				Rule::Chain(5, TS('d'), TS('i'), TS('i'), TS(';'), NS('S')),
				Rule::Chain(4, TS('d'), TS('i'), TS('i'), TS(';'))
			),
			Rule(NS('N'), 601,
				32,
				Rule::Chain(4, TS('d'), TS('t'), TS('i'), TS(';')),
				Rule::Chain(5, TS('d'), TS('t'), TS('i'), TS(';'), NS('N')),

				Rule::Chain(6, TS('d'), TS('t'), TS('i'), TS('='), NS('E'), TS(';')),
				Rule::Chain(7, TS('d'), TS('t'), TS('i'), TS('='), NS('E'), TS(';'), NS('N')),

				Rule::Chain(5, TS('d'), TS('u'), TS('t'), TS('i'), TS(';')),
				Rule::Chain(6, TS('d'), TS('u'), TS('t'), TS('i'), TS(';'), NS('N')),

				Rule::Chain(7, TS('d'), TS('u'), TS('t'), TS('i'), TS('='), NS('E'), TS(';')),
				Rule::Chain(8, TS('d'), TS('u'), TS('t'), TS('i'), TS('='), NS('E'), TS(';'), NS('N')),

				Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), TS(';')),
				Rule::Chain(6, TS('i'), TS('('), NS('W'), TS(')'), TS(';'), NS('N')),

				Rule::Chain(4, TS('i'), TS('('), TS(')'), TS(';')),          
				Rule::Chain(5, TS('i'), TS('('), TS(')'), TS(';'), NS('N')), 

				Rule::Chain(3, TS('i'), NS('A'), TS(';')),
				Rule::Chain(4, TS('i'), NS('A'), TS(';'), NS('N')),

				Rule::Chain(6, TS('g'), NS('E'), TS('x'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(7, TS('g'), NS('E'), TS('x'), TS('{'), NS('N'), TS('}'), NS('N')),

				Rule::Chain(8, TS('g'), TS('('), NS('E'), TS(')'), TS('x'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(9, TS('g'), TS('('), NS('E'), TS(')'), TS('x'), TS('{'), NS('N'), TS('}'), NS('N')),

				Rule::Chain(11, TS('?'), TS('('), NS('B'), TS(')'), TS('{'), NS('N'), TS('}'), TS('e'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(12, TS('?'), TS('('), NS('B'), TS(')'), TS('{'), NS('N'), TS('}'), TS('e'), TS('{'), NS('N'), TS('}'), NS('N')),

				// if без else
				Rule::Chain(7, TS('?'), TS('('), NS('B'), TS(')'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(8, TS('?'), TS('('), NS('B'), TS(')'), TS('{'), NS('N'), TS('}'), NS('N')),

				// while
				Rule::Chain(7, TS('w'), TS('('), NS('B'), TS(')'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(8, TS('w'), TS('('), NS('B'), TS(')'), TS('{'), NS('N'), TS('}'), NS('N')),

				// for (c): условие посередине тоже B
				Rule::Chain(12, TS('c'), TS('('), NS('E'), TS(','), NS('B'), TS(','), NS('E'), NS('A'), TS(')'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(13, TS('c'), TS('('), NS('E'), TS(','), NS('B'), TS(','), NS('E'), NS('A'), TS(')'), TS('{'), NS('N'), TS('}'), NS('N')),

				Rule::Chain(13, TS('c'), TS('('), NS('E'), NS('A'), TS(','), NS('B'), TS(','), NS('E'), NS('A'), TS(')'), TS('{'), NS('N'), TS('}')),
				Rule::Chain(14, TS('c'), TS('('), NS('E'), NS('A'), TS(','), NS('B'), TS(','), NS('E'), NS('A'), TS(')'), TS('{'), NS('N'), TS('}'), NS('N')),

				Rule::Chain(4, TS('d'), TS('i'), TS('i'), TS(';')),
				Rule::Chain(5, TS('d'), TS('i'), TS('i'), TS(';'), NS('N')),

				// присваивание полю: p.x = ...;
				Rule::Chain(4, TS('i'), NS('Q'), NS('A'), TS(';')),
				Rule::Chain(5, TS('i'), NS('Q'), NS('A'), TS(';'), NS('N'))
			),
			Rule(NS('E'), 602,
				20,
				Rule::Chain(2, TS('~'), NS('E')),         
				Rule::Chain(3, TS('~'), NS('E'), NS('M')),

				Rule::Chain(2, TS('-'), NS('E')),         
				Rule::Chain(3, TS('-'), NS('E'), NS('M')),

				Rule::Chain(2, TS('+'), NS('E')),
				Rule::Chain(3, TS('+'), NS('E'), NS('M')),

				Rule::Chain(2, TS('y'), NS('E')),         
				Rule::Chain(3, TS('y'), NS('E'), NS('M')),

				Rule::Chain(1, TS('i')),
				Rule::Chain(1, TS('l')),
	

				Rule::Chain(4, TS('i'), TS('('), NS('W'), TS(')')),
				Rule::Chain(3, TS('('), NS('E'), TS(')')),

				Rule::Chain(3, TS('i'), TS('('), TS(')')),          
				Rule::Chain(4, TS('i'), TS('('), TS(')'), NS('M')), 

				Rule::Chain(2, TS('i'), NS('M')),
				Rule::Chain(2, TS('l'), NS('M')),

				Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('M')),
				Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),

				Rule::Chain(2, TS('i'), NS('Q')),          // p.x
				Rule::Chain(3, TS('i'), NS('Q'), NS('M'))  // p.x + ...
			),
			
			Rule(NS('M'), 603,
				16,
				Rule::Chain(2, TS('+'), NS('E')),
				Rule::Chain(3, TS('+'), NS('E'), NS('M')),

				Rule::Chain(2, TS('-'), NS('E')),
				Rule::Chain(3, TS('-'), NS('E'), NS('M')),

				Rule::Chain(2, TS('*'), NS('E')),
				Rule::Chain(3, TS('*'), NS('E'), NS('M')),

				Rule::Chain(2, TS('/'), NS('E')),
				Rule::Chain(3, TS('/'), NS('E'), NS('M')),

				Rule::Chain(2, TS('^'), NS('E')),
				Rule::Chain(3, TS('^'), NS('E'), NS('M')),

				Rule::Chain(2, TS('&'), NS('E')),
				Rule::Chain(3, TS('&'), NS('E'), NS('M')),

				Rule::Chain(2, TS('o'), NS('E')),
				Rule::Chain(3, TS('o'), NS('E'), NS('M')),

				Rule::Chain(2, TS('p'), NS('E')),
				Rule::Chain(3, TS('p'), NS('E'), NS('M'))
			),
			Rule(NS('C'), 604,
				12,
				Rule::Chain(2, TS('q'), NS('E')),
				Rule::Chain(3, TS('q'), NS('E'), NS('L')),

				Rule::Chain(2, TS('!'), NS('E')),
				Rule::Chain(3, TS('!'), NS('E'), NS('L')),

				Rule::Chain(2, TS('>'), NS('E')),
				Rule::Chain(3, TS('>'), NS('E'), NS('L')),

				Rule::Chain(2, TS('<'), NS('E')),
				Rule::Chain(3, TS('<'), NS('E'), NS('L')),

				Rule::Chain(2, TS('#'), NS('E')),
				Rule::Chain(3, TS('#'), NS('E'), NS('L')),

				Rule::Chain(2, TS('m'), NS('E')),
				Rule::Chain(3, TS('m'), NS('E'), NS('L'))
			),
			
			
			Rule(NS('A'), 605,
				1,
				Rule::Chain(2, TS('='), NS('E'))
			),
			Rule(NS('F'), 606,
				4,
				Rule::Chain(2, TS('t'), TS('i')),
				Rule::Chain(4, TS('t'), TS('i'), TS(','), NS('F')),
				Rule::Chain(3, TS('u'),TS('t'), TS('i')),
				Rule::Chain(5, TS('u'),TS('t'), TS('i'), TS(','), NS('F'))
			),
			Rule(NS('W'), 607,
			36,
			// ---- последний аргумент ----
				Rule::Chain(1, TS('i')),
				Rule::Chain(2, TS('i'), NS('M')),
				Rule::Chain(3, TS('i'), TS('('), TS(')')),
				Rule::Chain(4, TS('i'), TS('('), TS(')'), NS('M')),
				Rule::Chain(4, TS('i'), TS('('), NS('W'), TS(')')),
				Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('M')),

				Rule::Chain(1, TS('l')),
				Rule::Chain(2, TS('l'), NS('M')),

				Rule::Chain(3, TS('('), NS('E'), TS(')')),
				Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),

				Rule::Chain(2, TS('~'), NS('E')),
				Rule::Chain(3, TS('~'), NS('E'), NS('M')),
				Rule::Chain(2, TS('-'), NS('E')),
				Rule::Chain(3, TS('-'), NS('E'), NS('M')),
				Rule::Chain(2, TS('y'), NS('E')),
				Rule::Chain(3, TS('y'), NS('E'), NS('M')),

			
				Rule::Chain(3, TS('i'), TS(','), NS('W')),
				Rule::Chain(4, TS('i'), NS('M'), TS(','), NS('W')),
				Rule::Chain(5, TS('i'), TS('('), TS(')'), TS(','), NS('W')),
				Rule::Chain(6, TS('i'), TS('('), TS(')'), NS('M'), TS(','), NS('W')),
				Rule::Chain(6, TS('i'), TS('('), NS('W'), TS(')'), TS(','), NS('W')),
				Rule::Chain(7, TS('i'), TS('('), NS('W'), TS(')'), NS('M'), TS(','), NS('W')),

				Rule::Chain(3, TS('l'), TS(','), NS('W')),
				Rule::Chain(4, TS('l'), NS('M'), TS(','), NS('W')),

				Rule::Chain(5, TS('('), NS('E'), TS(')'), TS(','), NS('W')),
				Rule::Chain(6, TS('('), NS('E'), TS(')'), NS('M'), TS(','), NS('W')),

				Rule::Chain(4, TS('~'), NS('E'), TS(','), NS('W')),
				Rule::Chain(5, TS('~'), NS('E'), NS('M'), TS(','), NS('W')),
				Rule::Chain(4, TS('-'), NS('E'), TS(','), NS('W')),
				Rule::Chain(5, TS('-'), NS('E'), NS('M'), TS(','), NS('W')),
				Rule::Chain(4, TS('y'), NS('E'), TS(','), NS('W')),
				Rule::Chain(5, TS('y'), NS('E'), NS('M'), TS(','), NS('W')),

				Rule::Chain(2, TS('i'), NS('Q')),
				Rule::Chain(3, TS('i'), NS('Q'), NS('M')),
				Rule::Chain(4, TS('i'), NS('Q'), TS(','), NS('W')),
				Rule::Chain(5, TS('i'), NS('Q'), NS('M'), TS(','), NS('W'))
			),
			Rule(NS('L'), 609,
				2,
				Rule::Chain(2, TS('j'), NS('B')),
				Rule::Chain(2, TS('k'), NS('B'))
			),
			Rule(NS('B'), 610,
			17,
			// группа в скобках: (условие) [and/or ...]
				Rule::Chain(3, TS('('), NS('B'), TS(')')),
				Rule::Chain(4, TS('('), NS('B'), TS(')'), NS('L')),

				// сравнение, где первый операнд — выражение в скобках: (a+b) > c
				Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('C')),
				Rule::Chain(5, TS('('), NS('E'), TS(')'), NS('M'), NS('C')),

				// not
				Rule::Chain(2, TS('y'), NS('B')),

				// сравнение, первый операнд — идентификатор
				Rule::Chain(2, TS('i'), NS('C')),
				Rule::Chain(3, TS('i'), NS('M'), NS('C')),
				Rule::Chain(4, TS('i'), TS('('), TS(')'), NS('C')),
				Rule::Chain(5, TS('i'), TS('('), TS(')'), NS('M'), NS('C')),
				Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('C')),
				Rule::Chain(6, TS('i'), TS('('), NS('W'), TS(')'), NS('M'), NS('C')),

				// сравнение, первый операнд — литерал
				Rule::Chain(2, TS('l'), NS('C')),
				Rule::Chain(3, TS('l'), NS('M'), NS('C')),

				// унарные операции в первом операнде
				Rule::Chain(3, TS('-'), NS('E'), NS('C')),
				Rule::Chain(3, TS('~'), NS('E'), NS('C')),

				Rule::Chain(3, TS('i'), NS('Q'), NS('C')),          // if (p.x > 3)
				Rule::Chain(4, TS('i'), NS('Q'), NS('M'), NS('C'))
			),
			Rule(NS('P'), 611,
				4,
				Rule::Chain(4, TS('d'), TS('t'), TS('i'), TS(';')),
				Rule::Chain(5, TS('d'), TS('t'), TS('i'), TS(';'), NS('P')),
				Rule::Chain(5, TS('d'), TS('u'), TS('t'), TS('i'), TS(';')),
				Rule::Chain(6, TS('d'), TS('u'), TS('t'), TS('i'), TS(';'), NS('P'))
			),
			Rule(NS('Q'), 612,
				1,
				Rule::Chain(2, TS('.'), TS('i'))
			)
		);

	}
}