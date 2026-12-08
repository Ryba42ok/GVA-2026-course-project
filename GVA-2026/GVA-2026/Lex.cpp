#include "stdafx.h"
#include <iostream>
#include <iomanip>

FST::FST typeUns((char*)"", 4,
	FST::NODE(1, FST::RELATION('u', 1)),
	FST::NODE(1, FST::RELATION('n', 2)),
	FST::NODE(1, FST::RELATION('s', 3)),
	FST::NODE()
);
FST::FST typeInteger((char*)"", 8,
	FST::NODE(1, FST::RELATION('i', 1)),
	FST::NODE(1, FST::RELATION('n', 2)),
	FST::NODE(1, FST::RELATION('t', 3)),
	FST::NODE(1, FST::RELATION('e', 4)),
	FST::NODE(1, FST::RELATION('g', 5)),
	FST::NODE(1, FST::RELATION('e', 6)),
	FST::NODE(1, FST::RELATION('r', 7)),
	FST::NODE()
);
FST::FST typeStructure((char*)"", 10,
	FST::NODE(1, FST::RELATION('s', 1)),
	FST::NODE(1, FST::RELATION('t', 2)),
	FST::NODE(1, FST::RELATION('r', 3)),
	FST::NODE(1, FST::RELATION('u', 4)),
	FST::NODE(1, FST::RELATION('c', 5)),
	FST::NODE(1, FST::RELATION('t', 6)),
	FST::NODE(1, FST::RELATION('u', 7)),
	FST::NODE(1, FST::RELATION('r', 8)),
	FST::NODE(1, FST::RELATION('e', 9)),
	FST::NODE()
);
FST::FST typeDot((char*)"", 2,
	FST::NODE(1, FST::RELATION('.', 1)),
	FST::NODE()
);
FST::FST typeSymbol((char*)"", 7,
	FST::NODE(1, FST::RELATION('s', 1)),
	FST::NODE(1, FST::RELATION('y', 2)),
	FST::NODE(1, FST::RELATION('m', 3)),
	FST::NODE(1, FST::RELATION('b', 4)),
	FST::NODE(1, FST::RELATION('o', 5)),
	FST::NODE(1, FST::RELATION('l', 6)),
	FST::NODE()
);
FST::FST typeString((char*)"", 7,
	FST::NODE(1, FST::RELATION('s', 1)),
	FST::NODE(1, FST::RELATION('t', 2)),
	FST::NODE(1, FST::RELATION('r', 3)),
	FST::NODE(1, FST::RELATION('i', 4)),
	FST::NODE(1, FST::RELATION('n', 5)),
	FST::NODE(1, FST::RELATION('g', 6)),
	FST::NODE()
);
FST::FST typeDeclare((char*)"", 8,
	FST::NODE(1, FST::RELATION('d', 1)),
	FST::NODE(1, FST::RELATION('e', 2)),
	FST::NODE(1, FST::RELATION('c', 3)),
	FST::NODE(1, FST::RELATION('l', 4)),
	FST::NODE(1, FST::RELATION('a', 5)),
	FST::NODE(1, FST::RELATION('r', 6)),
	FST::NODE(1, FST::RELATION('e', 7)),
	FST::NODE()
);
FST::FST typeFunction((char*)"", 9,
	FST::NODE(1, FST::RELATION('f', 1)),
	FST::NODE(1, FST::RELATION('u', 2)),
	FST::NODE(1, FST::RELATION('n', 3)),
	FST::NODE(1, FST::RELATION('c', 4)),
	FST::NODE(1, FST::RELATION('t', 5)),
	FST::NODE(1, FST::RELATION('i', 6)),
	FST::NODE(1, FST::RELATION('o', 7)),
	FST::NODE(1, FST::RELATION('n', 8)),
	FST::NODE()
);
FST::FST typeBack((char*)"", 5,
	FST::NODE(1, FST::RELATION('b', 1)),
	FST::NODE(1, FST::RELATION('a', 2)),
	FST::NODE(1, FST::RELATION('c', 3)),
	FST::NODE(1, FST::RELATION('k', 4)),
	FST::NODE()
);
FST::FST typeIf((char*)"", 3,
	FST::NODE(1, FST::RELATION('i', 1)),
	FST::NODE(1, FST::RELATION('f', 2)),
	FST::NODE()
);
FST::FST typeElse((char*)"", 10,
	FST::NODE(1, FST::RELATION('o', 1)),
	FST::NODE(1, FST::RELATION('t', 2)),
	FST::NODE(1, FST::RELATION('h', 3)),
	FST::NODE(1, FST::RELATION('e', 4)),
	FST::NODE(1, FST::RELATION('r', 5)),
	FST::NODE(1, FST::RELATION('w', 6)),
	FST::NODE(1, FST::RELATION('i', 7)),
	FST::NODE(1, FST::RELATION('s', 8)),
	FST::NODE(1, FST::RELATION('e', 9)),
	FST::NODE()
);
FST::FST typeUntil((char*)"", 6,
	FST::NODE(1, FST::RELATION('u', 1)),
	FST::NODE(1, FST::RELATION('n', 2)),
	FST::NODE(1, FST::RELATION('t', 3)),
	FST::NODE(1, FST::RELATION('i', 4)),
	FST::NODE(1, FST::RELATION('l', 5)),
	FST::NODE()
);
FST::FST typeCycle((char*)"", 6,
	FST::NODE(1, FST::RELATION('c', 1)),
	FST::NODE(1, FST::RELATION('y', 2)),
	FST::NODE(1, FST::RELATION('c', 3)),
	FST::NODE(1, FST::RELATION('l', 4)),
	FST::NODE(1, FST::RELATION('e', 5)),
	FST::NODE()
);
FST::FST typeBase((char*)"", 5,
	FST::NODE(1, FST::RELATION('b', 1)),
	FST::NODE(1, FST::RELATION('a', 2)),
	FST::NODE(1, FST::RELATION('s', 3)),
	FST::NODE(1, FST::RELATION('e', 4)),
	FST::NODE()
);

FST::FST typeRepeat((char*)"", 7,
	FST::NODE(1, FST::RELATION('r', 1)),
	FST::NODE(1, FST::RELATION('e', 2)),
	FST::NODE(1, FST::RELATION('p', 3)),
	FST::NODE(1, FST::RELATION('e', 4)),
	FST::NODE(1, FST::RELATION('a', 5)),
	FST::NODE(1, FST::RELATION('t', 6)),
	FST::NODE()
);
FST::FST typeTimes((char*)"", 6,
	FST::NODE(1, FST::RELATION('t', 1)),
	FST::NODE(1, FST::RELATION('i', 2)),
	FST::NODE(1, FST::RELATION('m', 3)),
	FST::NODE(1, FST::RELATION('e', 4)),
	FST::NODE(1, FST::RELATION('s', 5)),
	FST::NODE()
);



FST::FST typeSpace((char*)"", 2,
	FST::NODE(1, FST::RELATION(' ', 1)),
	FST::NODE()
);
FST::FST typeLeftBrace((char*)"", 2,
	FST::NODE(1, FST::RELATION('{', 1)),
	FST::NODE()
);
FST::FST typeRightBrace((char*)"", 2,
	FST::NODE(1, FST::RELATION('}', 1)),
	FST::NODE()
);
FST::FST typeLeftThesis((char*)"", 2,
	FST::NODE(1, FST::RELATION('(', 1)),
	FST::NODE()
);
FST::FST typeRightThesis((char*)"", 2,
	FST::NODE(1, FST::RELATION(')', 1)),
	FST::NODE()
);
FST::FST typeSemicolon((char*)"", 2,
	FST::NODE(1, FST::RELATION(';', 1)),
	FST::NODE()
);
FST::FST typeComma((char*)"", 2,
	FST::NODE(1, FST::RELATION(',', 1)),
	FST::NODE()
);
FST::FST typePlus((char*)"", 2,
	FST::NODE(1, FST::RELATION('+', 1)),
	FST::NODE());
FST::FST typeMinus((char*)"", 2,
	FST::NODE(1, FST::RELATION('-', 1)),
	FST::NODE());
FST::FST typeDiv((char*)"", 2,
	FST::NODE(1, FST::RELATION('/', 1)),
	FST::NODE());
FST::FST typeMulti((char*)"", 2,
	FST::NODE(1, FST::RELATION('*', 1)),
	FST::NODE());
FST::FST typeEquals((char*)"", 2,
	FST::NODE(1, FST::RELATION('=', 1)),
	FST::NODE());
FST::FST typeDegree((char*)"", 3,
	FST::NODE(1, FST::RELATION('^', 1)),
	FST::NODE(1, FST::RELATION('^', 2)),
	FST::NODE()
);

