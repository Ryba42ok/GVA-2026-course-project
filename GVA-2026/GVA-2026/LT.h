#pragma once

#define LEXEMA_FIXSIZE 1               // фиксированный размер лексемы
#define LT_MAXSIZE     4096            // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX  0xffffffff      // нет элемента таблицы идентификаторов

#define LEX_EMPTY 'є'

#define LEX_FUNC        'f'
#define LEX_UNS         'u'
#define LEX_TYPE        't'
#define LEX_STRUCTURE   'z'
                            
#define LEX_DECLARE    'd'  
#define LEX_BASE       'b'  
#define LEX_RETURN     'r'  
#define LEX_IF         '?'  
#define LEX_OTHERWISE  'e'  
                           
#define LEX_REPEAT     'g'  
#define LEX_TIMES      'x'
#define LEX_CYCLE      'c'  
#define LEX_UNTIL      'w'  
                            
#define LEX_ID         'i'  
#define LEX_LITERAL    'l'  
                            
#define LEX_SEMICOLON  ';'  
#define LEX_COMMA      ','  
#define LEX_LEFTBRACE  '{'  
#define LEX_BRACELET   '}'  
#define LEX_LEFTHESIS  '('  
#define LEX_RIGHTHESIS ')'  
                            
#define LEX_EQUALS     '='  
#define LEX_OPERATOR   'v'  
#define LEX_PLUS       '+'  
#define LEX_MINUS      '-'  
#define LEX_STAR       '*'  
#define LEX_DIRSLASH   '/'  
#define LEX_DEGREE     'p'
#define LEX_AND        '&'
#define LEX_OR         'o'
#define LEX_XOR        '^'
#define LEX_NOT        '~'
#define LEX_UNARMIN    's'
#define LEX_DOT        '.'

//#define LEX_PLUSEQ       'P'
//#define LEX_MINUSEQ      'M'
//#define LEX_DIVEQ        'D'
//#define LEX_MULQ         'L'

#define LEX_CAND        'j'
#define LEX_COR         'k'
#define LEX_CNOT        'y'

#define LEX_MORE        '>'
#define LEX_LESS        '<'
#define LEX_CONDEQUAL   'q'
#define LEX_NOTEQ       '!'

#define LEX_MOREOREQ    '#'
#define LEX_LESSOREQ    'm'





namespace LT      // таблица лексем
{
    struct Entry   // строка таблицы лексем
    {
        char lexema; // лексема
        int  sn;                     // номер строки в исходном тексте
        int  idxTI; // индекс в таблице идентификаторов или LT_TI_NULLIDX
        Entry(char plexema, int  psn);
        Entry();
        Entry(char plexema, int  psn, int id);

    };



    struct LexTable                  // экземпл€р таблицы лексем
    {
        int maxsize;                 // емкость таблицы лексем < LT_MAXSIZE
        int size;                    // текущий размер таблицы лексем < maxsize
        Entry* table;                // массив строк таблицы лексем
    };

    LexTable Create(                 // создать таблицу лексем
        int size                     // емкость таблицы лексем < LT_MAXSIZE
    );

    void Add(                        // добавить строку в таблицу лексем
        LexTable& lextable,          // экземпл€р таблицы лексем
        Entry entry                  // строка таблицы лексем
    );

    Entry GetEntry(                  // получить строку таблицы лексем
        LexTable& lextable,          // экземпл€р таблицы лексем
        int n                        // номер получаемой строки
    );

    void Delete(LexTable& lextable); // удалить таблицу лексем (освободить пам€ть)
};