#include "FST.h"

namespace FST
{
    // Конструктор RELATION
    RELATION::RELATION(char c, short nn)
    {
        symbol = c;
        nnode = nn;
    };
    // Конструктор NODE по умолчанию
    NODE::NODE()
    {
        n_relation = 0;
        RELATION* relations = NULL;
    };

    // Конструктор NODE с параметрами
    NODE::NODE(short n, RELATION rel, ...)
    {
        n_relation = n;
        RELATION* p = &rel;
        relations = new RELATION[n];
        for (short i = 0; i < n; i++)
            relations[i] = p[i];
    };

    // Конструктор FST
    FST::FST(char* s, short ns, NODE n, ...)
    {
        string = s;
        nstates = ns;
        nodes = new NODE[ns];
        NODE* p = &n;
        for (int k = 0; k < ns; k++)
            nodes[k] = p[k];
        rstates = new short[nstates];
        memset(rstates, 0xff, sizeof(short) * nstates);
        rstates[0] = 0;
        position = -1;  // чтобы с 0 начинать в execute
    };

    // Вспомогательная функция step - один шаг автомата
    bool step(FST& fst, short* cur, short* next, short pos)
    {
        bool rc = false;
        memset(next, 0xff, sizeof(short) * fst.nstates);
        for (short i = 0; i < fst.nstates; i++)
            if (cur[i] == pos)
                for (short j = 0; j < fst.nodes[i].n_relation; j++)
                    if (fst.nodes[i].relations[j].symbol == fst.string[pos]) {
                        next[fst.nodes[i].relations[j].nnode] = pos + 1;
                        rc = true;
                    }
        return rc;
    }

    bool execute(FST& fst)
    {
        short n = fst.nstates;
        short* a = new short[n];
        short* b = new short[n];
        memset(a, 0xff, sizeof(short) * n);
        memset(b, 0xff, sizeof(short) * n);
        a[0] = 0;

        short lstring = (short)strlen(fst.string);
        short* cur = a, * next = b;
        bool rc = true;
        for (short pos = 0; pos < lstring && rc; pos++) {
            rc = step(fst, cur, next, pos);
            std::swap(cur, next);
        }
        bool result = rc && (cur[n - 1] == lstring);
        delete[] a;
        delete[] b;
        return result;
    }
}