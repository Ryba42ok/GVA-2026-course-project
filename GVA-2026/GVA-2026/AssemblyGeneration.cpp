#include "stdafx.h"
#include "AssemblyGeneration.h"
#include <sstream>
#include <vector>
#include <string>
#include <cstring>
#include <fstream>
#include <iostream>

namespace Generation {
	std::ofstream* stream = nullptr;

	namespace {
		const char* RUNTIME_LIB = "StandartLib.lib";
		const bool  UNTIL_MEANS_WHILE = false;      

		enum class DT { INT, UNS, STR };

		Lexer::LEX* L = nullptr;

		int  lexSize() { return L->lt.size; }
		char lx(int i) { return (i >= 0 && i < lexSize()) ? L->lt.table[i].lexema : '\0'; }
		int  tiIdx(int i) { return L->lt.table[i].idxTI; }
		// ПРЕДПОЛОЖЕНИЕ: число аргументов вызова '@N' лежит в idxTI лексемы '@'
		int  callArgs(int i) { return L->lt.table[i].idxTI; }

		int  idCount() { return L->it.size; }
		IT::Entry& ent(int ti) { return L->it.table[ti]; }

		bool isVar(const IT::Entry& e) { return e.idtype == IT::IDTYPE::V; }
		bool isParam(const IT::Entry& e) { return e.idtype == IT::IDTYPE::P; }
		bool isLit(const IT::Entry& e) { return e.idtype == IT::IDTYPE::L; }
		bool isFunc(const IT::Entry& e) { return e.idtype == IT::IDTYPE::F; }
		bool isStd(const IT::Entry& e) { return e.idtype == IT::IDTYPE::STDL; }

		DT dtype(const IT::Entry& e) {
			switch (e.iddatatype) {
			case IT::IDDATATYPE::STR: return DT::STR;
			case IT::IDDATATYPE::UNSINT: return DT::UNS;
			default:                  return DT::INT;
			}
		}
		std::string idStr(const IT::Entry& e) { return std::string(e.id); }
		long long   numVal(const IT::Entry& e) {
			return dtype(e) == DT::UNS ? (long long)(unsigned int)e.value.vint : (long long)e.value.vint;
		}
		std::string strVal(const IT::Entry& e) { return std::string(e.value.vstr->str); }
		// ====================================================================

		// ---------- имена в ассемблере (префиксы спасают от name/mask/basic и т.п.) ----------
		std::string asmName(int ti) {
			const IT::Entry& e = ent(ti);
			if (isParam(e)) return "p_" + idStr(e);
			return "v_" + idStr(e);
		}
		std::string asmFunc(int ti) { return "f_" + idStr(ent(ti)); }
		std::string litName(int ti) { return "_lit" + std::to_string(ti); }

		// ---------- вывод ----------
		std::ostringstream code, ginit;
		std::ostringstream* O = nullptr;
		std::vector<std::string> extraData;
		int labelId = 0;
		int nextId() { return ++labelId; }

		void emit(const std::string& s) {
			std::istringstream in(s);
			std::string line;
			while (std::getline(in, line)) {
				if (!line.empty() && line.back() == ':') *O << line << '\n';
				else *O << '\t' << line << '\n';
			}
		}

		// ---------- рантайм ----------
		struct RtFunc { const char* name; int params; };
		const RtFunc RT[] = {
			{"rt_logInt", 1}, {"rt_logUns", 1}, {"rt_logStr", 1},
			{"rt_logLineInt", 1}, {"rt_logLineUns", 1}, {"rt_logLineStr", 1},
			{"rt_tell", 1}, {"rt_date", 0}, {"rt_time", 0},
			{"rt_swap", 2},                       // принимает АДРЕСА двух dword
			{"rt_maxInt", 2}, {"rt_maxUns", 2}, {"rt_minInt", 2}, {"rt_minUns", 2},
			{"rt_concat", 2},                     // (a, b) -> новая строка в eax
			{"rt_strcmp", 2}                      // (a, b) -> eax <0, 0, >0
		};

		std::string stdTarget(const std::string& name, DT first) {
			std::string sfx = first == DT::STR ? "Str" : first == DT::UNS ? "Uns" : "Int";
			if (name == "log")     return "rt_log" + sfx;
			if (name == "logLine") return "rt_logLine" + sfx;
			if (name == "max")     return "rt_max" + sfx;
			if (name == "min")     return "rt_min" + sfx;
			if (name == "swap")    return "rt_swap";
			return "rt_" + name;   // tell, date, time
		}

