#include "stdafx.h"


namespace Log {
    LOG getlog(wchar_t logfile[]) {
        LOG log = INITLOG;

        wcscpy_s(log.logfile, logfile);
        log.stream = new std::ofstream();
        log.stream->open(logfile);

        if (!log.stream->is_open())
        {
            delete log.stream;
            throw ERROR_THROW(112);

        }
        return log;
    }

    void WriteLine(LOG log, char* c, ...)
    {
        if (log.stream == nullptr || !log.stream->is_open())
            throw ERROR_THROW(112);

        va_list args;
        va_start(args, c);

        char* arg = c;


        while (strlen(arg) > 0)
        {
            (*log.stream) << arg;
            arg = va_arg(args, char*);
        }

        va_end(args);


        (*log.stream) << std::endl;
    }

    void WriteLine(LOG log, wchar_t* c, ...)
    {
        if (!log.stream->is_open())
            throw ERROR_THROW(112);

        va_list args;
        va_start(args, c);


        wchar_t* arg = c;
        while (wcslen(arg) > 0)
        {
            size_t size_needed = 0;
            wcstombs_s(&size_needed, nullptr, 0, arg, _TRUNCATE);
            char* converted = new char[size_needed];
            wcstombs_s(&size_needed, converted, size_needed, arg, _TRUNCATE);
            (*log.stream) << converted;
            delete[] converted;
            arg = va_arg(args, wchar_t*);

        }

        va_end(args);

        (*log.stream) << std::endl;
    }

    void WriteLog(LOG log)
    {
        if (log.stream == nullptr || !log.stream->is_open())
            throw ERROR_THROW(112);

       
        time_t now = time(nullptr);
        struct tm timeinfo;
        localtime_s(&timeinfo, &now);

        char buffer[100];
        strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M:%S", &timeinfo);

        (*log.stream) << "========================================" << std::endl;
        (*log.stream) << "          Work Protocol" << std::endl;
        (*log.stream) << "          DATE: " << buffer << std::endl;
        (*log.stream) << "========================================" << std::endl;
        (*log.stream) << std::endl;
    }
    void WriteParm(LOG log, Parm::PARM parm)
    {
        if (log.stream == nullptr || !log.stream->is_open())
            throw ERROR_THROW(112);


        char in[PARM_MAX_SIZE];
        char out[PARM_MAX_SIZE];
        char logfile[PARM_MAX_SIZE];


        size_t converted = 0;

        wcstombs_s(&converted, in, PARM_MAX_SIZE, parm.in, _TRUNCATE);
        wcstombs_s(&converted, out, PARM_MAX_SIZE, parm.out, _TRUNCATE);
        wcstombs_s(&converted, logfile, PARM_MAX_SIZE, parm.log, _TRUNCATE);

        (*log.stream) << "--- Boot parameters ---" << std::endl;
        (*log.stream) << "Input file:   " << in << std::endl;
        (*log.stream) << "Output file:  " << out << std::endl;
        (*log.stream) << "protocol file: " << logfile << std::endl;
        (*log.stream) << std::endl;
    }


    void WriteIn(LOG log, In::IN in)
    {
        if (log.stream == nullptr || !log.stream->is_open())
            throw ERROR_THROW(112);

        (*log.stream) << "---Input data ---" << std::endl;
        (*log.stream) << "Code size:    " << in.size << " symbols" << std::endl;
        (*log.stream) << "Strings Count: " << in.lines << std::endl;
        (*log.stream) << "Skiped:      " << in.ignor << " symbols" << std::endl;
        (*log.stream) << std::endl;

        (*log.stream) << "Input text (WriteIn test):" << std::endl;
        if (in.text != nullptr)
        {
            char buffer[101];
            strncpy_s(buffer, (char*)in.text, 100);
            buffer[100] = '\0';
            (*log.stream) << buffer << "..." << std::endl;
        }
        (*log.stream) << std::endl;
    }


