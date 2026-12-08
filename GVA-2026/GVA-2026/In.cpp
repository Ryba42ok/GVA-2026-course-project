#pragma once
#include "stdafx.h"


namespace In
{
    IN getin(wchar_t infile[])
    {
        

        IN in;
        in.size = 0;
        in.lines = 1;
        in.ignor = 0;
        in.text = new unsigned char[IN_MAX_LEN_TEXT];

        int codeTable[256] = IN_CODE_TABLE;

        for (int i = 0; i < 256; i++)
            in.code[i] = codeTable[i];

        std::ifstream ifs(infile);

        if (!ifs.is_open())
            throw ERROR_THROW(110);

        int line = 1, col = 0;
        char ch;
        bool isStrLitBr = false;

        while (ifs.get(ch))
        {
            auto put = [&](unsigned char c) {
                if (in.size >= IN_MAX_LEN_TEXT - 1)  
                    throw ERROR_THROW_IN(115, line, col);
                in.text[in.size++] = c;
            };

            unsigned char buf = (unsigned char)ch;
            int code = in.code[buf];

            switch (code)
            {
            case IN::F: {
                throw ERROR_THROW_IN(111, line, col);
            } break;
            case IN::I: {
                in.ignor++;
                if (buf == IN_CODE_ENDL)
                {
                    line++;
                    col = 0;
                }
                else
                    col++;
            } break;
            case IN::T: {
                if (buf == '\t' && !isStrLitBr)  
                    buf = ' ';
                if (buf == '\"' && !isStrLitBr)
                    isStrLitBr = true;
                else if (buf == '\"' && isStrLitBr)
                    isStrLitBr = false;

                if (((in.size != 0 && in.text[in.size - 1] == ' ' && buf == ' ') || (buf == ' ' && in.size == 0)) && !isStrLitBr)
                {
                    in.ignor++;
                    continue;
                }

                if (buf == '$' && !isStrLitBr) {
                    while (ifs.get(ch) && ch != '\n');
                    put('|');
                    line++; col = 0;
                    continue;
                }

                put(buf);
                if (buf == IN_CODE_ENDL)
                {
                    line++;
                    col = 0;
                }
                else
                    col++;
            } break;

            default: {
                put((unsigned char)code);
                if (buf == IN_CODE_ENDL)  { 
                    line++; 
                    col = 0; 
                }
                else 
                    col++;
            } break;

            }
        }
        in.lines = line;
        in.text[in.size] = '\0';
        ifs.close();

        return in;
    }
};