		// ====================================================================
		//  Токены выражения (общий вид для готовой ПОЛИЗ и для инфиксных выражений)
		// ====================================================================
		struct Tok { char lex; int ti; int n; };

		std::vector<Tok> readRPN(int a, int b) {
			std::vector<Tok> v;
			for (int k = a; k < b; k++)
				v.push_back({ lx(k), tiIdx(k), lx(k) == '@' ? callArgs(k) : 0 });
			return v;
		}

		// инфикс -> ПОЛИЗ в том же формате, что и у лексера: f a b @N, унарный минус 's'
		struct InfixParser {
			int pos, end;
			std::vector<Tok> out;
			InfixParser(int a, int b) : pos(a), end(b) {}

			char cur() { return pos < end ? lx(pos) : '\0'; }

			static int prec(char c) {
				switch (c) {
				case 'k': return 1;                       // or
				case 'j': return 2;                       // and
				case 'o': return 3;                       // |
				case '^': return 4;                       // xor
				case '&': return 5;                       // &
				case '>': case '<': case 'q': case '!': case '#': case 'm': return 6;
				case '+': case '-': return 7;
				case '*': case '/': return 8;
				case 'p': return 9;                       // степень (правоассоциативна)
				}
				return 0;
			}

			void parseExpr(int minPrec) {
				parseUnary();
				for (;;) {
					char op = cur();
					int p = prec(op);
					if (p == 0 || p < minPrec) break;
					pos++;
					parseExpr(op == 'p' ? p : p + 1);
					out.push_back({ op, 0, 0 });
				}
			}
			void parseUnary() {
				char c = cur();
				if (c == '-' || c == 's') { pos++; parseUnary(); out.push_back({ 's', 0, 0 }); }
				else if (c == '~' || c == 'y') { pos++; parseUnary(); out.push_back({ c, 0, 0 }); }
				else parsePrimary();
			}
			void parsePrimary() {
				char c = cur();
				if (c == '(') {
					pos++; parseExpr(1);
					if (cur() == ')') pos++;
				}
				else if (c == 'l') { out.push_back({ 'l', tiIdx(pos), 0 }); pos++; }
				else if (c == 'i') {
					if (lx(pos + 1) == '(' && pos + 1 < end) {      // вызов f(a, b, ...)
						int fti = tiIdx(pos);
						pos += 2;
						out.push_back({ 'i', fti, 0 });
						int n = 0;
						if (cur() != ')') {
							for (;;) {
								parseExpr(1); n++;
								if (cur() == ',') { pos++; continue; }
								break;
							}
						}
						if (cur() == ')') pos++;
						out.push_back({ '@', 0, n });
					}
					else { out.push_back({ 'i', tiIdx(pos), 0 }); pos++; }
				}
				else if (pos < end) pos++;                         // неизвестная лексема - пропускаем
			}
		};

		std::vector<Tok> infixToRPN(int a, int b) {
			InfixParser p(a, b);
			p.parseExpr(1);
			return p.out;
		}

		const char* setcc(char op, bool uns) {
			switch (op) {
			case '>': return uns ? "seta" : "setg";
			case '<': return uns ? "setb" : "setl";
			case '#': return uns ? "setae" : "setge";    // >=
			case 'm': return uns ? "setbe" : "setle";    // <=
			case 'q': return "sete";                     // ==
			case '!': return "setne";                    // !=
			}
			return nullptr;
		}
		
		
		
