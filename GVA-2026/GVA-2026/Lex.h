#pragma once
#include "stdafx.h"
#include "IT.h"
#include "LT.h"

namespace Lexer
{
    struct LEX {
        LT::LexTable lt;
        IT::IdTable it;

        LEX(const LT::LexTable& plt, const IT::IdTable& pit) : lt(plt), it(pit) {}

        LEX() : lt(), it() {}

        LEX(int lt_size, int it_size) :
            lt(LT::Create(lt_size)),
            it(IT::Create(it_size))
        {}
    };
    LEX analyse(In::IN& in, LT::LexTable& lt, IT::IdTable& it);
}
