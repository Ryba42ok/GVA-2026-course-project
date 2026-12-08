#include "stdafx.h"
#include "Error.h"

namespace Error
{
    ERROR errors[ERROR_MAX_ENTRY] =  //таблица ошибок
    {
        //системные ошибки
        ERROR_ENTRY(0, "Недопустимый код ошибки"),    // код ошибки вне диапазона 0 - ERROR_MAX_ENTRY
        ERROR_ENTRY(1, "Системный сбой"),
        ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
        ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
        ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
        ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
        //ошибки входных параметров
        ERROR_ENTRY(100, "Параметр -in должен быть задан"),
        ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102),ERROR_ENTRY_NODEF(103),
        ERROR_ENTRY(104, "Превышена длина входного параметра"),
        ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
        ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
        ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
        ERROR_ENTRY(111, "Недопустимый символ в исходном файле (-in)"),
        ERROR_ENTRY(112, "Ошибка при создании файла протокола(-log)"),
        ERROR_ENTRY(113, "Ошибка при открытии файла для записи (-out)"),
        ERROR_ENTRY(114, "Ошибка при создании файла ../asm/assembly.asm"), ERROR_ENTRY(115, "Превышен максимальный размер исходного файла (1 МБ)"), ERROR_ENTRY(116, "Встречен двойной минус"),
        ERROR_ENTRY_NODEF(117), ERROR_ENTRY_NODEF(118), ERROR_ENTRY_NODEF(119),
        ERROR_ENTRY(120, "Недопустимая лексема (не ключевое слово и не идентификатор)"),
        ERROR_ENTRY(121, "Незакрытый строковый литерал"),
        ERROR_ENTRY(122, "Превышена максимальная длина строкового литерала"),
        ERROR_ENTRY_NODEF(123),
        ERROR_ENTRY(124, "Нераспознанный символ в исходном коде"),
        ERROR_ENTRY_NODEF(125),
        ERROR_ENTRY(126, "Недопустимое использование uns или неверный числовой литерал"),
        ERROR_ENTRY(127, "Недопустимый символьный литерал"),
        ERROR_ENTRY_NODEF(128), ERROR_ENTRY_NODEF(129),
        ERROR_ENTRY(130, "Поле не найдено в структуре"),
        ERROR_ENTRY_NODEF(131), ERROR_ENTRY_NODEF(132), ERROR_ENTRY_NODEF(133),
        ERROR_ENTRY(134, "Оператор '.' применён не к переменной-структуре"),
        ERROR_ENTRY_NODEF(135), ERROR_ENTRY_NODEF(136), ERROR_ENTRY_NODEF(137),
        ERROR_ENTRY_NODEF(138), ERROR_ENTRY_NODEF(139),
        ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
        //лексические
        ERROR_ENTRY(200, "Ошибка: таблица лексем переполнена."),
        ERROR_ENTRY(201, "Ошибка: таблица идентификаторов переполнена."),
        ERROR_ENTRY(202, "Ошибка: индекс за пределами таблицы лексем."),
        ERROR_ENTRY(203, "Ошибка: индекс за пределами таблицы идентификаторов."),
        ERROR_ENTRY(204, "Ошибка: нераспознанный символ (в ф-и analyse())."),
        ERROR_ENTRY(205, "Недопустимый идентификатор: длина больше 16 символа"),
        ERROR_ENTRY(206, "Переполнение типа INTEGER (min = -2^31; max = 2^31-1)."),
        ERROR_ENTRY(207, "Переполнение типа STRING (max = 255)."),
        ERROR_ENTRY(208, "Неверный формат числового литерала (основание/цифры/суффикс)"), ERROR_ENTRY(209, "Недопустимый символ в строковом литерале"),
        ERROR_ENTRY_NODEF10(210), ERROR_ENTRY_NODEF10(220), ERROR_ENTRY_NODEF10(230), ERROR_ENTRY_NODEF10(240),
        ERROR_ENTRY_NODEF10(250), ERROR_ENTRY_NODEF10(260), ERROR_ENTRY_NODEF10(270), ERROR_ENTRY_NODEF10(280), ERROR_ENTRY_NODEF10(290),
        //Семантические
        ERROR_ENTRY_NODEF100(300),
        ERROR_ENTRY_NODEF(400), ERROR_ENTRY(401, "Отсутствие точки входа base()"), ERROR_ENTRY(402, "Несколько точек входа base()"), ERROR_ENTRY(403, "Имя совпадает с ключевым словом"),
        ERROR_ENTRY(404, "Не указано ключевое слово объявления идентификатора"), ERROR_ENTRY(405, "Не указано имя идентификатора"), ERROR_ENTRY(406, "Использование имени до объявления"),
        ERROR_ENTRY(407, "Повторное объявление имени в одной области видимости"), ERROR_ENTRY(408, "Объявление имени в локальной области, при существовании такой же в глобальной"), ERROR_ENTRY(409, "Вызов функции с неверным числом аргументов"),
        ERROR_ENTRY(410, "Несовпадение типа при присваивании"), ERROR_ENTRY(411, "Несовпадение типа при возврате"), ERROR_ENTRY(412, "Оператор back вне функции"),
        ERROR_ENTRY(413, "В функции не используется back"), ERROR_ENTRY(414, "Недопустимый числовой литерал"), ERROR_ENTRY(415, "Несовпадение числа параметров при передаче в функцию"),
        ERROR_ENTRY(416, "Не совпадение типа параметра с тем что указывался при объявлении"), ERROR_ENTRY(417, "Деление на целочисленный литерал 0"), ERROR_ENTRY(418, "недопустимое значение типа integer"),
        ERROR_ENTRY(419, "недопустимое значение типа uns integer"), ERROR_ENTRY(420, "repeat не принимает строкового аргумента"),
        ERROR_ENTRY(421, "until не принимает строкового аргумена"),ERROR_ENTRY(422, "cycle не принимает строкового аргумента"),
        ERROR_ENTRY(423, "Сравнение операндов разных типов"),ERROR_ENTRY(424, "Операция недопустима для типа string (разрешено только +)"),
        ERROR_ENTRY(425, "GVA-2026 не поддерживает арифметических операций с типом symbol"),ERROR_ENTRY(426, "repeat должен выполняться хотя бы 1 раз"),
        ERROR_ENTRY(427, "Переменная-структура допустима только с оператором '.'"),
        ERROR_ENTRY(428, "Имя структуры допустимо только после structure и declare"),
        ERROR_ENTRY(429, "Оператор '.' применён не к переменной-структуре"),
        ERROR_ENTRY(430, "Поле принадлежит другой структуре"),
        ERROR_ENTRY(431, "Повторное объявление поля в структуре"),
        ERROR_ENTRY(432, "tell: аргумент должен быть переменной, вызов допустим только отдельным оператором"),
        ERROR_ENTRY(433, "Функция void нельзя использовать в выражении или условии"),
        ERROR_ENTRY(434, "Имя совпадает с функцией стандартной библиотеки"), ERROR_ENTRY_NODEF(435), ERROR_ENTRY_NODEF(436),
        ERROR_ENTRY_NODEF(437), ERROR_ENTRY_NODEF(438), ERROR_ENTRY_NODEF(439),
        ERROR_ENTRY_NODEF10(440), ERROR_ENTRY_NODEF10(450), ERROR_ENTRY_NODEF10(460), ERROR_ENTRY_NODEF10(470), ERROR_ENTRY_NODEF10(480), ERROR_ENTRY_NODEF10(490),
        ERROR_ENTRY_NODEF100(500),
        //Синтаксические
        ERROR_ENTRY(600, "Неверная структура программы"),
        ERROR_ENTRY(601, "Ошибочный оператор"),
        ERROR_ENTRY(602, "Ошибка в выражении"),
        ERROR_ENTRY(603, "Ошибка в арифметической операции"),
        ERROR_ENTRY(604, "Ошибка в операции сравнения"),
        ERROR_ENTRY(605, "Ошибка в присваивании"),
        ERROR_ENTRY(606, "Ошибка в параметрах объявления функции"),
        ERROR_ENTRY(607, "Ошибка в аргументах вызова функции"),
        ERROR_ENTRY_NODEF(608),
        ERROR_ENTRY(609, "Ошибка в логической операции (and/or)"),
        ERROR_ENTRY(610, "Ошибка в условии"),
        ERROR_ENTRY(611, "Ошибка в объявлении полей структуры"),
        ERROR_ENTRY(612, "Ошибка в обращении к полю структуры"), ERROR_ENTRY_NODEF(613),ERROR_ENTRY_NODEF(614),ERROR_ENTRY_NODEF(615),ERROR_ENTRY_NODEF(616),ERROR_ENTRY_NODEF(617),ERROR_ENTRY_NODEF(618),ERROR_ENTRY(619, "Ошибка синтаксического анализа"),
        ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640), ERROR_ENTRY_NODEF10(650),
        ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680), ERROR_ENTRY_NODEF10(690),
        ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };
    ERROR geterror(int id)
    {
        ERROR err;
        if (id < 0 || id >= ERROR_MAX_ENTRY)
            id = 0;
        err = errors[id];
        return err;
    }

    ERROR getterrorin(int id, int line, int col) {
        ERROR err;

        if (id < 0 || id >= ERROR_MAX_ENTRY)
            id = 0;

        err.id = errors[id].id;
        strcpy_s(err.message, ERROR_MAXSIZE_MESSAGE, errors[id].message);
        err.next.line = (short)line;
        err.next.col = short(col);

        return err;

    }
};