		DT genRPN(const std::vector<Tok>& rpn) {
			std::vector<DT> ts;      // типы значений в стеке
			std::vector<std::pair<int, size_t>> fs;   // (индекс функции, глубина стека типов в момент её появления)

			for (const Tok& t : rpn) {
				switch (t.lex) {
				case 'l': {
					const IT::Entry& e = ent(t.ti);
					DT d = dtype(e);
					if (d == DT::STR) emit("push offset " + litName(t.ti));
					else emit("push " + std::to_string(numVal(e)));
					ts.push_back(d);
					break;
				}
				case 'i': {
					const IT::Entry& e = ent(t.ti);
					if (isFunc(e) || isStd(e)) { fs.push_back({ t.ti, ts.size() }); break; }
					emit("push " + asmName(t.ti));
					ts.push_back(dtype(e));
					break;
				}
				case '@': {
					if (fs.empty()) break;
					int fti = fs.back().first;
					size_t base = fs.back().second;
					fs.pop_back();
					int n = (ts.size() > base) ? (int)(ts.size() - base) : 0;   // число аргументов
					const IT::Entry& f = ent(fti);
					DT resType = dtype(f);
					if (isStd(f)) {
						DT first = n > 0 ? ts[ts.size() - n] : DT::INT;
						std::string nm = idStr(f);
						emit("call " + stdTarget(nm, first));
						if ((nm == "max" || nm == "min") && n > 0) resType = first;
					}
					else emit("call " + asmFunc(fti));      // stdcall: аргументы снимает вызываемая функция
					ts.resize(ts.size() - n);
					emit("push eax");
					ts.push_back(resType);
					break;
				}
				case 's':
					if (!ts.empty()) { emit("pop eax\nneg eax\npush eax"); ts.back() = DT::INT; }
					break;
				case '~':
					if (!ts.empty()) emit("pop eax\nnot eax\npush eax");
					break;
				case 'y':
					if (!ts.empty()) { emit("pop eax\ntest eax, eax\nsetz al\nmovzx eax, al\npush eax"); ts.back() = DT::INT; }
					break;
				default: {
					if (!t.lex || !strchr("+-*/pjk&o^><#mq!", t.lex)) break;
					if (ts.size() < 2) break;
					DT b = ts.back(); ts.pop_back();
					DT a = ts.back(); ts.pop_back();
					bool uns = (a == DT::UNS || b == DT::UNS);
					DT res = uns ? DT::UNS : DT::INT;
					emit("pop ebx\npop eax");                // ebx = правый, eax = левый

					if (const char* cc = setcc(t.lex, uns)) {
						if (a == DT::STR && b == DT::STR) {
							emit("push ebx\npush eax\ncall rt_strcmp\ncmp eax, 0");
							cc = setcc(t.lex, false);         // знаковое сравнение результата strcmp
						}
						else emit("cmp eax, ebx");
						emit(std::string(cc) + " al\nmovzx eax, al\npush eax");
						res = DT::INT;
					}
					else switch (t.lex) {
					case '+':
						if (a == DT::STR || b == DT::STR) {
							emit("push ebx\npush eax\ncall rt_concat\npush eax");
							res = DT::STR;
						}
						else emit("add eax, ebx\npush eax");
						break;
					case '-': emit("sub eax, ebx\npush eax"); break;
					case '*': emit("imul eax, ebx\npush eax"); break;
					case '/':
						if (uns) emit("xor edx, edx\ndiv ebx\npush eax");
						else     emit("cdq\nidiv ebx\npush eax");
						break;
					case 'p': {                                // eax ^ ebx
						int id = nextId();
						std::string s = std::to_string(id);
						emit("mov ecx, ebx\nmov ebx, eax\nmov eax, 1");
						emit("pw_" + s + ":");
						emit(std::string("cmp ecx, 0\n") + (b == DT::UNS ? "jbe" : "jle") + " pwe_" + s);
						emit("imul eax, ebx\ndec ecx\njmp pw_" + s);
						emit("pwe_" + s + ":");
						emit("push eax");
						break;
					}
					case '&': emit("and eax, ebx\npush eax"); break;
					case 'o': emit("or eax, ebx\npush eax"); break;
					case '^': emit("xor eax, ebx\npush eax"); break;
					case 'j':
						emit("test eax, eax\nsetnz al\ntest ebx, ebx\nsetnz bl\nand al, bl\nmovzx eax, al\npush eax");
						res = DT::INT; break;
					case 'k':
						emit("test eax, eax\nsetnz al\ntest ebx, ebx\nsetnz bl\nor al, bl\nmovzx eax, al\npush eax");
						res = DT::INT; break;
					}
					ts.push_back(res);
					break;
				}
				}
			}
			return ts.empty() ? DT::INT : ts.back();
		}

		void genAssign(int targetTi, const std::vector<Tok>& rpn) {
			genRPN(rpn);
			emit("pop eax\nmov " + asmName(targetTi) + ", eax");
		}
	
	
	
		struct Block {
			char kind;            // F функция, M main, I if, E else, W until, C cycle, R repeat
			int  id;
			std::string name;     // для F/M - имя PROC
			std::string step;     // для C - код шага
		};
		std::vector<Block> blocks;

		int findChar(int from, char c) {
			int k = from;
			while (k < lexSize() && lx(k) != c) k++;
			return k;
		}

