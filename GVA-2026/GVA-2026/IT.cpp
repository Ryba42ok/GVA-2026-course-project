#pragma once
#include "stdafx.h"

namespace IT      // таблица идентификаторов
{
    IdTable Create(                          // создать таблицу идентификаторов
        int size                             // емкость таблицы идентификаторов < TI_MAXSIZE
    ) {
        if (size > TI_MAXSIZE)
        {
            throw ERROR_THROW(201);
        }

        IdTable idtable;
        idtable.maxsize = size;
        idtable.size = 0;
        idtable.table = new Entry[size];

        return idtable;
    }

    void Add(                                // добавить строку в таблицу идентификаторов
        IdTable& idtable,                    // экземпляр таблицы идентификаторов
        Entry entry                          // строка таблицы идентификаторов
    ) {
        if (idtable.size + 1 > idtable.maxsize)
        {
            throw ERROR_THROW(201);
        }
        idtable.table[idtable.size] = entry;
        idtable.size++;
    }

    Entry GetEntry(                          // получить строку таблицы идентификаторов
        IdTable& idtable,                    // экземпляр таблицы идентификаторов
        int n                                // номер получаемой строки
    ) {
        return idtable.table[n];
    }

    int IsId(IdTable& idtable, char   id[ID_MAXSIZE])       // возврат: номер строки (если есть), TI_NULLIDX(если нет)
    {                                                // экземпляр таблицы идентификаторов
        for (int i = 0; i < idtable.size; i++)       // идентификатор
        {
            if (strcmp(idtable.table[i].id, id) == 0)
                return i;
        }
        return TI_NULLIDX;
    }

    void Delete(IdTable& idtable) {
        delete[] idtable.table;
    }

}