FST::FST typeMore((char*)"", 2,
	FST::NODE(1, FST::RELATION('>', 1)),
	FST::NODE()
);
FST::FST typeLess((char*)"", 2,
	FST::NODE(1, FST::RELATION('<', 1)),
	FST::NODE()
);
FST::FST typeCondEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('=', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeMoreEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('>', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeLessEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('<', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeCondNotEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('!', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typePlEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('+', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeMinEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('-', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeMulEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('*', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeDivEq((char*)"", 3,
	FST::NODE(1, FST::RELATION('/', 1)),
	FST::NODE(1, FST::RELATION('=', 2)),
	FST::NODE()
);
FST::FST typeBitAnd((char*)"", 2,
	FST::NODE(1, FST::RELATION('&', 1)),
	FST::NODE()
);
FST::FST typeBitOr((char*)"", 2,
	FST::NODE(1, FST::RELATION('\\', 1)),
	FST::NODE()
);
FST::FST typeBitXor((char*)"", 2,
	FST::NODE(1, FST::RELATION('^', 1)),
	FST::NODE()
);
FST::FST typeBitNot((char*)"", 2,
	FST::NODE(1, FST::RELATION('~', 1)),
	FST::NODE()
);

FST::FST typeAnd((char*)"", 4,
	FST::NODE(1, FST::RELATION('a', 1)),
	FST::NODE(1, FST::RELATION('n', 2)),
	FST::NODE(1, FST::RELATION('d', 3)),
	FST::NODE()
);
FST::FST typeOr((char*)"", 3,
	FST::NODE(1, FST::RELATION('o', 1)),
	FST::NODE(1, FST::RELATION('r', 2)),
	FST::NODE()
);
FST::FST typeNot((char*)"", 4,
	FST::NODE(1, FST::RELATION('n', 1)),
	FST::NODE(1, FST::RELATION('o', 2)),
	FST::NODE(1, FST::RELATION('t', 3)),
	FST::NODE()
);






//Ind lex
FST::FST typeIdentificator((char*)"", 3,

	// ---- состояние 0: начало идентификатора (только буквы) ----
	FST::NODE(104,
		// буквы -> продолжение (1)
		FST::RELATION('a', 1), FST::RELATION('b', 1),
		FST::RELATION('c', 1), FST::RELATION('d', 1),
		FST::RELATION('e', 1), FST::RELATION('f', 1),
		FST::RELATION('g', 1), FST::RELATION('h', 1),
		FST::RELATION('i', 1), FST::RELATION('j', 1),
		FST::RELATION('k', 1), FST::RELATION('l', 1),
		FST::RELATION('m', 1), FST::RELATION('n', 1),
		FST::RELATION('o', 1), FST::RELATION('p', 1),
		FST::RELATION('q', 1), FST::RELATION('r', 1),
		FST::RELATION('s', 1), FST::RELATION('t', 1),
		FST::RELATION('u', 1), FST::RELATION('v', 1),
		FST::RELATION('w', 1), FST::RELATION('x', 1),
		FST::RELATION('y', 1), FST::RELATION('z', 1),

		FST::RELATION('A', 1), FST::RELATION('B', 1),
		FST::RELATION('C', 1), FST::RELATION('D', 1),
		FST::RELATION('E', 1), FST::RELATION('F', 1),
		FST::RELATION('G', 1), FST::RELATION('H', 1),
		FST::RELATION('I', 1), FST::RELATION('J', 1),
		FST::RELATION('K', 1), FST::RELATION('L', 1),
		FST::RELATION('M', 1), FST::RELATION('N', 1),
		FST::RELATION('O', 1), FST::RELATION('P', 1),
		FST::RELATION('Q', 1), FST::RELATION('R', 1),
		FST::RELATION('S', 1), FST::RELATION('T', 1),
		FST::RELATION('U', 1), FST::RELATION('V', 1),
		FST::RELATION('W', 1), FST::RELATION('X', 1),
		FST::RELATION('Y', 1), FST::RELATION('Z', 1),

		// буквы -> сразу финальное (2), чтобы принимать односимвольный id
		FST::RELATION('a', 2), FST::RELATION('b', 2),
		FST::RELATION('c', 2), FST::RELATION('d', 2),
		FST::RELATION('e', 2), FST::RELATION('f', 2),
		FST::RELATION('g', 2), FST::RELATION('h', 2),
		FST::RELATION('i', 2), FST::RELATION('j', 2),
		FST::RELATION('k', 2), FST::RELATION('l', 2),
		FST::RELATION('m', 2), FST::RELATION('n', 2),
		FST::RELATION('o', 2), FST::RELATION('p', 2),
		FST::RELATION('q', 2), FST::RELATION('r', 2),
		FST::RELATION('s', 2), FST::RELATION('t', 2),
		FST::RELATION('u', 2), FST::RELATION('v', 2),
		FST::RELATION('w', 2), FST::RELATION('x', 2),
		FST::RELATION('y', 2), FST::RELATION('z', 2),

		FST::RELATION('A', 2), FST::RELATION('B', 2),
		FST::RELATION('C', 2), FST::RELATION('D', 2),
		FST::RELATION('E', 2), FST::RELATION('F', 2),
		FST::RELATION('G', 2), FST::RELATION('H', 2),
		FST::RELATION('I', 2), FST::RELATION('J', 2),
		FST::RELATION('K', 2), FST::RELATION('L', 2),
		FST::RELATION('M', 2), FST::RELATION('N', 2),
		FST::RELATION('O', 2), FST::RELATION('P', 2),
		FST::RELATION('Q', 2), FST::RELATION('R', 2),
		FST::RELATION('S', 2), FST::RELATION('T', 2),
		FST::RELATION('U', 2), FST::RELATION('V', 2),
		FST::RELATION('W', 2), FST::RELATION('X', 2),
		FST::RELATION('Y', 2), FST::RELATION('Z', 2)
	),

	// ---- состояние 1: продолжение (буквы и цифры) ----
	FST::NODE(124,
		// буквы/цифры -> продолжение (1)
		FST::RELATION('a', 1), FST::RELATION('b', 1),
		FST::RELATION('c', 1), FST::RELATION('d', 1),
		FST::RELATION('e', 1), FST::RELATION('f', 1),
		FST::RELATION('g', 1), FST::RELATION('h', 1),
		FST::RELATION('i', 1), FST::RELATION('j', 1),
		FST::RELATION('k', 1), FST::RELATION('l', 1),
		FST::RELATION('m', 1), FST::RELATION('n', 1),
		FST::RELATION('o', 1), FST::RELATION('p', 1),
		FST::RELATION('q', 1), FST::RELATION('r', 1),
		FST::RELATION('s', 1), FST::RELATION('t', 1),
		FST::RELATION('u', 1), FST::RELATION('v', 1),
		FST::RELATION('w', 1), FST::RELATION('x', 1),
		FST::RELATION('y', 1), FST::RELATION('z', 1),

		FST::RELATION('A', 1), FST::RELATION('B', 1),
		FST::RELATION('C', 1), FST::RELATION('D', 1),
		FST::RELATION('E', 1), FST::RELATION('F', 1),
		FST::RELATION('G', 1), FST::RELATION('H', 1),
		FST::RELATION('I', 1), FST::RELATION('J', 1),
		FST::RELATION('K', 1), FST::RELATION('L', 1),
		FST::RELATION('M', 1), FST::RELATION('N', 1),
		FST::RELATION('O', 1), FST::RELATION('P', 1),
		FST::RELATION('Q', 1), FST::RELATION('R', 1),
		FST::RELATION('S', 1), FST::RELATION('T', 1),
		FST::RELATION('U', 1), FST::RELATION('V', 1),
		FST::RELATION('W', 1), FST::RELATION('X', 1),
		FST::RELATION('Y', 1), FST::RELATION('Z', 1),

		FST::RELATION('0', 1), FST::RELATION('1', 1),
		FST::RELATION('2', 1), FST::RELATION('3', 1),
		FST::RELATION('4', 1), FST::RELATION('5', 1),
		FST::RELATION('6', 1), FST::RELATION('7', 1),
		FST::RELATION('8', 1), FST::RELATION('9', 1),

		// буквы/цифры -> финальное (2)
		FST::RELATION('a', 2), FST::RELATION('b', 2),
		FST::RELATION('c', 2), FST::RELATION('d', 2),
		FST::RELATION('e', 2), FST::RELATION('f', 2),
		FST::RELATION('g', 2), FST::RELATION('h', 2),
		FST::RELATION('i', 2), FST::RELATION('j', 2),
		FST::RELATION('k', 2), FST::RELATION('l', 2),
		FST::RELATION('m', 2), FST::RELATION('n', 2),
		FST::RELATION('o', 2), FST::RELATION('p', 2),
		FST::RELATION('q', 2), FST::RELATION('r', 2),
		FST::RELATION('s', 2), FST::RELATION('t', 2),
		FST::RELATION('u', 2), FST::RELATION('v', 2),
		FST::RELATION('w', 2), FST::RELATION('x', 2),
		FST::RELATION('y', 2), FST::RELATION('z', 2),

		FST::RELATION('A', 2), FST::RELATION('B', 2),
		FST::RELATION('C', 2), FST::RELATION('D', 2),
		FST::RELATION('E', 2), FST::RELATION('F', 2),
		FST::RELATION('G', 2), FST::RELATION('H', 2),
		FST::RELATION('I', 2), FST::RELATION('J', 2),
		FST::RELATION('K', 2), FST::RELATION('L', 2),
		FST::RELATION('M', 2), FST::RELATION('N', 2),
		FST::RELATION('O', 2), FST::RELATION('P', 2),
		FST::RELATION('Q', 2), FST::RELATION('R', 2),
		FST::RELATION('S', 2), FST::RELATION('T', 2),
		FST::RELATION('U', 2), FST::RELATION('V', 2),
		FST::RELATION('W', 2), FST::RELATION('X', 2),
		FST::RELATION('Y', 2), FST::RELATION('Z', 2),

		FST::RELATION('0', 2), FST::RELATION('1', 2),
		FST::RELATION('2', 2), FST::RELATION('3', 2),
		FST::RELATION('4', 2), FST::RELATION('5', 2),
		FST::RELATION('6', 2), FST::RELATION('7', 2),
		FST::RELATION('8', 2), FST::RELATION('9', 2)
	),

	// ---- состояние 2: финальное ----
	FST::NODE()
);


FST::FST typeStringLiteral((char*)"", 4,
	FST::NODE(1,
		FST::RELATION('\"', 1)),
	FST::NODE(447,
		// ---- состояние 1: продолжение строки ----
		FST::RELATION('\x09', 1),
		FST::RELATION('\x20', 1), FST::RELATION('\x21', 1), FST::RELATION('\x22', 1), FST::RELATION('\x23', 1), FST::RELATION('\x24', 1), FST::RELATION('\x25', 1), FST::RELATION('\x26', 1), FST::RELATION('\x27', 1),
		FST::RELATION('\x28', 1), FST::RELATION('\x29', 1), FST::RELATION('\x2A', 1), FST::RELATION('\x2B', 1), FST::RELATION('\x2C', 1), FST::RELATION('\x2D', 1), FST::RELATION('\x2E', 1), FST::RELATION('\x2F', 1),
		FST::RELATION('\x30', 1), FST::RELATION('\x31', 1), FST::RELATION('\x32', 1), FST::RELATION('\x33', 1), FST::RELATION('\x34', 1), FST::RELATION('\x35', 1), FST::RELATION('\x36', 1), FST::RELATION('\x37', 1),
		FST::RELATION('\x38', 1), FST::RELATION('\x39', 1), FST::RELATION('\x3A', 1), FST::RELATION('\x3B', 1), FST::RELATION('\x3C', 1), FST::RELATION('\x3D', 1), FST::RELATION('\x3E', 1), FST::RELATION('\x3F', 1),
		FST::RELATION('\x40', 1), FST::RELATION('\x41', 1), FST::RELATION('\x42', 1), FST::RELATION('\x43', 1), FST::RELATION('\x44', 1), FST::RELATION('\x45', 1), FST::RELATION('\x46', 1), FST::RELATION('\x47', 1),
		FST::RELATION('\x48', 1), FST::RELATION('\x49', 1), FST::RELATION('\x4A', 1), FST::RELATION('\x4B', 1), FST::RELATION('\x4C', 1), FST::RELATION('\x4D', 1), FST::RELATION('\x4E', 1), FST::RELATION('\x4F', 1),
		FST::RELATION('\x50', 1), FST::RELATION('\x51', 1), FST::RELATION('\x52', 1), FST::RELATION('\x53', 1), FST::RELATION('\x54', 1), FST::RELATION('\x55', 1), FST::RELATION('\x56', 1), FST::RELATION('\x57', 1),
		FST::RELATION('\x58', 1), FST::RELATION('\x59', 1), FST::RELATION('\x5A', 1), FST::RELATION('\x5B', 1), FST::RELATION('\x5C', 1), FST::RELATION('\x5D', 1), FST::RELATION('\x5E', 1), FST::RELATION('\x5F', 1),
		FST::RELATION('\x60', 1), FST::RELATION('\x61', 1), FST::RELATION('\x62', 1), FST::RELATION('\x63', 1), FST::RELATION('\x64', 1), FST::RELATION('\x65', 1), FST::RELATION('\x66', 1), FST::RELATION('\x67', 1),
		FST::RELATION('\x68', 1), FST::RELATION('\x69', 1), FST::RELATION('\x6A', 1), FST::RELATION('\x6B', 1), FST::RELATION('\x6C', 1), FST::RELATION('\x6D', 1), FST::RELATION('\x6E', 1), FST::RELATION('\x6F', 1),
		FST::RELATION('\x70', 1), FST::RELATION('\x71', 1), FST::RELATION('\x72', 1), FST::RELATION('\x73', 1), FST::RELATION('\x74', 1), FST::RELATION('\x75', 1), FST::RELATION('\x76', 1), FST::RELATION('\x77', 1),
		FST::RELATION('\x78', 1), FST::RELATION('\x79', 1), FST::RELATION('\x7A', 1), FST::RELATION('\x7B', 1), FST::RELATION('\x7C', 1), FST::RELATION('\x7D', 1), FST::RELATION('\x7E', 1),

		FST::RELATION('\x80', 1), FST::RELATION('\x81', 1), FST::RELATION('\x82', 1), FST::RELATION('\x83', 1), FST::RELATION('\x84', 1), FST::RELATION('\x85', 1), FST::RELATION('\x86', 1), FST::RELATION('\x87', 1),
		FST::RELATION('\x88', 1), FST::RELATION('\x89', 1), FST::RELATION('\x8A', 1), FST::RELATION('\x8B', 1), FST::RELATION('\x8C', 1), FST::RELATION('\x8D', 1), FST::RELATION('\x8E', 1), FST::RELATION('\x8F', 1),
		FST::RELATION('\x90', 1), FST::RELATION('\x91', 1), FST::RELATION('\x92', 1), FST::RELATION('\x93', 1), FST::RELATION('\x94', 1), FST::RELATION('\x95', 1), FST::RELATION('\x96', 1), FST::RELATION('\x97', 1),
		FST::RELATION('\x99', 1), FST::RELATION('\x9A', 1), FST::RELATION('\x9B', 1), FST::RELATION('\x9C', 1), FST::RELATION('\x9D', 1), FST::RELATION('\x9E', 1), FST::RELATION('\x9F', 1),
		FST::RELATION('\xA0', 1), FST::RELATION('\xA1', 1), FST::RELATION('\xA2', 1), FST::RELATION('\xA3', 1), FST::RELATION('\xA4', 1), FST::RELATION('\xA5', 1), FST::RELATION('\xA6', 1), FST::RELATION('\xA7', 1),
		FST::RELATION('\xA8', 1), FST::RELATION('\xA9', 1), FST::RELATION('\xAA', 1), FST::RELATION('\xAB', 1), FST::RELATION('\xAC', 1), FST::RELATION('\xAD', 1), FST::RELATION('\xAE', 1), FST::RELATION('\xAF', 1),
		FST::RELATION('\xB0', 1), FST::RELATION('\xB1', 1), FST::RELATION('\xB2', 1), FST::RELATION('\xB3', 1), FST::RELATION('\xB4', 1), FST::RELATION('\xB5', 1), FST::RELATION('\xB6', 1), FST::RELATION('\xB7', 1),
		FST::RELATION('\xB8', 1), FST::RELATION('\xB9', 1), FST::RELATION('\xBA', 1), FST::RELATION('\xBB', 1), FST::RELATION('\xBC', 1), FST::RELATION('\xBD', 1), FST::RELATION('\xBE', 1), FST::RELATION('\xBF', 1),
		FST::RELATION('\xC0', 1), FST::RELATION('\xC1', 1), FST::RELATION('\xC2', 1), FST::RELATION('\xC3', 1), FST::RELATION('\xC4', 1), FST::RELATION('\xC5', 1), FST::RELATION('\xC6', 1), FST::RELATION('\xC7', 1),
		FST::RELATION('\xC8', 1), FST::RELATION('\xC9', 1), FST::RELATION('\xCA', 1), FST::RELATION('\xCB', 1), FST::RELATION('\xCC', 1), FST::RELATION('\xCD', 1), FST::RELATION('\xCE', 1), FST::RELATION('\xCF', 1),
		FST::RELATION('\xD0', 1), FST::RELATION('\xD1', 1), FST::RELATION('\xD2', 1), FST::RELATION('\xD3', 1), FST::RELATION('\xD4', 1), FST::RELATION('\xD5', 1), FST::RELATION('\xD6', 1), FST::RELATION('\xD7', 1),
		FST::RELATION('\xD8', 1), FST::RELATION('\xD9', 1), FST::RELATION('\xDA', 1), FST::RELATION('\xDB', 1), FST::RELATION('\xDC', 1), FST::RELATION('\xDD', 1), FST::RELATION('\xDE', 1), FST::RELATION('\xDF', 1),
		FST::RELATION('\xE0', 1), FST::RELATION('\xE1', 1), FST::RELATION('\xE2', 1), FST::RELATION('\xE3', 1), FST::RELATION('\xE4', 1), FST::RELATION('\xE5', 1), FST::RELATION('\xE6', 1), FST::RELATION('\xE7', 1),
		FST::RELATION('\xE8', 1), FST::RELATION('\xE9', 1), FST::RELATION('\xEA', 1), FST::RELATION('\xEB', 1), FST::RELATION('\xEC', 1), FST::RELATION('\xED', 1), FST::RELATION('\xEE', 1), FST::RELATION('\xEF', 1),
		FST::RELATION('\xF0', 1), FST::RELATION('\xF1', 1), FST::RELATION('\xF2', 1), FST::RELATION('\xF3', 1), FST::RELATION('\xF4', 1), FST::RELATION('\xF5', 1), FST::RELATION('\xF6', 1), FST::RELATION('\xF7', 1),
		FST::RELATION('\xF8', 1), FST::RELATION('\xF9', 1), FST::RELATION('\xFA', 1), FST::RELATION('\xFB', 1), FST::RELATION('\xFC', 1), FST::RELATION('\xFD', 1), FST::RELATION('\xFE', 1), FST::RELATION('\xFF', 1),

		FST::RELATION('\x09', 2),
		FST::RELATION('\x20', 2), FST::RELATION('\x21', 2), FST::RELATION('\x22', 2), FST::RELATION('\x23', 2), FST::RELATION('\x24', 2), FST::RELATION('\x25', 2), FST::RELATION('\x26', 2), FST::RELATION('\x27', 2),
		FST::RELATION('\x28', 2), FST::RELATION('\x29', 2), FST::RELATION('\x2A', 2), FST::RELATION('\x2B', 2), FST::RELATION('\x2C', 2), FST::RELATION('\x2D', 2), FST::RELATION('\x2E', 2), FST::RELATION('\x2F', 2),
		FST::RELATION('\x30', 2), FST::RELATION('\x31', 2), FST::RELATION('\x32', 2), FST::RELATION('\x33', 2), FST::RELATION('\x34', 2), FST::RELATION('\x35', 2), FST::RELATION('\x36', 2), FST::RELATION('\x37', 2),
		FST::RELATION('\x38', 2), FST::RELATION('\x39', 2), FST::RELATION('\x3A', 2), FST::RELATION('\x3B', 2), FST::RELATION('\x3C', 2), FST::RELATION('\x3D', 2), FST::RELATION('\x3E', 2), FST::RELATION('\x3F', 2),
		FST::RELATION('\x40', 2), FST::RELATION('\x41', 2), FST::RELATION('\x42', 2), FST::RELATION('\x43', 2), FST::RELATION('\x44', 2), FST::RELATION('\x45', 2), FST::RELATION('\x46', 2), FST::RELATION('\x47', 2),
		FST::RELATION('\x48', 2), FST::RELATION('\x49', 2), FST::RELATION('\x4A', 2), FST::RELATION('\x4B', 2), FST::RELATION('\x4C', 2), FST::RELATION('\x4D', 2), FST::RELATION('\x4E', 2), FST::RELATION('\x4F', 2),
		FST::RELATION('\x50', 2), FST::RELATION('\x51', 2), FST::RELATION('\x52', 2), FST::RELATION('\x53', 2), FST::RELATION('\x54', 2), FST::RELATION('\x55', 2), FST::RELATION('\x56', 2), FST::RELATION('\x57', 2),
		FST::RELATION('\x58', 2), FST::RELATION('\x59', 2), FST::RELATION('\x5A', 2), FST::RELATION('\x5B', 2), FST::RELATION('\x5C', 2), FST::RELATION('\x5D', 2), FST::RELATION('\x5E', 2), FST::RELATION('\x5F', 2),
		FST::RELATION('\x60', 2), FST::RELATION('\x61', 2), FST::RELATION('\x62', 2), FST::RELATION('\x63', 2), FST::RELATION('\x64', 2), FST::RELATION('\x65', 2), FST::RELATION('\x66', 2), FST::RELATION('\x67', 2),
		FST::RELATION('\x68', 2), FST::RELATION('\x69', 2), FST::RELATION('\x6A', 2), FST::RELATION('\x6B', 2), FST::RELATION('\x6C', 2), FST::RELATION('\x6D', 2), FST::RELATION('\x6E', 2), FST::RELATION('\x6F', 2),
		FST::RELATION('\x70', 2), FST::RELATION('\x71', 2), FST::RELATION('\x72', 2), FST::RELATION('\x73', 2), FST::RELATION('\x74', 2), FST::RELATION('\x75', 2), FST::RELATION('\x76', 2), FST::RELATION('\x77', 2),
		FST::RELATION('\x78', 2), FST::RELATION('\x79', 2), FST::RELATION('\x7A', 2), FST::RELATION('\x7B', 2), FST::RELATION('\x7C', 2), FST::RELATION('\x7D', 2), FST::RELATION('\x7E', 2),

		FST::RELATION('\x80', 2), FST::RELATION('\x81', 2), FST::RELATION('\x82', 2), FST::RELATION('\x83', 2), FST::RELATION('\x84', 2), FST::RELATION('\x85', 2), FST::RELATION('\x86', 2), FST::RELATION('\x87', 2),
		FST::RELATION('\x88', 2), FST::RELATION('\x89', 2), FST::RELATION('\x8A', 2), FST::RELATION('\x8B', 2), FST::RELATION('\x8C', 2), FST::RELATION('\x8D', 2), FST::RELATION('\x8E', 2), FST::RELATION('\x8F', 2),
		FST::RELATION('\x90', 2), FST::RELATION('\x91', 2), FST::RELATION('\x92', 2), FST::RELATION('\x93', 2), FST::RELATION('\x94', 2), FST::RELATION('\x95', 2), FST::RELATION('\x96', 2), FST::RELATION('\x97', 2),
		FST::RELATION('\x99', 2), FST::RELATION('\x9A', 2), FST::RELATION('\x9B', 2), FST::RELATION('\x9C', 2), FST::RELATION('\x9D', 2), FST::RELATION('\x9E', 2), FST::RELATION('\x9F', 2),
		FST::RELATION('\xA0', 2), FST::RELATION('\xA1', 2), FST::RELATION('\xA2', 2), FST::RELATION('\xA3', 2), FST::RELATION('\xA4', 2), FST::RELATION('\xA5', 2), FST::RELATION('\xA6', 2), FST::RELATION('\xA7', 2),
		FST::RELATION('\xA8', 2), FST::RELATION('\xA9', 2), FST::RELATION('\xAA', 2), FST::RELATION('\xAB', 2), FST::RELATION('\xAC', 2), FST::RELATION('\xAD', 2), FST::RELATION('\xAE', 2), FST::RELATION('\xAF', 2),
		FST::RELATION('\xB0', 2), FST::RELATION('\xB1', 2), FST::RELATION('\xB2', 2), FST::RELATION('\xB3', 2), FST::RELATION('\xB4', 2), FST::RELATION('\xB5', 2), FST::RELATION('\xB6', 2), FST::RELATION('\xB7', 2),
		FST::RELATION('\xB8', 2), FST::RELATION('\xB9', 2), FST::RELATION('\xBA', 2), FST::RELATION('\xBB', 2), FST::RELATION('\xBC', 2), FST::RELATION('\xBD', 2), FST::RELATION('\xBE', 2), FST::RELATION('\xBF', 2),
		FST::RELATION('\xC0', 2), FST::RELATION('\xC1', 2), FST::RELATION('\xC2', 2), FST::RELATION('\xC3', 2), FST::RELATION('\xC4', 2), FST::RELATION('\xC5', 2), FST::RELATION('\xC6', 2), FST::RELATION('\xC7', 2),
		FST::RELATION('\xC8', 2), FST::RELATION('\xC9', 2), FST::RELATION('\xCA', 2), FST::RELATION('\xCB', 2), FST::RELATION('\xCC', 2), FST::RELATION('\xCD', 2), FST::RELATION('\xCE', 2), FST::RELATION('\xCF', 2),
		FST::RELATION('\xD0', 2), FST::RELATION('\xD1', 2), FST::RELATION('\xD2', 2), FST::RELATION('\xD3', 2), FST::RELATION('\xD4', 2), FST::RELATION('\xD5', 2), FST::RELATION('\xD6', 2), FST::RELATION('\xD7', 2),
		FST::RELATION('\xD8', 2), FST::RELATION('\xD9', 2), FST::RELATION('\xDA', 2), FST::RELATION('\xDB', 2), FST::RELATION('\xDC', 2), FST::RELATION('\xDD', 2), FST::RELATION('\xDE', 2), FST::RELATION('\xDF', 2),
		FST::RELATION('\xE0', 2), FST::RELATION('\xE1', 2), FST::RELATION('\xE2', 2), FST::RELATION('\xE3', 2), FST::RELATION('\xE4', 2), FST::RELATION('\xE5', 2), FST::RELATION('\xE6', 2), FST::RELATION('\xE7', 2),
		FST::RELATION('\xE8', 2), FST::RELATION('\xE9', 2), FST::RELATION('\xEA', 2), FST::RELATION('\xEB', 2), FST::RELATION('\xEC', 2), FST::RELATION('\xED', 2), FST::RELATION('\xEE', 2), FST::RELATION('\xEF', 2),
		FST::RELATION('\xF0', 2), FST::RELATION('\xF1', 2), FST::RELATION('\xF2', 2), FST::RELATION('\xF3', 2), FST::RELATION('\xF4', 2), FST::RELATION('\xF5', 2), FST::RELATION('\xF6', 2), FST::RELATION('\xF7', 2),
		FST::RELATION('\xF8', 2), FST::RELATION('\xF9', 2), FST::RELATION('\xFA', 2), FST::RELATION('\xFB', 2), FST::RELATION('\xFC', 2), FST::RELATION('\xFD', 2), FST::RELATION('\xFE', 2), FST::RELATION('\xFF', 2),

		// закрывающая кавычка
		FST::RELATION('\"', 3)
	),
	FST::NODE(1, FST::RELATION('\"', 3)),
	FST::NODE()
);

FST::FST typeSymbLiteral((char*)"", 4,
	FST::NODE(1,
		FST::RELATION('\'', 1)),
	FST::NODE(223,
		// ---- состояние 1: продолжение строки ----
		FST::RELATION('\x09', 2),
		FST::RELATION('\x20', 2), FST::RELATION('\x21', 2), FST::RELATION('\x22',2),  FST::RELATION('\x23', 2), FST::RELATION('\x24', 2), FST::RELATION('\x25', 2), FST::RELATION('\x26', 2), FST::RELATION('\x27', 2),
		FST::RELATION('\x28', 2), FST::RELATION('\x29', 2), FST::RELATION('\x2A', 2), FST::RELATION('\x2B', 2), FST::RELATION('\x2C', 2), FST::RELATION('\x2D', 2), FST::RELATION('\x2E', 2), FST::RELATION('\x2F', 2),
		FST::RELATION('\x30', 2), FST::RELATION('\x31', 2), FST::RELATION('\x32', 2), FST::RELATION('\x33', 2), FST::RELATION('\x34', 2), FST::RELATION('\x35', 2), FST::RELATION('\x36', 2), FST::RELATION('\x37', 2),
		FST::RELATION('\x38', 2), FST::RELATION('\x39', 2), FST::RELATION('\x3A', 2), FST::RELATION('\x3B', 2), FST::RELATION('\x3C', 2), FST::RELATION('\x3D', 2), FST::RELATION('\x3E', 2), FST::RELATION('\x3F', 2),
		FST::RELATION('\x40', 2), FST::RELATION('\x41', 2), FST::RELATION('\x42', 2), FST::RELATION('\x43', 2), FST::RELATION('\x44', 2), FST::RELATION('\x45', 2), FST::RELATION('\x46', 2), FST::RELATION('\x47', 2),
		FST::RELATION('\x48', 2), FST::RELATION('\x49', 2), FST::RELATION('\x4A', 2), FST::RELATION('\x4B', 2), FST::RELATION('\x4C', 2), FST::RELATION('\x4D', 2), FST::RELATION('\x4E', 2), FST::RELATION('\x4F', 2),
		FST::RELATION('\x50', 2), FST::RELATION('\x51', 2), FST::RELATION('\x52', 2), FST::RELATION('\x53', 2), FST::RELATION('\x54', 2), FST::RELATION('\x55', 2), FST::RELATION('\x56', 2), FST::RELATION('\x57', 2),
		FST::RELATION('\x58', 2), FST::RELATION('\x59', 2), FST::RELATION('\x5A', 2), FST::RELATION('\x5B', 2), FST::RELATION('\x5C', 2), FST::RELATION('\x5D', 2), FST::RELATION('\x5E', 2), FST::RELATION('\x5F', 2),
		FST::RELATION('\x60', 2), FST::RELATION('\x61', 2), FST::RELATION('\x62', 2), FST::RELATION('\x63', 2), FST::RELATION('\x64', 2), FST::RELATION('\x65', 2), FST::RELATION('\x66', 2), FST::RELATION('\x67', 2),
		FST::RELATION('\x68', 2), FST::RELATION('\x69', 2), FST::RELATION('\x6A', 2), FST::RELATION('\x6B', 2), FST::RELATION('\x6C', 2), FST::RELATION('\x6D', 2), FST::RELATION('\x6E', 2), FST::RELATION('\x6F', 2),
		FST::RELATION('\x70', 2), FST::RELATION('\x71', 2), FST::RELATION('\x72', 2), FST::RELATION('\x73', 2), FST::RELATION('\x74', 2), FST::RELATION('\x75', 2), FST::RELATION('\x76', 2), FST::RELATION('\x77', 2),
		FST::RELATION('\x78', 2), FST::RELATION('\x79', 2), FST::RELATION('\x7A', 2), FST::RELATION('\x7B', 2), FST::RELATION('\x7C', 2), FST::RELATION('\x7D', 2), FST::RELATION('\x7E', 2),
							  
		FST::RELATION('\x80', 2), FST::RELATION('\x81', 2), FST::RELATION('\x82', 2), FST::RELATION('\x83', 2), FST::RELATION('\x84', 2), FST::RELATION('\x85', 2), FST::RELATION('\x86', 2), FST::RELATION('\x87', 2),
		FST::RELATION('\x88', 2), FST::RELATION('\x89', 2), FST::RELATION('\x8A', 2), FST::RELATION('\x8B', 2), FST::RELATION('\x8C', 2), FST::RELATION('\x8D', 2), FST::RELATION('\x8E', 2), FST::RELATION('\x8F', 2),
		FST::RELATION('\x90', 2), FST::RELATION('\x91', 2), FST::RELATION('\x92', 2), FST::RELATION('\x93', 2), FST::RELATION('\x94', 2), FST::RELATION('\x95', 2), FST::RELATION('\x96', 2), FST::RELATION('\x97', 2),
		FST::RELATION('\x99', 2), FST::RELATION('\x9A', 2), FST::RELATION('\x9B', 2), FST::RELATION('\x9C', 2), FST::RELATION('\x9D', 2), FST::RELATION('\x9E', 2), FST::RELATION('\x9F', 2),
		FST::RELATION('\xA0', 2), FST::RELATION('\xA1', 2), FST::RELATION('\xA2', 2), FST::RELATION('\xA3', 2), FST::RELATION('\xA4', 2), FST::RELATION('\xA5', 2), FST::RELATION('\xA6', 2), FST::RELATION('\xA7', 2),
		FST::RELATION('\xA8', 2), FST::RELATION('\xA9', 2), FST::RELATION('\xAA', 2), FST::RELATION('\xAB', 2), FST::RELATION('\xAC', 2), FST::RELATION('\xAD', 2), FST::RELATION('\xAE', 2), FST::RELATION('\xAF', 2),
		FST::RELATION('\xB0', 2), FST::RELATION('\xB1', 2), FST::RELATION('\xB2', 2), FST::RELATION('\xB3', 2), FST::RELATION('\xB4', 2), FST::RELATION('\xB5', 2), FST::RELATION('\xB6', 2), FST::RELATION('\xB7', 2),
		FST::RELATION('\xB8', 2), FST::RELATION('\xB9', 2), FST::RELATION('\xBA', 2), FST::RELATION('\xBB', 2), FST::RELATION('\xBC', 2), FST::RELATION('\xBD', 2), FST::RELATION('\xBE', 2), FST::RELATION('\xBF', 2),
		FST::RELATION('\xC0', 2), FST::RELATION('\xC1', 2), FST::RELATION('\xC2', 2), FST::RELATION('\xC3', 2), FST::RELATION('\xC4', 2), FST::RELATION('\xC5', 2), FST::RELATION('\xC6', 2), FST::RELATION('\xC7', 2),
		FST::RELATION('\xC8', 2), FST::RELATION('\xC9', 2), FST::RELATION('\xCA', 2), FST::RELATION('\xCB', 2), FST::RELATION('\xCC', 2), FST::RELATION('\xCD', 2), FST::RELATION('\xCE', 2), FST::RELATION('\xCF', 2),
		FST::RELATION('\xD0', 2), FST::RELATION('\xD1', 2), FST::RELATION('\xD2', 2), FST::RELATION('\xD3', 2), FST::RELATION('\xD4', 2), FST::RELATION('\xD5', 2), FST::RELATION('\xD6', 2), FST::RELATION('\xD7', 2),
		FST::RELATION('\xD8', 2), FST::RELATION('\xD9', 2), FST::RELATION('\xDA', 2), FST::RELATION('\xDB', 2), FST::RELATION('\xDC', 2), FST::RELATION('\xDD', 2), FST::RELATION('\xDE', 2), FST::RELATION('\xDF', 2),
		FST::RELATION('\xE0', 2), FST::RELATION('\xE1', 2), FST::RELATION('\xE2', 2), FST::RELATION('\xE3', 2), FST::RELATION('\xE4', 2), FST::RELATION('\xE5', 2), FST::RELATION('\xE6', 2), FST::RELATION('\xE7', 2),
		FST::RELATION('\xE8', 2), FST::RELATION('\xE9', 2), FST::RELATION('\xEA', 2), FST::RELATION('\xEB', 2), FST::RELATION('\xEC', 2), FST::RELATION('\xED', 2), FST::RELATION('\xEE', 2), FST::RELATION('\xEF', 2),
		FST::RELATION('\xF0', 2), FST::RELATION('\xF1', 2), FST::RELATION('\xF2', 2), FST::RELATION('\xF3', 2), FST::RELATION('\xF4', 2), FST::RELATION('\xF5', 2), FST::RELATION('\xF6', 2), FST::RELATION('\xF7', 2),
		FST::RELATION('\xF8', 2), FST::RELATION('\xF9', 2), FST::RELATION('\xFA', 2), FST::RELATION('\xFB', 2), FST::RELATION('\xFC', 2), FST::RELATION('\xFD', 2), FST::RELATION('\xFE', 2), FST::RELATION('\xFF', 2)
	),
	FST::NODE(1, FST::RELATION('\'', 3)),
	FST::NODE()
);

FST::FST typeNumbLiteral((char*)"", 7,

	// 0: старт
	FST::NODE(20,
		FST::RELATION('0', 3), FST::RELATION('0', 6),
		FST::RELATION('1', 1), FST::RELATION('1', 6),
		FST::RELATION('2', 1), FST::RELATION('2', 6),
		FST::RELATION('3', 1), FST::RELATION('3', 6),
		FST::RELATION('4', 1), FST::RELATION('4', 6),
		FST::RELATION('5', 1), FST::RELATION('5', 6),
		FST::RELATION('6', 1), FST::RELATION('6', 6),
		FST::RELATION('7', 1), FST::RELATION('7', 6),
		FST::RELATION('8', 1), FST::RELATION('8', 6),
		FST::RELATION('9', 1), FST::RELATION('9', 6)
	),

	// 1: десятичные цифры + суффикс
	FST::NODE(22,
		FST::RELATION('0', 1), FST::RELATION('0', 6),
		FST::RELATION('1', 1), FST::RELATION('1', 6),
		FST::RELATION('2', 1), FST::RELATION('2', 6),
		FST::RELATION('3', 1), FST::RELATION('3', 6),
		FST::RELATION('4', 1), FST::RELATION('4', 6),
		FST::RELATION('5', 1), FST::RELATION('5', 6),
		FST::RELATION('6', 1), FST::RELATION('6', 6),
		FST::RELATION('7', 1), FST::RELATION('7', 6),
		FST::RELATION('8', 1), FST::RELATION('8', 6),
		FST::RELATION('9', 1), FST::RELATION('9', 6),
		FST::RELATION('u', 6), FST::RELATION('U', 6)
	),

	// 2: после '0d'
	FST::NODE(22,
		FST::RELATION('0', 1), FST::RELATION('0', 6),
		FST::RELATION('1', 1), FST::RELATION('1', 6),
		FST::RELATION('2', 1), FST::RELATION('2', 6),
		FST::RELATION('3', 1), FST::RELATION('3', 6),
		FST::RELATION('4', 1), FST::RELATION('4', 6),
		FST::RELATION('5', 1), FST::RELATION('5', 6),
		FST::RELATION('6', 1), FST::RELATION('6', 6),
		FST::RELATION('7', 1), FST::RELATION('7', 6),
		FST::RELATION('8', 1), FST::RELATION('8', 6),
		FST::RELATION('9', 1), FST::RELATION('9', 6),
		FST::RELATION('u', 6), FST::RELATION('U', 6)
	),

	// 3: после ведущего '0': префикс d / o, либо сразу суффикс (0u)
	FST::NODE(4,
		FST::RELATION('d', 2),
		FST::RELATION('o', 4),
		FST::RELATION('u', 6), FST::RELATION('U', 6)
	),

	// 4: после '0o'
	FST::NODE(16,
		FST::RELATION('0', 5), FST::RELATION('0', 6),
		FST::RELATION('1', 5), FST::RELATION('1', 6),
		FST::RELATION('2', 5), FST::RELATION('2', 6),
		FST::RELATION('3', 5), FST::RELATION('3', 6),
		FST::RELATION('4', 5), FST::RELATION('4', 6),
		FST::RELATION('5', 5), FST::RELATION('5', 6),
		FST::RELATION('6', 5), FST::RELATION('6', 6),
		FST::RELATION('7', 5), FST::RELATION('7', 6)
	),

	// 5: продолжение восьмеричных цифр + суффикс
	FST::NODE(18,
		FST::RELATION('0', 5), FST::RELATION('0', 6),
		FST::RELATION('1', 5), FST::RELATION('1', 6),
		FST::RELATION('2', 5), FST::RELATION('2', 6),
		FST::RELATION('3', 5), FST::RELATION('3', 6),
		FST::RELATION('4', 5), FST::RELATION('4', 6),
		FST::RELATION('5', 5), FST::RELATION('5', 6),
		FST::RELATION('6', 5), FST::RELATION('6', 6),
		FST::RELATION('7', 5), FST::RELATION('7', 6),
		FST::RELATION('u', 6), FST::RELATION('U', 6)
	),

	// 6: финальное (единственное, последнее)
	FST::NODE()
);
struct stFunc {
	const char* name;
	IT::IDDATATYPE datatype;
};
#define STLIBSIZE 8


stFunc standartLib[] = {
	{"log", IT::VOID},
	{"logLine", IT::VOID},
	{"tell", IT::VOID},
	{"date", IT::STR},
	{"time", IT::STR},
	{"swap", IT::VOID},
	{"max", IT::INT},
	{"min", IT::INT}
};


bool check(char* str, FST::FST fst) {
	fst.string = str;
	return FST::execute(fst);
}

IT::IDDATATYPE getDataTypeFromWord(const char* word, LT::LexTable& lt) {
	if (strcmp(word, "integer") == 0 && lt.size >= 2 && LT::GetEntry(lt, lt.size - 2).lexema == LEX_UNS)
		return IT::UNSINT;
	if (strcmp(word, "integer") == 0)
		return IT::INT;
	if (strcmp(word, "string") == 0)
		return IT::STR;
	if (strcmp(word, "symbol") == 0) 
		return IT::CH;

	return IT::INT;
}

namespace Lexer {

	using namespace std;

	LEX analyse(In::IN& in, LT::LexTable& lt, IT::IdTable& it) {

		for (int s = 0; s < STLIBSIZE; s++)
		{
			if (IT::IsId(it, (char*)standartLib[s].name) == (int)TI_NULLIDX)
			{
				IT::Entry libEntry;
				libEntry.structType[0] = '\0';

				libEntry.idxfirstLE = 0;
				strcpy_s(libEntry.id, standartLib[s].name);
				libEntry.iddatatype = standartLib[s].datatype;
				libEntry.idtype = IT::STDL;
				if (standartLib[s].datatype == IT::INT)
				{
					libEntry.value.vint = TI_INT_DEFAULT;
				}
				else if (standartLib[s].datatype == IT::STR)
				{
					libEntry.value.vstr.len = 0;
					libEntry.value.vstr.str[0] = TI_STR_DEFAULT;
				}
				else if (standartLib[s].datatype == IT::VOID)
				{
					libEntry.value.vint = 0;
				}
				IT::Add(it, libEntry);
			}
		}

		char currentFunction[ID_MAXSIZE] = { 0 };
		char currentStruct[ID_MAXSIZE] = { 0 };

		int bracedepth = 0;
		int line = 1;
		int i = 0;
		int col = 1;
		char lastTypeWord[32] = "";
		while (i < in.size) {

			if (in.text[i] == '|') {
		
					line++;
					col = 1;
					i++;
					continue;

			}
			if (in.text[i] == ' ')
			{
				i++;
				col++;
				continue;
			}
			//_____________________keyword_________________________

			if (('a' <= in.text[i] && in.text[i] <= 'z')) {
				char buf[ID_MAXSIZE + 1];
				int len = 0;
				while ((in.size > i && (('a' <= in.text[i] && in.text[i] <= 'z') || 'A' <= in.text[i] && in.text[i] <= 'Z')) || ('0' <= in.text[i] && in.text[i] <= '9')) {
					if (len >= ID_MAXSIZE) 
						throw ERROR_THROW_IN(205, line, col);
					col++;
					buf[len++] = in.text[i++];
				}
				buf[len] = '\0';


				if (check(buf, typeString)) {
					if (lt.size > 0 && LT::GetEntry(lt, lt.size - 1).lexema == LEX_UNS)
					{
						throw ERROR_THROW(126);
					}
					LT::Entry entr = { LEX_TYPE, line, col };
					strcpy_s(lastTypeWord, buf);
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeSymbol)) {
					if (lt.size > 0 && LT::GetEntry(lt, lt.size - 1).lexema == LEX_UNS)
					{
						throw ERROR_THROW(126);
					}
					LT::Entry entr = { LEX_TYPE, line };
					strcpy_s(lastTypeWord, buf);
					LT::Add(lt, entr);
					//i++;
					continue;
				}
	
				if (check(buf, typeUns)) {
					LT::Entry entr = { LEX_UNS, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeInteger)) {
					LT::Entry entr = { LEX_TYPE, line };
					strcpy_s(lastTypeWord, buf);
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeStructure)) {
					LT::Entry entr = { LEX_STRUCTURE, line };
					LT::Add(lt, entr);
					continue;
				}
				if (check(buf, typeFunction)) {
					LT::Entry entr = { LEX_FUNC, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeDeclare)) {
					LT::Entry entr = { LEX_DECLARE, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeRepeat)) {
					LT::Entry entr = { LEX_REPEAT, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeTimes)) {
					LT::Entry entr = { LEX_TIMES, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeBack)) {
					LT::Entry entr = { LEX_RETURN, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeCycle)) {
					LT::Entry entr = { LEX_CYCLE, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeIf)) {
					LT::Entry entr = { LEX_IF, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeElse)) {
					LT::Entry entr = { LEX_OTHERWISE, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeAnd)) {
					LT::Entry entr = { LEX_CAND, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeOr)) {
					LT::Entry entr = { LEX_COR, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeNot)) {
					LT::Entry entr = { LEX_CNOT, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeUntil)) {
					LT::Entry entr = { LEX_UNTIL, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				
				if (check(buf, typeBase)) {
					strcpy_s(currentFunction, "\0");
					LT::Entry entr = { LEX_BASE, line };
					LT::Add(lt, entr);
					//i++;
					continue;
				}

				//___ind____
				if (check(buf, typeIdentificator)) {
					//если стандартная библиотека
					int stdIdx = -1;
					for (int s = 0; s < STLIBSIZE; s++)
					{
						if (strcmp(buf, standartLib[s].name) == 0)
						{
							stdIdx = s;
							break;
						}
					}

					if (stdIdx != -1)
					{
						int index = IT::IsId(it, (char*)standartLib[stdIdx].name);
						if (index == (int)TI_NULLIDX)
						{
							IT::Entry libEntry;
							libEntry.idxfirstLE = lt.size;
							strcpy_s(libEntry.id, standartLib[stdIdx].name);
							libEntry.iddatatype = standartLib[stdIdx].datatype;
							libEntry.idtype = IT::STDL;
							IT::Add(it, libEntry);
							index = it.size - 1;
						}
						LT::Entry lEntry{ LEX_ID, line, index };
						LT::Add(lt, lEntry);
						continue;
					}


					//не стандартная
					if (strlen(buf) >= ID_MAXSIZE)
						throw ERROR_THROW_IN(205, line, col);
					int idLen = (len > ID_MAXSIZE) ? ID_MAXSIZE : len;
					char id[ID_MAXSIZE] = { 0 };
					strcpy_s(id, buf);

					auto prevLex = [&](int offsetFromEnd) -> char {
						return lt.size - offsetFromEnd >= 0 ? LT::GetEntry(lt, lt.size - offsetFromEnd).lexema : '\0';
					};

					if (prevLex(1) == LEX_UNS) {
						int si = IT::IsId(it, id);                       // структуры глобальные, без префикса
						if (si != (int)TI_NULLIDX && it.table[si].idtype == IT::S)
							throw ERROR_THROW_IN(126, line, col);        // declare uns point p;
					}

					bool isFuncDecl = (lt.size >= 2 && prevLex(2) == LEX_FUNC &&  prevLex(1) == LEX_TYPE) || (lt.size >= 3 && prevLex(3) == LEX_FUNC && prevLex(2) == LEX_UNS && prevLex(1) == LEX_TYPE);

					
					bool isParamDecl = (prevLex(1) == LEX_TYPE && (prevLex(2) == LEX_LEFTHESIS || prevLex(2) == LEX_COMMA))
						|| (prevLex(1) == LEX_TYPE && prevLex(2) == LEX_UNS && (prevLex(3) == LEX_LEFTHESIS || prevLex(3) == LEX_COMMA));

					bool isVarDecl = ((lt.size >= 2 && prevLex(2) == LEX_DECLARE && (prevLex(1) == LEX_TYPE)) || (lt.size >= 3 && prevLex(3) == LEX_DECLARE && prevLex(2) == LEX_UNS && (prevLex(1) == LEX_TYPE)));

					bool isStructVarDecl = prevLex(2) == LEX_DECLARE 
						&& prevLex(1) == LEX_ID && it.table[LT::GetEntry(lt, lt.size - 1).idxTI].idtype == IT::S;

					bool isStructDecl = (prevLex(1) == LEX_STRUCTURE);

					bool isDecl = isFuncDecl || isParamDecl || isVarDecl || isStructDecl || isStructVarDecl;

					int nextIdx = i;
					while (nextIdx < in.size && in.text[nextIdx] == ' ') {
						nextIdx++;
					}

					bool hasCallParen = (!isFuncDecl && nextIdx < in.size && in.text[nextIdx] == '(');



					char fullId[ID_MAXSIZE] = { 0 };
					
					const char* scopeName = currentFunction[0] ? currentFunction : currentStruct;
					if (isFuncDecl || isStructDecl || scopeName[0] == '\0')
						strcpy_s(fullId, id);
					else if (strlen(scopeName) + 1 + strlen(id) >= ID_MAXSIZE) {
						if (isDecl)
							throw ERROR_THROW_IN(205, line, col);
							strcpy_s(fullId, id);                
					}
					else {
						strcpy_s(fullId, scopeName);
						strcat_s(fullId, "_");
						strcat_s(fullId, id);
					}

					int index = IT::IsId(it, fullId);
					
					bool isFieldAccess = (prevLex(1) == LEX_DOT && prevLex(2) == LEX_ID);
					if (isFieldAccess) {
						IT::Entry& var = it.table[LT::GetEntry(lt, lt.size - 2).idxTI];
						if (var.iddatatype != IT::STRUCT || var.structType[0] == '\0')
							throw ERROR_THROW_IN(134, line, col);   // точка не у структуры
						if (strlen(var.structType) + 1 + strlen(id) >= ID_MAXSIZE)   // FIX-2
							throw ERROR_THROW_IN(130, line, col);
						strcpy_s(fullId, var.structType);
						strcat_s(fullId, "_");
						strcat_s(fullId, id);
						index = IT::IsId(it, fullId);
						if (index == TI_NULLIDX) 
							throw ERROR_THROW_IN(130, line, col);
						LT::Add(lt, LT::Entry{ LEX_ID, line, index });
						continue;
					}

					if (index == (int)TI_NULLIDX && !isDecl && strcmp(fullId, id) != 0) {
						index = IT::IsId(it, id);
						if (index != (int)TI_NULLIDX)
							strcpy_s(fullId, id);
					}

					if (index == (int)TI_NULLIDX) {
						IT::Entry entr;
						entr.structType[0] = '\0';
						entr.iddatatype = IT::INT;
						entr.idxfirstLE = lt.size;
						strcpy_s(entr.id, fullId);


						IT::IDDATATYPE dt = getDataTypeFromWord(lastTypeWord, lt);
						if (isFuncDecl) {
							entr.iddatatype = dt;
							entr.idtype = IT::F;
							switch (dt)
							{
							case IT::INT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							case IT::STR: {
								entr.value.vstr.str[0] = TI_STR_DEFAULT;
								break;
							}
							case IT::UNSINT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							default:
								break;
							}

							if (lt.size < 3 || LT::GetEntry(lt, lt.size - 3).lexema != LEX_DECLARE) {
								strcpy_s(currentFunction, id);
							}
						}
						else if (isStructDecl) {
							entr.iddatatype = IT::STRUCT;
							entr.idtype = IT::S;
							strcpy_s(currentStruct, id);
						}
						else if (isStructVarDecl) {
							entr.iddatatype = IT::STRUCT;
							entr.idtype = IT::V;
							strcpy_s(entr.structType, it.table[LT::GetEntry(lt, lt.size - 1).idxTI].id);
						}
						else if (isParamDecl) {
							entr.iddatatype = dt;
							entr.idtype = IT::P;
							switch (dt)
							{
							case IT::INT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							case IT::STR: {
								entr.value.vstr.str[0] = TI_STR_DEFAULT;
								break;
							}
							case IT::UNSINT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							default:
								break;
							}
						}
						else if (isVarDecl) {
							entr.iddatatype = dt;
							entr.idtype = (currentStruct[0] != '\0') ? IT::FIELD : IT::V;
							if (entr.idtype == IT::FIELD) 
								strcpy_s(entr.structType, currentStruct);
							switch (dt)
							{
							case IT::INT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							case IT::STR: {
								entr.value.vstr.str[0] = TI_STR_DEFAULT;
								break;
							}
							case IT::UNSINT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							default:
								break;
							}
						}
						else if (hasCallParen) {
							entr.idtype = IT::F;
						}
						IT::Add(it, entr);
						index = it.size - 1;
					}
					LT::Entry lEntry{ LEX_ID, line, index };
					LT::Add(lt, lEntry);
				}
				else {
					// не ключевое слово и длиннее 5 букв - недопустимый идентификатор
					throw ERROR_THROW_IN(120, line, col);
				}
				continue;
			}
			//__Целочисл литерал_
			if (('0' <= in.text[i] && in.text[i] <= '9') || in.text[i] == 'd' || in.text[i] == 'o') {
				bool isDec = true;
				bool isOct = false;
				bool hasUnsSuffix = false;
				int dPos = 0;
				char digits[32] = { 0 };
				int len = 0;

				while (in.size > i &&
					(('0' <= in.text[i] && in.text[i] <= '9') ||
						in.text[i] == 'd' || in.text[i] == 'o' ||
						in.text[i] == 'u')) {

					if (len >= 31)                               // число не поместилось в буфер
						throw ERROR_THROW_IN(206, line, col);

					if (in.text[i] == 'o') {
						isOct = true;
						isDec = false;
					}
					else if (in.text[i] == 'd') {
						dPos = len;
					}
					else if (in.text[i] == 'u') {
						hasUnsSuffix = true;
						col++;
						digits[len++] = in.text[i++];
						break;
					}

					col++;
					digits[len++] = in.text[i++];
				}
				digits[len] = '\0';

				char numPart[32] = { 0 };
				strcpy_s(numPart, digits);
				int numLen = (strlen(numPart));
				if (hasUnsSuffix && numLen > 0 && (numPart[numLen - 1] == 'u')) {
					numPart[numLen - 1] = '\0';
				}

				if (check(digits, typeNumbLiteral)) {
					IT::Entry IntLitEntry;
					IntLitEntry.idxfirstLE = lt.size;
					memset(IntLitEntry.id, 0, ID_MAXSIZE);
					IntLitEntry.iddatatype = hasUnsSuffix ? IT::UNSINT : IT::INT;
					IntLitEntry.idtype = IT::L;

					if (isOct)
					{
						IntLitEntry.Numsyst = IT::OCT;
						unsigned long long result = 0;
						int k = 2;
						while (numPart[k] != '\0')
						{
							result = result * 8 + (numPart[k] - '0');
							if (result > 0xFFFFFFFFull)          // больше, чем вмещает даже uns integer
								throw ERROR_THROW_IN(206, line, col);
							k++;
						}
						IntLitEntry.value.vint = result;
					}
					else if (isDec)
					{
						const char* decSrc = (dPos != 0) ? (numPart + 2) : numPart;
						unsigned long long res = 0;
						for (int k = 0; decSrc[k] != '\0'; k++)
						{
							res = res * 10 + (decSrc[k] - '0');
							if (res > 0xFFFFFFFFull)             // больше, чем вмещает даже uns integer
								throw ERROR_THROW_IN(206, line, col);
						}
						IntLitEntry.Numsyst = IT::DEC;
						IntLitEntry.value.vint = res;
					}

					IT::Add(it, IntLitEntry);
					int idx = it.size - 1;

					LT::Entry entry;
					entry.lexema = LEX_LITERAL;
					entry.sn = line;
					entry.idxTI = idx;

					LT::Add(lt, entry);
					continue;
				}
				else
					throw ERROR_THROW_IN(208, line, col);
			}

			if (in.text[i] == '\'') {
				char symLit[4] = { 0 };
				if (i + 2 >= in.size)
					throw ERROR_THROW_IN(127, line, col);
				symLit[0] = in.text[i];
				symLit[1] = in.text[i + 1];
				symLit[2] = in.text[i + 2];
				symLit[3] = '\0';

				if (!check(symLit, typeSymbLiteral))
					throw ERROR_THROW_IN(127, line, col);

				IT::Entry e;
				e.idxfirstLE = lt.size;
				memset(e.id, 0, ID_MAXSIZE);
				e.iddatatype = IT::CH;
				e.idtype = IT::L;
				e.value.vint = (unsigned char)symLit[1];
				IT::Add(it, e);

				LT::Entry entry;
				entry.lexema = LEX_LITERAL;
				entry.sn = line;
				entry.idxTI = it.size - 1;
				LT::Add(lt, entry);

				i += 3; col += 3;
				continue;
			}

			if (in.text[i] == '\"') {
				char stringLit[TI_STR_MAXSIZE + 3]; 
				int len = 0;
				stringLit[len++] = in.text[i++];    
				col++;
				bool closed = false;

				while (i < in.size) {
					if (in.text[i] == '|') 
						break;                       
					if (len >= TI_STR_MAXSIZE + 2)
						throw ERROR_THROW_IN(122, line, col);            
					char c = in.text[i++];
					stringLit[len++] = c;
					col++;
					if (c == '\"') 
					{
						closed = true; 
						break;
					}
				}

				if (!closed) 
					throw ERROR_THROW_IN(121, line, col);
				stringLit[len] = '\0';

				if (check(stringLit, typeStringLiteral))
				{

					IT::Entry StrEntr;
					StrEntr.idxfirstLE = lt.size;

					StrEntr.iddatatype = IT::STR;
					StrEntr.idtype = IT::L;
					StrEntr.value.vstr.len = len;
					strcpy_s(StrEntr.value.vstr.str, stringLit);

					IT::Add(it, StrEntr);
					int idx = it.size - 1;

					LT::Entry entry;
					entry.lexema = LEX_LITERAL;
					entry.sn = line;
					entry.idxTI = idx;

					LT::Add(lt, entry);
					continue;
				}
				throw ERROR_THROW_IN(209, line, col);
			}

			char code[3];
			code[0] = in.text[i];
			
			if (code[0] == '^' && in.text[i + 1] == '^')
			{
				code[1] = '^';
				code[2] = '\0';
			}
			else if (code[0] == '>' && in.text[i + 1] == '=')
			{
				code[1] = '=';
				code[2] = '\0';
			}
			else if (code[0] == '<' && in.text[i + 1] == '=')
			{
				code[1] = '=';
				code[2] = '\0';
			}
			else if (code[0] == '=' && in.text[i + 1] == '=')
			{
				code[1] = '=';
				code[2] = '\0';
			}
			else if (code[0] == '!' && in.text[i + 1] == '=')
			{
				code[1] = '=';
				code[2] = '\0';
			}
			else
				code[1] = '\0';

			if (check(code, typeSemicolon)) {
				LT::Entry entr = { LEX_SEMICOLON , line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeComma)) {
				LT::Entry entr = { LEX_COMMA , line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeDot)) {
				LT::Entry entr = { LEX_DOT, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeLeftBrace)) {
				LT::Entry entr = { LEX_LEFTBRACE, line };
				LT::Add(lt, entr);
				bracedepth++;
				i++;
				continue;
			}
			if (check(code, typeRightBrace)) {
				LT::Entry entr = { LEX_BRACELET, line };
				LT::Add(lt, entr);
				if (bracedepth > 0) bracedepth--;
				if (bracedepth == 0) {
					currentFunction[0] = '\0';
					currentStruct[0] = '\0';
				}
				i++;

				continue;
			}
			if (check(code, typeLeftThesis)) {
				LT::Entry entr = { LEX_LEFTHESIS, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeRightThesis)) {
				LT::Entry entr = { LEX_RIGHTHESIS, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typePlus)) {
				LT::Entry entr = { LEX_PLUS, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeMinus)) {
				if (lt.size > 0 && lt.table[lt.size - 1].lexema == LEX_MINUS)
					throw ERROR_THROW_IN(116, line, col);
				LT::Entry entr = { LEX_MINUS, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeMulti)) {
				LT::Entry entr = { LEX_STAR, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeDiv)) {
				LT::Entry entr = { LEX_DIRSLASH, line};
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeEquals)) {
				LT::Entry entr = { LEX_EQUALS, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeDegree)) {
				LT::Entry entr = { LEX_DEGREE, line };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeMore)) {
				LT::Entry entr = { LEX_MORE, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeLess)) {
				LT::Entry entr = { LEX_LESS, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeCondEq)) {
				LT::Entry entr = { LEX_CONDEQUAL, line };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeCondNotEq)) {
				LT::Entry entr = { LEX_NOTEQ, line };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeMoreEq)) {
				LT::Entry entr = { LEX_MOREOREQ, line };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeLessEq)) {
				LT::Entry entr = { LEX_LESSOREQ, line };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeBitAnd)) {
				LT::Entry entr = { LEX_AND, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeBitOr)) {
				LT::Entry entr = { LEX_OR, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeBitXor)) {
				LT::Entry entr = { LEX_XOR, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeBitNot)) {
				LT::Entry entr = { LEX_NOT, line };
				LT::Add(lt, entr);
				i++;
				continue;
			}

			// сюда дошли символ не подошёл ни под одно правило
			throw ERROR_THROW_IN(124, line, col);
		}
		return Lexer::LEX(lt, it);
	}
}