		// f [u] t (i|b) ( [[u] t i , ...] ) {      -> возвращает индекс '{'
		int genFuncHeader(int i) {
			int j = i + 1;
			if (lx(j) == 'u') j++;
			if (lx(j) == 't') j++;
			bool isMain = (lx(j) == 'b');
			int fti = isMain ? -1 : tiIdx(j);
			j++;                                              // имя
			std::vector<int> params;
			for (j++; j < lexSize() && lx(j) != ')'; j++)
				if (lx(j) == 'i') params.push_back(tiIdx(j));
			j++;                                              // ')'
			j = findChar(j, '{');

			if (isMain) {
				emit("; ======== main ========\nmain PROC C USES ebx\n; @@GLOBAL_INIT@@");
				blocks.push_back({ 'M', 0, "main", "" });
			}
			else {
				std::string name = asmFunc(fti);
				std::string h = "; ======== " + idStr(ent(fti)) + " ========\n" + name + " PROC USES ebx";
				// аргументы кладутся слева направо, поэтому в PROC перечисляем в обратном порядке
				for (int k = (int)params.size() - 1; k >= 0; k--)
					h += std::string(h.find(',') == std::string::npos ? ", " : ", ") + asmName(params[k]) + ":DWORD";
				emit(h);
				blocks.push_back({ 'F', 0, name, "" });
			}
			return j;
		}

		// d [u] t i [= выражение] ;
		int genDeclaration(int i) {
			int j = i + 1;
			while (lx(j) == 'u' || lx(j) == 't') j++;
			int target = tiIdx(j);
			j++;
			int end = findChar(j, ';');
			if (lx(j) == '=') genAssign(target, readRPN(j + 1, end));
			return end;
		}

		int genAssignStmt(int i) {
			int end = findChar(i, ';');
			genAssign(tiIdx(i), readRPN(i + 2, end));
			return end;
		}

		// f(...);  - инфиксный вызов-оператор
		int genCallStmt(int i) {
			int end = findChar(i, ';');
			const IT::Entry& f = ent(tiIdx(i));
			if (isStd(f) && idStr(f) == "swap") {              // swap меняет переменные -> нужны адреса
				for (int k = i + 2; k < end; k++)
					if (lx(k) == 'i') emit("push offset " + asmName(tiIdx(k)));
				emit("call rt_swap");
			}
			else {
				genRPN(infixToRPN(i, end));
				emit("pop eax");                               // результат вызова-оператора не нужен
			}
			return end;
		}

		int genReturn(int i) {
			int end = findChar(i, ';');
			if (end == i + 1) emit("xor eax, eax");
			else { genRPN(infixToRPN(i + 1, end)); emit("pop eax"); }
			emit("ret");
			return end;
		}

		// ? cond {
		int genIf(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			genRPN(readRPN(i + 1, b));
			emit("pop eax\ntest eax, eax\njz else_" + std::to_string(id));
			blocks.push_back({ 'I', id, "", "" });
			return b;
		}

		// w cond {
		int genWhile(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			std::string s = std::to_string(id);
			emit("while_" + s + ":");
			genRPN(readRPN(i + 1, b));
			emit(std::string("pop eax\ntest eax, eax\n") + (UNTIL_MEANS_WHILE ? "jz" : "jnz") + " endwhile_" + s);
			blocks.push_back({ 'W', id, "", "" });
			return b;
		}

		// c <init-id> <условие ПОЛИЗ> <шаг: id выражение ПОЛИЗ> {
		// Граница условия/шага: условие заканчивается ПОСЛЕДНИМ логическим оператором.
		int genCycle(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			std::string s = std::to_string(id);
			int a = i + 1;                                    // переменная-счётчик (init)
			int lastLogic = -1;
			for (int k = a + 1; k < b; k++)
				if (lx(k) && strchr("><q!#mjky", lx(k))) lastLogic = k;

			emit("cycle_" + s + ":");
			if (lastLogic >= 0) {
				genRPN(readRPN(a + 1, lastLogic + 1));
				emit("pop eax\ntest eax, eax\njz endcycle_" + s);
			}
			Block blk{ 'C', id, "", "" };
			int stepStart = lastLogic + 1;
			if (lastLogic >= 0 && stepStart < b && lx(stepStart) == 'i') {
				std::ostringstream tmp;
				std::ostringstream* saved = O;
				O = &tmp;
				genAssign(tiIdx(stepStart), readRPN(stepStart + 1, b));
				O = saved;
				blk.step = tmp.str();
			}
			blocks.push_back(blk);
			return b;
		}

		// g <кол-во> t {
		int genRepeat(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			std::string s = std::to_string(id);
			int to = (lx(b - 1) == 't') ? b - 1 : b;
			std::string cnt = "repcnt_" + s;
			extraData.push_back(cnt + " dword 0");
			DT d = genRPN(readRPN(i + 1, to));
			emit("pop eax\nmov " + cnt + ", eax");
			emit("rep_" + s + ":");
			emit("cmp " + cnt + ", 0\n" + (d == DT::UNS ? "jbe" : "jle") + " endrep_" + s);
			blocks.push_back({ 'R', id, "", "" });
			return b;
		}

