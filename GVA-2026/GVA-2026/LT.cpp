#pragma once
#include "stdafx.h"


namespace LT {
	Entry::Entry(char plexema, int  psn)
	{
		lexema = plexema;
		sn = psn;
		idxTI = -1;
	}
	Entry::Entry()
	{
		lexema = -1;
		sn = -1;
		idxTI = -1;
	}
	Entry::Entry(char plexema, int  psn, int id) {
		lexema = plexema;
		sn = psn;
		idxTI = id;
	}
	LexTable Create(int size) {
		LexTable* tabl = new LexTable;
		if (size > LT_MAXSIZE)
			throw ERROR_THROW(114);

		tabl->maxsize = size;
		tabl->size = 0;
		tabl->table = new Entry[size]();

		return *tabl;
	}

	void Add(                        // добавить строку в таблицу лексем
		LexTable& lextable,          // экземпл€р таблицы лексем
		Entry entry                  // строка таблицы лексем
	) {
		if (lextable.size + 1 > lextable.maxsize)
		{
			throw ERROR_THROW(114);
		}

		lextable.table[lextable.size] = entry;
		lextable.size += 1;
	}

	Entry GetEntry(                  // получить строку таблицы лексем
		LexTable& lextable,          // экземпл€р таблицы лексем
		int n                        // номер получаемой строки
	) {
		return lextable.table[n];
	}
	void Delete(LexTable& lextable) {
		delete[] lextable.table;
	}
}