    void WriteError(LOG log, Error::ERROR error)
    {
        // Если протокол открыт - пишем в протокол
        if (log.stream != nullptr && log.stream->is_open())
        {
            (*log.stream) << "!!! ERROR !!!" << std::endl;
            (*log.stream) << "ERROR CODE: " << error.id << std::endl;
            (*log.stream) << "MESSAGE:  " << error.message << std::endl;

            if (error.next.line != -1 && error.next.col != -1)
            {
                (*log.stream) << "STRING: " << error.next.line << ", POSITION: " << error.next.col << std::endl;
            }
            (*log.stream) << std::endl;
        }
        else
        {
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


    //  Close - закрытие протокола
    void Close(LOG log)
    {
        if (log.stream != nullptr)
        {
            if (log.stream->is_open())
            {
                log.stream->close();
            }
            delete log.stream;
        }
    }
    void WriteLT(LOG log, LT::LexTable& lt) {
        if (!log.stream->is_open()) return;

        *log.stream << "Таблица лексем:" << std::endl;

        int i = 0;
        while (i < lt.size)
        {
            int currentLine = lt.table[i].sn;

            if (currentLine < 10) *log.stream << "0";
            *log.stream << currentLine << " ";

            while (i < lt.size && lt.table[i].sn == currentLine)
            {
                if (lt.table[i].lexema == LEX_EMPTY)
                {
                    i++;
                    continue;
                }
                *log.stream << lt.table[i].lexema;
                i++;
            }

            *log.stream << std::endl;
        }
    }
    void WriteIT(LOG log, IT::IdTable& it) {
        if (!log.stream->is_open()) return;

        *log.stream << "Таблица идентификаторов:" << std::endl;

        for (int i = 0; i < it.size; i++)
        {
            IT::Entry& e = it.table[i];

            *log.stream << i << ": ";

            switch (e.idtype)
            {
            case IT::L:
            {
                switch (e.iddatatype)
                {
                case IT::INT:
                    *log.stream << "числовой литерал " << e.value.vint;
                    switch (e.Numsyst)
                    {
                    case IT::DEC:
                        *log.stream << " десятичный";
                        break;
                    case IT::OCT:
                        *log.stream << " восьмеричный";
                        break;
                    default:
                        break;
                    }
                    break;

                case IT::STR:
                    *log.stream << "строковой литерал ";
                    for (int k = 0; k < e.value.vstr.len; k++)
                    {
                        *log.stream << e.value.vstr.str[k];
                    }
                    break;

                case IT::CH:
                    *log.stream << "символьный литерал '";
                    *log.stream << (unsigned char)e.value.vint << "\'";
                    break;

                case IT::UNSINT:
                    *log.stream << "безнаковый числовой литерал " << e.value.vint;
                    switch (e.Numsyst)
                    {
                    case IT::DEC:
                        *log.stream << " десятичный";
                        break;
                    case IT::OCT:
                        *log.stream << " восьмеричный";
                        break;
                    default:
                        break;
                    }
                    break;

                default:
                    break;
                }
                break;
            }

            default:
            {
                *log.stream << "идентификатор ";
                for (int k = 0; k < ID_MAXSIZE && e.id[k] != '\0'; k++)
                {
                    *log.stream << e.id[k];
                }

                switch (e.idtype)
                {
                case IT::F:
                    *log.stream << " функция ";
                    break;
                case IT::V:
                    *log.stream << " переменная ";
                    break;
                case IT::P:
                    *log.stream << " параметр ";
                    break;
                case IT::STDL:
                    *log.stream << " стандартная ";
                    break;
                case IT::S:
                    *log.stream << " структура ";
                    break;
                case IT::FIELD:
                    *log.stream << " поле структуры ";
                    break;
                default:
                    break;
                }

                switch (e.iddatatype)
                {
                case IT::INT:
                    *log.stream << " целый ";
                    break;
                case IT::STR:
                    *log.stream << " строка ";
                    break;
                case IT::UNSINT:
                    *log.stream << " беззнаковый целый ";
                    break;
                case IT::STRUCT:
                    if (e.idtype != IT::S && e.structType[0] != '\0')
                        *log.stream << " типа " << e.structType << " ";
                    break;
                default:
                    break;
                }
                break;
            }
            }

            *log.stream << " (первое вхождение в ТЛ: индекс " << e.idxfirstLE << ")" << std::endl;
        }
    }
}