		// '}'  -> возвращает индекс последней обработанной лексемы
		int genClose(int i) {
			if (blocks.empty()) return i;
			Block b = blocks.back();
			blocks.pop_back();
			std::string s = std::to_string(b.id);
			switch (b.kind) {
			case 'I':
				if (lx(i + 1) == 'e') {                       // } e {
					emit("jmp endif_" + s + "\nelse_" + s + ":");
					blocks.push_back({ 'E', b.id, "", "" });
					return i + 2;                              // пропускаем 'e' и '{'
				}
				emit("else_" + s + ":");
				break;
			case 'E':
				emit("endif_" + s + ":");
				break;
			case 'W':
				emit("jmp while_" + s + "\nendwhile_" + s + ":");
				break;
			case 'C':
				*O << b.step;
				emit("jmp cycle_" + s + "\nendcycle_" + s + ":");
				break;
			case 'R':
				emit("dec repcnt_" + s + "\njmp rep_" + s + "\nendrep_" + s + ":");
				break;
			case 'F':
				emit("xor eax, eax\nret\n" + b.name + " ENDP\n");
				break;
			case 'M':
				emit("xor eax, eax\nret\nmain ENDP\n");
				break;
			}
			return i;
		}

		void replaceMarker(std::string& text, const std::string& marker, const std::string& with) {
			size_t p = text.find(marker);
			if (p != std::string::npos) text.replace(p, marker.size(), with);
		}

	} // anonymous namespace

	// ========================================================================
	void generateAssembly(Lexer::LEX lex) {
		stream = new std::ofstream();
		stream->open("../asm/assembly.asm");
		if (!stream->is_open()) {
			delete stream;
			stream = nullptr;
			std::cout << "ошибка открытия asm (отладочная)\n";
			return;
		}

		L = &lex;
		code.str(""); code.clear();
		ginit.str(""); ginit.clear();
		extraData.clear();
		blocks.clear();
		labelId = 0;

		for (int i = 0; i < lexSize(); i++) {
			O = blocks.empty() ? &ginit : &code;      // глобальные инициализации уйдут в начало main
			switch (lx(i)) {
			case 'f': O = &code; i = genFuncHeader(i); break;
			case 'd': i = genDeclaration(i); break;
			case 'i':
				if (lx(i + 1) == '=') i = genAssignStmt(i);
				else if (lx(i + 1) == '(') i = genCallStmt(i);
				break;
			case 'r': i = genReturn(i); break;
			case '?': i = genIf(i); break;
			case 'w': i = genWhile(i); break;
			case 'c': i = genCycle(i); break;
			case 'g': i = genRepeat(i); break;
			case '}': i = genClose(i); break;
			default: break;
			}
		}

		// ---------- .const / .data ----------
		std::ostringstream consts, datas;
		for (int ti = 0; ti < idCount(); ti++) {
			const IT::Entry& e = ent(ti);
			if (isLit(e) && dtype(e) == DT::STR) {
				std::string v = strVal(e);
				if (v.size() < 2 || v.front() != '"' || v.back() != '"') v = "\"" + v + "\"";
				if (v == "\"\"") consts << "\t" << litName(ti) << " byte 0\n";
				else             consts << "\t" << litName(ti) << " byte " << v << ", 0\n";
			}
			else if (isVar(e)) {
				if (dtype(e) == DT::STR) datas << "\t" << asmName(ti) << " dword offset _empty\n";
				else                     datas << "\t" << asmName(ti) << " dword 0\n";
			}
		}
		for (auto& d : extraData) datas << "\t" << d << "\n";

		// ---------- сборка файла ----------
		std::string body = code.str();
		replaceMarker(body, "\t; @@GLOBAL_INIT@@\n", ginit.str());

		std::ostringstream out;
		out << ".586\n.model flat, stdcall\n";
		out << "includelib kernel32.lib\nincludelib " << RUNTIME_LIB << "\n\n";
		out << "ExitProcess PROTO, dwExitCode:DWORD\n";
		for (const RtFunc& r : RT) {
			out << r.name << " PROTO";
			for (int k = 0; k < r.params; k++) out << (k ? ", :DWORD" : " :DWORD");
			out << "\n";
		}
		out << "\n.stack 4096\n\n.const\n\t_empty byte 0\n" << consts.str();
		out << "\n.data\n" << datas.str();
		out << "\n.code\n" << body << "\nend\n";

		*stream << out.str();
		stream->close();
		delete stream;
		stream = nullptr;
	}
}