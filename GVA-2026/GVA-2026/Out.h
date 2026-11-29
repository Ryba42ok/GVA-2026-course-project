#pragma once



#include <fstream>
#include "In.h"
#include "Parm.h"
#include "Error.h"

namespace out {
    struct OUT    // протокол
    {
        wchar_t outfile[PARM_MAX_SIZE]; // имя файла протокола
        std::ofstream* stream;    // выходной поток протокола
    };

    static const OUT INITOUT{ L"", NULL };
    OUT initout(wchar_t outfile[]);

    void WriteOut(OUT out, unsigned char* textfile);
    void WriteError(OUT out, Error::ERROR error);
    void Close(OUT out);


}