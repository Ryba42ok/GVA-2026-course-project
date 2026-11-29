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
	FST::NODE(196,
		FST::RELATION('!', 1), FST::RELATION('@', 1), FST::RELATION('#', 1), FST::RELATION('$', 1), FST::RELATION('%', 1), FST::RELATION('^', 1),
		FST::RELATION('&', 1), FST::RELATION('*', 1), FST::RELATION('(', 1), FST::RELATION(')', 1), FST::RELATION('-', 1), FST::RELATION('_', 1),
		FST::RELATION('+', 1), FST::RELATION('=', 1), FST::RELATION('~', 1), FST::RELATION('`', 1), FST::RELATION('1', 1), FST::RELATION('2', 1),
		FST::RELATION('3', 1), FST::RELATION('4', 1), FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1),
		FST::RELATION('9', 1), FST::RELATION('0', 1), FST::RELATION('	', 1), FST::RELATION(' ', 1), FST::RELATION('q', 1), FST::RELATION('w', 1),
		FST::RELATION('e', 1), FST::RELATION('r', 1), FST::RELATION('t', 1), FST::RELATION('y', 1), FST::RELATION('u', 1), FST::RELATION('i', 1),
		FST::RELATION('o', 1), FST::RELATION('p', 1), FST::RELATION('{', 1), FST::RELATION('[', 1), FST::RELATION('}', 1), FST::RELATION(']', 1),
		FST::RELATION('\\', 1), FST::RELATION('|', 1), FST::RELATION('Q', 1), FST::RELATION('W', 1), FST::RELATION('R', 1), FST::RELATION('T', 1), FST::RELATION('Y', 1),
		FST::RELATION('U', 1), FST::RELATION('I', 1), FST::RELATION('O', 1), FST::RELATION('P', 1), FST::RELATION('a', 1), FST::RELATION('s', 1),
		FST::RELATION('d', 1), FST::RELATION('f', 1), FST::RELATION('g', 1), FST::RELATION('h', 1), FST::RELATION('j', 1), FST::RELATION('k', 1),
		FST::RELATION('l', 1), FST::RELATION(':', 1), FST::RELATION(';', 1), FST::RELATION('\'', 1), FST::RELATION('"', 1), FST::RELATION('A', 1),
		FST::RELATION('S', 1), FST::RELATION('D', 1), FST::RELATION('F', 1), FST::RELATION('G', 1), FST::RELATION('H', 1), FST::RELATION('J', 1),
		FST::RELATION('K', 1), FST::RELATION('L', 1), FST::RELATION('z', 1), FST::RELATION('x', 1), FST::RELATION('c', 1), FST::RELATION('v', 1),
		FST::RELATION('b', 1), FST::RELATION('n', 1), FST::RELATION('m', 1), FST::RELATION(',', 1), FST::RELATION('.', 1), FST::RELATION('/', 1),
		FST::RELATION('Z', 1), FST::RELATION('X', 1), FST::RELATION('C', 1), FST::RELATION('V', 1), FST::RELATION('B', 1), FST::RELATION('N', 1),
		FST::RELATION('M', 1), FST::RELATION('<', 1), FST::RELATION('>', 1), FST::RELATION('?', 1), FST::RELATION('¸', 1), FST::RELATION('¨', 1),

		FST::RELATION('!', 2), FST::RELATION('@', 2), FST::RELATION('#', 2), FST::RELATION('$', 2), FST::RELATION('%', 2), FST::RELATION('^', 2),
		FST::RELATION('&', 2), FST::RELATION('*', 2), FST::RELATION('(', 2), FST::RELATION(')', 2), FST::RELATION('-', 2), FST::RELATION('_', 2),
		FST::RELATION('+', 2), FST::RELATION('=', 2), FST::RELATION('~', 2), FST::RELATION('`', 2), FST::RELATION('1', 2), FST::RELATION('2', 2),
		FST::RELATION('3', 2), FST::RELATION('4', 2), FST::RELATION('5', 2), FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2),
		FST::RELATION('9', 2), FST::RELATION('0', 2), FST::RELATION('	', 2), FST::RELATION(' ', 2), FST::RELATION('q', 2), FST::RELATION('w', 2),
		FST::RELATION('e', 2), FST::RELATION('r', 2), FST::RELATION('t', 2), FST::RELATION('y', 2), FST::RELATION('u', 2), FST::RELATION('i', 2),
		FST::RELATION('o', 2), FST::RELATION('p', 2), FST::RELATION('{', 2), FST::RELATION('[', 2), FST::RELATION('}', 2), FST::RELATION(']', 2),
		FST::RELATION('\\', 2), FST::RELATION('|', 2), FST::RELATION('Q', 2), FST::RELATION('W', 2), FST::RELATION('R', 2), FST::RELATION('T', 2), FST::RELATION('Y', 2),
		FST::RELATION('U', 2), FST::RELATION('I', 2), FST::RELATION('O', 2), FST::RELATION('P', 2), FST::RELATION('a', 2), FST::RELATION('s', 2),
		FST::RELATION('d', 2), FST::RELATION('f', 2), FST::RELATION('g', 2), FST::RELATION('h', 2), FST::RELATION('j', 2), FST::RELATION('k', 2),
		FST::RELATION('l', 2), FST::RELATION(':', 2), FST::RELATION(';', 2), FST::RELATION('\'', 2), FST::RELATION('"', 2), FST::RELATION('A', 2),
		FST::RELATION('S', 2), FST::RELATION('D', 2), FST::RELATION('F', 2), FST::RELATION('G', 2), FST::RELATION('H', 2), FST::RELATION('J', 2),
		FST::RELATION('K', 2), FST::RELATION('L', 2), FST::RELATION('z', 2), FST::RELATION('x', 2), FST::RELATION('c', 2), FST::RELATION('v', 2),
		FST::RELATION('b', 2), FST::RELATION('n', 2), FST::RELATION('m', 2), FST::RELATION(',', 2), FST::RELATION('.', 2), FST::RELATION('/', 2),
		FST::RELATION('Z', 2), FST::RELATION('X', 2), FST::RELATION('C', 2), FST::RELATION('V', 2), FST::RELATION('B', 2), FST::RELATION('N', 2),
		FST::RELATION('M', 2), FST::RELATION('<', 2), FST::RELATION('>', 2), FST::RELATION('?', 2), FST::RELATION('¸', 2), FST::RELATION('¨', 2), FST::RELATION('\"', 3)

	),
	FST::NODE(1, FST::RELATION('\"', 3)),
	FST::NODE()
);


