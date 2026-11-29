#pragma once
#include "stdafx.h"


namespace Parm {
    PARM getparm(int argc, _TCHAR* argv[]) {
        PARM parm;
        bool inFound = false;
        bool outFound = false;
        bool logFound = false;

        parm.in[0] = L'\0';
        parm.out[0] = L'\0';
        parm.log[0] = L'\0';

        for (int i = 1; i < argc; i++)
        {
            // Проверка параметра -in:
            if (wcsstr(argv[i], PARM_IN) == argv[i])
            {
                wchar_t* value = argv[i] + wcslen(PARM_IN);
                if (wcslen(value) == 0)
                {
                    throw ERROR_THROW(100); // Параметр -in должен быть задан
                }
                if (wcslen(value) >= PARM_MAX_SIZE)
                {
                    throw ERROR_THROW(104); // Превышена длина входного параметра
                }
                wcscpy_s(parm.in, value);
                inFound = true;
            }

            // Проверка параметра -out:
            else if (wcsstr(argv[i], PARM_OUT) == argv[i])
            {
                wchar_t* value = argv[i] + wcslen(PARM_OUT);
                if (wcslen(value) >= PARM_MAX_SIZE)
                {
                    throw ERROR_THROW(104);
                }
                wcscpy_s(parm.out, value);
                outFound = true;
            }

            // Проверка параметра -log:
            else if (wcsstr(argv[i], PARM_LOG) == argv[i])
            {
                wchar_t* value = argv[i] + wcslen(PARM_LOG);
                if (wcslen(value) >= PARM_MAX_SIZE)
                {
                    throw ERROR_THROW(104);
                }
                wcscpy_s(parm.log, value);
                logFound = true;
            }
        }

        // Проверка наличия параметра -in:
        if (!inFound)
        {
            throw ERROR_THROW(100);
        }

        // Формирование значений по умолчанию для -out:
        if (!outFound)
        {
            wcscpy_s(parm.out, parm.in);
            wcscat_s(parm.out, PARM_OUT_DEFAULT_EXT);
        }

        // Формирование значений по умолчанию для -log:
        if (!logFound)
        {
            wcscpy_s(parm.log, parm.in);
            wcscat_s(parm.log, PARM_LOG_DEFAULT_EXT);
        }

        return parm;

    }
}