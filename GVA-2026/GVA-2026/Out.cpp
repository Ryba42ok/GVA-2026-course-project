#include "stdafx.h"

namespace out {


    OUT initout(wchar_t outfile[]) {
        OUT out = INITOUT;

        wcscpy_s(out.outfile, outfile);

        out.stream = new std::ofstream();
        out.stream->open(outfile);

        if (!out.stream->is_open())
        {
            delete out.stream;
            throw ERROR_THROW(113);

        }


        return out;
    }

    void WriteOut(OUT out, unsigned char* textfile) {
        int i = 0;
        while (textfile[i] != '\0') {
            (*out.stream) << textfile[i];
            i++;
        }
    }

    void WriteError(OUT out, Error::ERROR error)
    {
        // ≈сли протокол открыт - пишем в протокол
        if (out.stream != nullptr && out.stream->is_open())
        {
            (*out.stream) << "!!! ERROR !!!" << std::endl;
            (*out.stream) << "ERROR CODE: " << error.id << std::endl;
            (*out.stream) << "MESSAGE:  " << error.message << std::endl;

            if (error.next.line != -1 && error.next.col != -1)
            {
                (*out.stream) << "STRING: " << error.next.line << ", POSITION: " << error.next.col << std::endl;
            }
            (*out.stream) << std::endl;
        }
        else
        {
            // ≈сли протокол не открыт - выводим на консоль
            std::cout << "!!! ERROR !!!" << std::endl;
            std::cout << "ERROR CODE: " << error.id << std::endl;
            std::cout << "MESSAGE:  " << error.message << std::endl;

            if (error.next.line != -1 && error.next.col != -1)
            {
                std::cout << "String: " << error.next.line << ", POSITION: " << error.next.col << std::endl;
            }
            std::cout << std::endl;
        }
    }

    void Close(OUT out)
    {
        if (out.stream != nullptr)
        {
            if (out.stream->is_open())
            {
                out.stream->close();
            }
            delete out.stream;
        }
    }
}