FST::FST typeNumbLiteral((char*)"", 7,

	// 0: старт
	FST::NODE(20,
		FST::RELATION('0', 3), FST::RELATION('0', 6), // '0' -> в 3 (0d/0o) или сразу в финал 6 (одиночный 0)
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

	// 1: десятичные цифры (обычное число или после 0d)
	FST::NODE(20,
		FST::RELATION('0', 1), FST::RELATION('0', 6),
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

	// 2: после '0d' — десятичные цифры
	FST::NODE(20,
		FST::RELATION('0', 1), FST::RELATION('0', 6),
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

	// 3: после ведущего '0' — ждём префикс 'd' или 'o'
	FST::NODE(2,
		FST::RELATION('d', 2),
		FST::RELATION('o', 4)
	),

	// 4: после '0o' — восьмеричные цифры 0..7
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

	// 5: продолжение восьмеричных цифр после '0o'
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

	// 6: финальное состояние (как узел 3 в typeStringLiteral)
	FST::NODE()
);

struct stFunc {
	const char* name;
	IT::IDDATATYPE datatype;
};
#define STLIBSIZE 7


stFunc standartLib[] = {
	{"log", IT::STR},
	{"logLine", IT::STR},
	{"date", IT::STR},
	{"time", IT::STR},
	{"swap", IT::INT},
	{"max", IT::INT},
	{"min", IT::INT}
};


bool check(char* str, FST::FST fst) {
	fst.string = str;
	return FST::execute(fst);
}

IT::IDDATATYPE getDataTypeFromWord(const char* word, LT::LexTable& lt) {
	if (strcmp(word, "integer") == 0 && LT::GetEntry(lt, lt.size - 2).lexema == LEX_UNS)
		return IT::UNSINT;
	if (strcmp(word, "integer") == 0)
		return IT::INT;
	if (strcmp(word, "string") == 0)
		return IT::STR;
	return IT::INT;
}

namespace Lexer {

	using namespace std;

	LEX& analyse(In::IN& in, LT::LexTable& lt, IT::IdTable& it) {

		for (int s = 0; s < STLIBSIZE; s++)
		{
			if (IT::IsId(it, (char*)standartLib[s].name) == (int)TI_NULLIDX)
			{
				IT::Entry libEntry;
				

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
					libEntry.value.vstr[0].len = 0;
					libEntry.value.vstr[0].str[0] = TI_STR_DEFAULT;
				}
				IT::Add(it, libEntry);
			}
		}

		char currentFunction[ID_MAXSIZE] = { 0 };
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
				char buf[32];
				int len = 0;
				while ((in.size > i && (('a' <= in.text[i] && in.text[i] <= 'z') || 'A' <= in.text[i] && in.text[i] <= 'Z')) || ('0' <= in.text[i] && in.text[i] <= '9')) {
					col++;
					buf[len++] = in.text[i++];
				}
				buf[len] = '\0';


				if (check(buf, typeString)) {
					LT::Entry entr = { LEX_TYPE, line, col };
					strcpy_s(lastTypeWord, buf);
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeUns)) {
					LT::Entry entr = { LEX_UNS, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeInteger)) {
					LT::Entry entr = { LEX_TYPE, line, col };
					strcpy_s(lastTypeWord, buf);
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeFunction)) {
					LT::Entry entr = { LEX_FUNC, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeDeclare)) {
					LT::Entry entr = { LEX_DECLARE, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeRepeat)) {
					LT::Entry entr = { LEX_REPEAT, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeTimes)) {
					LT::Entry entr = { LEX_TIMES, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeBack)) {
					LT::Entry entr = { LEX_RETURN, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeCycle)) {
					LT::Entry entr = { LEX_CYCLE, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeIf)) {
					LT::Entry entr = { LEX_IF, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeElse)) {
					LT::Entry entr = { LEX_OTHERWISE, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeAnd)) {
					LT::Entry entr = { LEX_CAND, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeOr)) {
					LT::Entry entr = { LEX_COR, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeNot)) {
					LT::Entry entr = { LEX_CNOT, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				if (check(buf, typeUntil)) {
					LT::Entry entr = { LEX_UNTIL, line, col };
					LT::Add(lt, entr);
					//i++;
					continue;
				}
				
				if (check(buf, typeBase)) {
					strcpy_s(currentFunction, "\0");
					LT::Entry entr = { LEX_BASE, line, col };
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
						throw ERROR_THROW_IN(113, line, col);
					int idLen = (len > ID_MAXSIZE) ? ID_MAXSIZE : len;
					char id[ID_MAXSIZE] = { 0 };
					strcpy_s(id, buf);

					auto prevLex = [&](int offsetFromEnd) -> char {
						return LT::GetEntry(lt, lt.size - offsetFromEnd).lexema;
					};

					bool isFuncDecl = (lt.size >= 2 && prevLex(2) == LEX_FUNC &&  prevLex(1) == LEX_TYPE) || (lt.size >= 3 && prevLex(3) == LEX_FUNC && prevLex(2) == LEX_UNS && prevLex(1) == LEX_TYPE);

					
					bool isParamDecl = (prevLex(1) == LEX_TYPE && (prevLex(2) == LEX_LEFTHESIS || prevLex(2) == LEX_COMMA));

					bool isVarDecl = ((lt.size >= 2 && prevLex(2) == LEX_DECLARE && (prevLex(1) == LEX_TYPE)) || (lt.size >= 3 && prevLex(3) == LEX_DECLARE && prevLex(2) == LEX_UNS && (prevLex(1) == LEX_TYPE)));

					bool isDecl = isFuncDecl || isParamDecl || isVarDecl;
					int nextIdx = i;
					while (nextIdx < in.size && in.text[nextIdx] == ' ') {
						nextIdx++;
					}
					bool hasCallParen = (!isFuncDecl && nextIdx < in.size && in.text[nextIdx] == '(');


					char fullId[ID_MAXSIZE] = { 0 };
					if (isFuncDecl || currentFunction[0] == '\0' || strlen(currentFunction) + strlen(id) >= ID_MAXSIZE)
						strcpy_s(fullId, id);                    // функции и глобальное — без префикса
					else {
						strcpy_s(fullId, currentFunction);       // параметры и локальные — с префиксом
						strcat_s(fullId, id);
					}

					int index = IT::IsId(it, fullId);
					


					if (index == (int)TI_NULLIDX && !isDecl && strcmp(fullId, id) != 0) {
						index = IT::IsId(it, id);
						if (index != (int)TI_NULLIDX)
							strcpy_s(fullId, id);
					}

					if (index == (int)TI_NULLIDX) {
						IT::Entry entr;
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
								entr.value.vstr->str[0] = TI_STR_DEFAULT;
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
								entr.value.vstr->str[0] = TI_STR_DEFAULT;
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
							entr.idtype = IT::V;
							switch (dt)
							{
							case IT::INT: {
								entr.value.vint = TI_INT_DEFAULT;
								break;
							}
							case IT::STR: {
								entr.value.vstr->str[0] = TI_STR_DEFAULT;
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
						cout << "id=" << fullId
							<< " isVarDecl=" << isVarDecl
							<< " prev1=" << (lt.size >= 1 ? LT::GetEntry(lt, lt.size - 1).lexema : '?')
							<< " prev2=" << (lt.size >= 2 ? LT::GetEntry(lt, lt.size - 2).lexema : '?')
							<< " LEX_STRING=" << (char)LEX_TYPE
							<< " LEX_INTEGER=" << (char)LEX_TYPE << endl;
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
				int dPos = 0;
				char digits[64] = { 0 };
				int len = 0;
				while (in.size > i && len < 31 && (('0' <= in.text[i] && in.text[i] <= '9') || in.text[i] == 'd' || in.text[i] == 'o')) {
					if (in.text[i] == 'o') {
						isOct = true;
						isDec = false;
					}
					else if (in.text[i] == 'd') {
						dPos = len;
					}
					col++;
					digits[len++] = in.text[i++];
				}
				digits[len] = '\0';

				if (check(digits, typeNumbLiteral)) {
					IT::Entry IntLitEntry;
					IntLitEntry.idxfirstLE = lt.size;
					memset(IntLitEntry.id, 0, ID_MAXSIZE);
					IntLitEntry.iddatatype = IT::INT;
					IntLitEntry.idtype = IT::L;

					if (isOct)
					{
						IntLitEntry.Numsyst = IT::OCT;
						char str[64];
						int k = 2;
						while (digits[k] != '\0')
						{
							str[k - 2] = digits[k];
							k++;
						}
						str[k] = '\0';
						long long conv = atoll(str);
						
						long long result = 0;
						long long base = 1;

						while (conv > 0) {
							int digit = conv % 10;
							result += digit * base;
							base *= 8;
							conv /= 10;
						}
						if (result > INT_MAX || result < INT_MIN) { //больше чем integer
							throw ERROR_THROW_IN(206, line, col);
						}
						IntLitEntry.value.vint = result;
					}
					else if (isDec)
					{
						long long res = atoll(digits);
						if (dPos != 0)
						{
							char str[64];
							int k = 2;
							while (digits[k] != '\0')
							{
								str[k - 2] = digits[k];
								k++;
							}
							str[k] = '\0';
							res = atoll(str);
						}
						
						if (res > INT_MAX || res < INT_MIN) { //больше чем integer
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
					throw ERROR_THROW(126, line, col)
			}

			if (in.text[i] == '\"') {


				char stringLit[TI_STR_MAXSIZE - 1];
				int len = 0;
				stringLit[len++] = in.text[i];
				i++;
				bool closed = false;

				while (i < in.size) {
					if (in.text[i] == '\"') {
						stringLit[len++] = in.text[i++];
						closed = true;
						break;
					}
					if (in.text[i] == '\n')
						break;
					if (len < TI_STR_MAXSIZE - 1) {
						stringLit[len++] = in.text[i++];
					}
					else {
						throw ERROR_THROW(117);
					}

				}

				if (!closed) throw ERROR_THROW_IN(121, line, col);
				if (len > TI_STR_MAXSIZE - 1)throw ERROR_THROW_IN(122, line, col);

				stringLit[len] = '\0';

				if (check(stringLit, typeStringLiteral))
				{

					IT::Entry StrEntr;
					StrEntr.idxfirstLE = lt.size;

					StrEntr.iddatatype = IT::STR;
					StrEntr.idtype = IT::L;
					StrEntr.value.vstr->len = len;
					strcpy_s(StrEntr.value.vstr->str, stringLit);

					IT::Add(it, StrEntr);
					int idx = it.size - 1;

					LT::Entry entry;
					entry.lexema = LEX_LITERAL;
					entry.sn = line;
					entry.idxTI = idx;

					LT::Add(lt, entry);
					continue;
				}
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
			if (check(code, typeLeftBrace)) {
				LT::Entry entr = { LEX_LEFTBRACE, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeRightBrace)) {
				LT::Entry entr = { LEX_BRACELET, line, col };
				LT::Add(lt, entr);
				currentFunction[0] = '\0';
				i++;

				continue;
			}
			if (check(code, typeLeftThesis)) {
				LT::Entry entr = { LEX_LEFTHESIS, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeRightThesis)) {
				LT::Entry entr = { LEX_RIGHTHESIS, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typePlus)) {
				LT::Entry entr = { LEX_PLUS, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeMinus)) {
				LT::Entry entr = { LEX_MINUS, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeMulti)) {
				LT::Entry entr = { LEX_STAR, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeDiv)) {
				LT::Entry entr = { LEX_DIRSLASH, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeEquals)) {
				LT::Entry entr = { LEX_EQUALS, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeDegree)) {
				LT::Entry entr = { LEX_DEGREE, line, col };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeMore)) {
				LT::Entry entr = { LEX_MORE, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeLess)) {
				LT::Entry entr = { LEX_LESS, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeCondEq)) {
				LT::Entry entr = { LEX_CONDEQUAL, line, col };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeCondNotEq)) {
				LT::Entry entr = { LEX_NOTEQ, line, col };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeMoreEq)) {
				LT::Entry entr = { LEX_MOREOREQ, line, col };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeLessEq)) {
				LT::Entry entr = { LEX_LESSOREQ, line, col };
				LT::Add(lt, entr);
				i++; i++;
				continue;
			}
			if (check(code, typeBitAnd)) {
				LT::Entry entr = { LEX_AND, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeBitOr)) {
				LT::Entry entr = { LEX_OR, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeBitXor)) {
				LT::Entry entr = { LEX_XOR, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}
			if (check(code, typeBitNot)) {
				LT::Entry entr = { LEX_NOT, line, col };
				LT::Add(lt, entr);
				i++;
				continue;
			}

			// сюда дошли символ не подошёл ни под одно правило
			throw ERROR_THROW_IN(124, line, col);
		}
		Lexer::LEX result;
		result.it = it;
		result.lt = lt;
		return result;
	}
}