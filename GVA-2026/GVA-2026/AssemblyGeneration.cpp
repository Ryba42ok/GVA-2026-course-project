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
	bool lastWasReturn = false;
	namespace {
		const char* RUNTIME_LIB = "StandartLib.lib";    

		enum class DT { INT, UNS, STR, CH, VOID };

		Lexer::LEX* L = nullptr;

		int  lexSize() { 
			return L->lt.size;
		}
		char lx(int i) { 
			return (i >= 0 && i < lexSize()) ? L->lt.table[i].lexema : '\0'; 
		}
		int  tiIdx(int i) { 
			return L->lt.table[i].idxTI;
		}

		int  callArgs(int i) { 
			return L->lt.table[i].idxTI;
		}

		int  idCount() { 
			return L->it.size;
		}

		IT::Entry& ent(int ti) {
			return L->it.table[ti];
		}

		bool isVar(IT::Entry& e) { 
			return e.idtype == IT::IDTYPE::V; 
		}
		bool isParam( IT::Entry& e) { 
			return e.idtype == IT::IDTYPE::P; 
		}
		bool isLit( IT::Entry& e) { 
			return e.idtype == IT::IDTYPE::L; 
		}
		bool isFunc(IT::Entry& e) {
			return e.idtype == IT::IDTYPE::F; 
		}
		bool isStd(IT::Entry& e) { 
			return e.idtype == IT::IDTYPE::STDL; 
		}
		bool isField(IT::Entry& e) { 
			return e.idtype == IT::IDTYPE::FIELD; 
		}

		std::string idStr(IT::Entry& e) { 
			return std::string(e.id); 
		}
		std::string fieldName(IT::Entry& f) {
			return std::string(f.id).substr(strlen(f.structType) + 1);
		}
		std::string asmName(int ti) {
			IT::Entry& e = ent(ti);
			if (isParam(e)) 
				return "p_" + idStr(e);
			return "v_" + idStr(e);
		}
		
		std::string fieldAsm(int varTi, int fldTi) {
			return asmName(varTi) + ".m_" + fieldName(ent(fldTi));
		}
		
		bool isFieldAccess(int k) {
			return lx(k) == 'i' && lx(k + 1) == LEX_DOT && lx(k + 2) == 'i';
		}

		DT dtype(const IT::Entry& e) {
			switch (e.iddatatype) {
			case IT::IDDATATYPE::STR:
				return DT::STR;
			case IT::IDDATATYPE::UNSINT:
				return DT::UNS;
			case IT::IDDATATYPE::CH:
				return DT::CH;
			case IT::IDDATATYPE::VOID:     
				return DT::VOID;
			default:
				return DT::INT;
			}
		}
		
		long long numVal(const IT::Entry& e) {
			return dtype(e) == DT::UNS ? (long long)(unsigned int)e.value.vint : (long long)e.value.vint;
		}
		std::string strVal(const IT::Entry& e) { 
			return std::string(e.value.vstr.str); 
		}
		
		
		std::string asmFunc(int ti) { 
			return "f_" + idStr(ent(ti)); 
		}
		std::string litName(int ti) { 
			return "_lit" + std::to_string(ti); 
		}

		std::ostringstream code, ginit;
		std::ostringstream* O = nullptr;
		std::vector<std::string> extraData;
		int labelId = 0;

		int nextId() { 
			return ++labelId; 
		}

		void emit(const std::string& s) {
			std::istringstream in(s);
			std::string line;
			while (std::getline(in, line)) {
				if (!line.empty() && line.back() == ':') *O << line << '\n';
				else *O << '\t' << line << '\n';
			}
		}

		// стандартные функции
		struct RtFunc { const char* name; int params; };
		const RtFunc RT[] = {
			{"rt_logInt", 1}, {"rt_logUns", 1}, {"rt_logStr", 1},
			{"rt_logLineInt", 1}, {"rt_logLineUns", 1}, {"rt_logLineStr", 1},
			{"rt_date", 0}, {"rt_time", 0},
			{"rt_swap", 2},                    
			{"rt_maxInt", 2}, {"rt_maxUns", 2}, {"rt_minInt", 2}, {"rt_minUns", 2},
			{"rt_concat", 2},                 
			{"rt_strcmp", 2},
			{"rt_logCh", 1}, {"rt_logLineCh", 1},
			{"rt_tellInt", 1}, {"rt_tellUns", 1}, {"rt_tellStr", 1}, {"rt_tellCh", 1},
		};

		std::string stdTarget(const std::string& name, DT first) {
			std::string sfx = first == DT::STR ? "Str" : first == DT::UNS ? "Uns" : first == DT::CH ? "Ch" : "Int";
			if (name == "log")     
				return "rt_log" + sfx;
			if (name == "logLine") 
				return "rt_logLine" + sfx;
			if (name == "max")     
				return "rt_max" + sfx;
			if (name == "min")     
				return "rt_min" + sfx;
			if (name == "swap")    
				return "rt_swap";
			if (name == "tell")    
				return "rt_tell" + sfx;
			return "rt_" + name;
		}

		struct Tok { 
			char lex;
			int ti; 
			int n; 
		};

		std::vector<Tok> readRPN(int a, int b) {
			std::vector<Tok> v;
			for (int k = a; k < b; k++) {
				if (lx(k) == LEX_EMPTY) 
					continue;
				if (isFieldAccess(k) && k + 2 < b) {
					v.push_back({ LEX_DOT, tiIdx(k), tiIdx(k + 2) });
					k += 2;
					continue;
				}
				v.push_back({ lx(k), tiIdx(k), lx(k) == '@' ? callArgs(k) : 0 });
			}
			return v;
		}

		const char* setcc(char op, bool uns) {
			switch (op) {
			case '>': 
				return uns ? "seta" : "setg";
			case '<': 
				return uns ? "setb" : "setl";
			case '#': 
				return uns ? "setae" : "setge";   
			case 'm': 
				return uns ? "setbe" : "setle";   
			case 'q': 
				return "sete";                    
			case '!': 
				return "setne";                   
			}
			return nullptr;
		}
		
		std::string ovf(bool uns) {
			std::string s = std::to_string(nextId());
			return std::string(uns ? "jnc" : "jno") + " ovf_ok_" + s + "\ncall overflow_err\novf_ok_" + s + ":\n";
		}
		
		DT genRPN(const std::vector<Tok>& rpn) {
			std::vector<DT> ts;      
			std::vector<std::pair<int, size_t>> fs;

			for (const Tok& t : rpn) {
				switch (t.lex) {
				case LEX_LITERAL: {
					const IT::Entry& e = ent(t.ti);
					DT d = dtype(e);
					if (d == DT::STR) 
						emit("push offset " + litName(t.ti));
					else 
						emit("push " + std::to_string(numVal(e)));
					ts.push_back(d);
					break;
				}
				case LEX_ID: {
					IT::Entry& e = ent(t.ti);
					if (isFunc(e) || isStd(e)) 
					{ 
						fs.push_back({ t.ti, ts.size() }); 
						break; 
					}
					emit("push " + asmName(t.ti));
					ts.push_back(dtype(e));
					break;
				}
				case '@': {
					if (fs.empty())
						break;
					int fti = fs.back().first;
					size_t base = fs.back().second;
					fs.pop_back();
					int n = (ts.size() > base) ? (int)(ts.size() - base) : 0;
					IT::Entry& f = ent(fti);
					DT resType = dtype(f);
					bool isVoid = (f.iddatatype == IT::IDDATATYPE::VOID);
					if (isStd(f)) {
						DT first = n > 0 ? ts[ts.size() - n] : DT::INT;
						std::string nm = idStr(f);
						emit("call " + stdTarget(nm, first));
						if ((nm == "max" || nm == "min") && n > 0)
							resType = first;
					}
					else 
						emit("call " + asmFunc(fti));     
					ts.resize(ts.size() - n);
					if (!isVoid) {                       // у void результата нет
						emit("push eax");
						ts.push_back(resType);
					}
					break;
				}
				case LEX_DOT: {
					emit("push " + fieldAsm(t.ti, t.n));
					ts.push_back(dtype(ent(t.n)));
					break;
				}
				case LEX_UNARMIN:
					if (!ts.empty()) { 
						emit("pop eax\nneg eax\npush eax"); 
						ts.back() = DT::INT; 
					}
					break;
				case '~':
					if (!ts.empty()) 
						emit("pop eax\nnot eax\npush eax");
					break;
				case 'y':
					if (!ts.empty()) {
						emit("pop eax\ntest eax, eax\nsetz al\nmovzx eax, al\npush eax"); 
						ts.back() = DT::INT; 
					}
					break;
				default: {
					if (!t.lex || !strchr("+-*/pjk&o^><#mq!", t.lex)) 
						break;
					if (ts.size() < 2) break;
					DT b = ts.back(); 
					ts.pop_back();
					DT a = ts.back();
					ts.pop_back();
					bool uns = (a == DT::UNS || b == DT::UNS);
					DT res = uns ? DT::UNS : DT::INT;
					emit("pop ebx\npop eax");            

					if (const char* cc = setcc(t.lex, uns)) {
						if (a == DT::STR && b == DT::STR) {
							emit("push ebx\npush eax\ncall rt_strcmp\ncmp eax, 0");
							cc = setcc(t.lex, false);       
						}
						else emit("cmp eax, ebx");
						emit(std::string(cc) + " al\nmovzx eax, al\npush eax");
						res = DT::INT;
					}
					else 
						switch (t.lex) {
						case '+':
							if (a == DT::STR || b == DT::STR) {
								emit("push ebx\npush eax\ncall rt_concat\npush eax");
								res = DT::STR;
							}
							else 
								emit("add eax, ebx\n" + ovf(uns) + "push eax");
							break;
						case '-': 
							emit("sub eax, ebx\n" + ovf(uns) + "push eax");
							break;
						case '*': 
							emit(std::string(uns ? "mul ebx\n" : "imul eax, ebx\n") + ovf(uns) + "push eax");
							break;
						case '/': {
							std::string s = std::to_string(nextId());
							emit("test ebx, ebx\njnz dz_ok_" + s + "\ncall divzero_err\ndz_ok_" + s + ":");
							if (!uns)
								emit("cmp ebx, -1\njne dv_ok_" + s + "\ncmp eax, 80000000h\njne dv_ok_" + s + "\ncall overflow_err\ndv_ok_" + s + ":");
							if (uns)
								emit("xor edx, edx\ndiv ebx\npush eax");
							else    
								emit("cdq\nidiv ebx\npush eax");
							break;
						}
						case 'p': {                              
							int id = nextId();
							std::string s = std::to_string(id);
							emit("mov ecx, ebx\nmov ebx, eax\nmov eax, 1");
							emit("pw_" + s + ":");
							emit(std::string("cmp ecx, 0\n") + (b == DT::UNS ? "jbe" : "jle") + " pwe_" + s);
							emit(std::string(uns ? "mul ebx\n" : "imul eax, ebx\n") + ovf(uns) + "dec ecx\njmp pw_" + s);
							emit("pwe_" + s + ":");
							emit("push eax");
							break;
						}
						case '&':
							emit("and eax, ebx\npush eax");
							break;

						case 'o':
							emit("or eax, ebx\npush eax"); 
							break;

						case '^':
							emit("xor eax, ebx\npush eax");
							break;

						case 'j':
							emit("test eax, eax\nsetnz al\ntest ebx, ebx\nsetnz bl\nand al, bl\nmovzx eax, al\npush eax");
							res = DT::INT;
							break;

						case 'k':
							emit("test eax, eax\nsetnz al\ntest ebx, ebx\nsetnz bl\nor al, bl\nmovzx eax, al\npush eax");
							res = DT::INT; 
							break;
						}
						ts.push_back(res);
						break;
					}
				}
			}
			return ts.empty() ? DT::INT : ts.back();
		}

		void genAssignTo(const std::string& target, const std::vector<Tok>& rpn) {
			genRPN(rpn);
			emit("pop eax\nmov " + target + ", eax");
		}
		void genAssign(int targetTi, const std::vector<Tok>& rpn) {
			genAssignTo(asmName(targetTi), rpn);
		}
	
	
	
		struct Block {
			char kind;           
			int  id;
			std::string name;    
			std::string step;    
		};
		std::vector<Block> blocks;

		int findChar(int from, char c) {
			int k = from;
			while (k < lexSize() && lx(k) != c) 
				k++;
			return k;
		}

		
		int genFuncHeader(int i) {
			lastWasReturn = false;
			int j = i + 1;
			if (lx(j) == 'u') 
				j++;
			if (lx(j) == 't') 
				j++;
			bool isMain = (lx(j) == 'b');
			int fti = isMain ? -1 : tiIdx(j);
			j++;                                              
			std::vector<int> params;
			for (j++; j < lexSize() && lx(j) != ')'; j++)
				if (lx(j) == 'i') params.push_back(tiIdx(j));
			j++;                                            
			j = findChar(j, '{');

			if (isMain) {
				emit("; ======== main ========\nmain PROC C USES ebx\n"
					"push 1251\ncall SetConsoleOutputCP\n"
					"push 1251\ncall SetConsoleCP\n"
					"; @@GLOBAL_INIT@@");
				blocks.push_back({ 'M', 0, "main", "" });
			}
			else {
				std::string name = asmFunc(fti);
				std::string h = "; ======== " + idStr(ent(fti)) + " ========\n" + name + " PROC USES ebx";
				
				for (int k = (int)params.size() - 1; k >= 0; k--)
					h += std::string(h.find(',') == std::string::npos ? ", " : ", ") + asmName(params[k]) + ":DWORD";
				emit(h);
				blocks.push_back({ 'F', 0, name, "" });
			}
			return j;
		}

		
		int genDeclaration(int i) {
			int j = i + 1;
			while (lx(j) == 'u' || lx(j) == 't') 
				j++;
			if (lx(j) == 'i' && lx(j + 1) == 'i')        // declare <структура> <имя>;
				return findChar(j, ';');                 // память в .data, кода нет
			int target = tiIdx(j);
			j++;
			int end = findChar(j, ';');
			if (lx(j) == '=') 
				genAssign(target, readRPN(j + 1, end));
			return end;
		}

		int genAssignStmt(int i) {
			int end = findChar(i, ';');
			genAssign(tiIdx(i), readRPN(i + 2, end));
			return end;
		}

		int genFieldAssignStmt(int i) {
			int end = findChar(i, ';');
			genAssignTo(fieldAsm(tiIdx(i), tiIdx(i + 2)), readRPN(i + 4, end));
			return end;
		}

		int genCallStmt(int i) {
			int end = findChar(i, ';');
			IT::Entry& f = ent(tiIdx(i));
			if (isStd(f) && idStr(f) == "tell") {
				int k = i + 2, ti;
				std::string target;
				if (isFieldAccess(k)) 
				{ 
					target = fieldAsm(tiIdx(k), tiIdx(k + 2)); 
					ti = tiIdx(k + 2); 
				}
				else 
				{ 
					target = asmName(tiIdx(k));
					ti = tiIdx(k); 
				}
				emit("lea eax, " + target + "\npush eax");
				emit("call " + stdTarget("tell", dtype(ent(ti))));
			}
			else if (isStd(f) && idStr(f) == "swap") {              
				for (int k = i + 2; k < end; k++) {
					if (isFieldAccess(k)) { 
						emit("push offset " + fieldAsm(tiIdx(k), tiIdx(k + 2))); 
						k += 2; 
					}
					else if (lx(k) == 'i') 
						emit("push offset " + asmName(tiIdx(k)));
				}
				emit("call rt_swap");
			}
			else {
				IT::Entry& callee = ent(tiIdx(i));
				genRPN(readRPN(i, end));
				if (callee.iddatatype != IT::IDDATATYPE::VOID)
					emit("pop eax");
			}
			return end;
		}

		int genReturn(int i) {
			int end = findChar(i, ';');
			if (end == i + 1)
				emit("xor eax, eax");
			else { 
				genRPN(readRPN(i + 1, end)); 
				emit("pop eax"); 
			}
			emit("ret");
			lastWasReturn = true;
			return end;
		}

		
		int genIf(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			genRPN(readRPN(i + 1, b));
			emit("pop eax\ntest eax, eax\njz else_" + std::to_string(id));
			blocks.push_back({ 'I', id, "", "" });
			return b;
		}

		
		int genWhile(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			std::string s = std::to_string(id);
			emit("while_" + s + ":");
			genRPN(readRPN(i + 1, b));
			emit(std::string("pop eax\ntest eax, eax\n") + (true ? "jz" : "jnz") + " endwhile_" + s);
			blocks.push_back({ 'W', id, "", "" });
			return b;
		}

		int genCycle(int i) {
			int b = findChar(i, '{');
			int close = b - 1;
			int id = nextId();
			std::string s = std::to_string(id);
			int c1 = -1, c2 = -1, depth = 0;
			for (int k = i + 2; k < close; k++) {
				if (lx(k) == '(') 
					depth++;
				else if (lx(k) == ')') 
					depth--;
				else if (lx(k) == ',' && depth == 0) {
					if (c1 < 0) 
						c1 = k; 
					else if (c2 < 0) 
						c2 = k;
				}
			}

			auto assignPart = [&](int a, int bnd) {
				while (a < bnd && lx(a) == LEX_EMPTY)
					a++;
				int eq = -1;
				for (int k = a; k < bnd; k++)
					if (lx(k) == '=') { 
						eq = k; 
						break;
					}
				if (eq < 0) 
					return;                        
				std::string target = isFieldAccess(a) ? fieldAsm(tiIdx(a), tiIdx(a + 2)) : asmName(tiIdx(a));
				genAssignTo(target, readRPN(eq + 1, bnd));
			};

			assignPart(i + 2, c1);                         // инициализация
			emit("cycle_" + s + ":");
			genRPN(readRPN(c1 + 1, c2));                   // условие
			emit("pop eax\ntest eax, eax\njz endcycle_" + s);

			Block blk{ 'C', id, "", "" };
			{
				std::ostringstream tmp; std::ostringstream* saved = O; O = &tmp;
				assignPart(c2 + 1, close);                 // шаг
				O = saved; blk.step = tmp.str();
			}
			blocks.push_back(blk);
			return b;
		}

		// g <кол-во> t {
		int genRepeat(int i) {
			int b = findChar(i, '{');
			int id = nextId();
			std::string s = std::to_string(id);
			int to = (lx(b - 1) == LEX_TIMES) ? b - 1 : b;
			std::string cnt = "repcnt_" + s;
			extraData.push_back(cnt + " dword 0");
			DT d = genRPN(readRPN(i + 1, to));
			emit("pop eax");
			emit("cmp eax, 0\njg rep_ok_" + s + "\ncall repcnt_err\nrep_ok_" + s + ":");  
			emit("mov " + cnt + ", eax");
			emit("rep_" + s + ":");
			emit("cmp " + cnt + ", 0\n" + (d == DT::UNS ? "jbe" : "jle") + " endrep_" + s);
			blocks.push_back({ 'R', id, "", "" });
			return b;
		}

		int genClose(int i) {
			if (blocks.empty()) return i;
			Block b = blocks.back();
			blocks.pop_back();
			std::string s = std::to_string(b.id);
			switch (b.kind) {
			case 'I':
				if (lx(i + 1) == 'e') {                       
					emit("jmp endif_" + s + "\nelse_" + s + ":");
					blocks.push_back({ 'E', b.id, "", "" });
					return i + 2;                             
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
			case 'F': {
				if (!lastWasReturn) 
					emit("xor eax, eax\nret 0");
				emit(b.name + " ENDP\n");
				break;
			}
			case 'M':
				emit("xor eax, eax\npush 0\ncall ExitProcess\nmain ENDP\n");
				break;
			}
			return i;
		}

		void replaceMarker(std::string& text, const std::string& marker, const std::string& with) {
			size_t p = text.find(marker);
			if (p != std::string::npos) 
				text.replace(p, marker.size(), with);
		}

	} 
	void generateAssembly(Lexer::LEX lex) {
		stream = new std::ofstream();
		stream->open("../asm/assembly.asm");
		if (!stream->is_open()) {
			delete stream;
			stream = nullptr;
			throw ERROR_THROW(114);
		}

		L = &lex;
		code.str(""); code.clear();
		ginit.str(""); ginit.clear();
		extraData.clear();
		blocks.clear();
		labelId = 0;

		for (int i = 0; i < lexSize(); i++) {
			O = blocks.empty() ? &ginit : &code;      
			switch (lx(i)) {
			case LEX_FUNC: O = &code; i = genFuncHeader(i); break;
			case LEX_DECLARE: i = genDeclaration(i); break;
			case LEX_ID:
				if (lx(i + 1) == LEX_DOT && lx(i + 3) == '=') i = genFieldAssignStmt(i);
				else if (lx(i + 1) == '=')
					i = genAssignStmt(i);
				else if (tiIdx(i) != TI_NULLIDX && (isFunc(ent(tiIdx(i))) || isStd(ent(tiIdx(i)))))
					i = genCallStmt(i);
				break;
			case LEX_STRUCTURE:                  // тело структуры кода не порождает
				i = findChar(i, '}');
				break;
			case LEX_RETURN: i = genReturn(i); break;
			case LEX_IF: i = genIf(i); break;
			case LEX_UNTIL: i = genWhile(i); break;
			case LEX_CYCLE: i = genCycle(i); break;
			case LEX_REPEAT: i = genRepeat(i); break;
			case LEX_BRACELET: i = genClose(i); break;

			default: break;
			}
		}

		const std::string divHandler =
			"divzero_err PROC\n"
			"\tpush offset _divzero\n"
			"\tcall rt_logLineStr\n"
			"\tpush 1\n"
			"\tcall ExitProcess\n"
			"divzero_err ENDP\n\n"
			"overflow_err PROC\n"
			"\tpush offset _overflow\n"
			"\tcall rt_logLineStr\n"
			"\tpush 1\n"
			"\tcall ExitProcess\n"
			"overflow_err ENDP\n\n";;


		const std::string repHandler =
			"repcnt_err PROC\n"
			"\tpush offset _repneg\n"
			"\tcall rt_logLineStr\n"
			"\tpush 1\n"
			"\tcall ExitProcess\n"
			"repcnt_err ENDP\n\n";
		
		std::ostringstream consts, datas;
		std::ostringstream structDefs;
		for (int ti = 0; ti < idCount(); ti++) {
			IT::Entry& s = ent(ti);
			if (s.idtype != IT::IDTYPE::S) continue;
			structDefs << "s_" << idStr(s) << " STRUCT\n";
			for (int fi = 0; fi < idCount(); fi++) {
				IT::Entry& f = ent(fi);
				if (isField(f) && strcmp(f.structType, s.id) == 0)
					structDefs << "\tm_" << fieldName(f) << " dword ?\n";
			}
			structDefs << "s_" << idStr(s) << " ENDS\n\n";
		}
		for (int ti = 0; ti < idCount(); ti++) {
			IT::Entry& e = ent(ti);
			if (isLit(e) && dtype(e) == DT::STR) {
				std::string v = strVal(e);
				if (v.size() < 2 || v.front() != '"' || v.back() != '"') v = "\"" + v + "\"";
				if (v == "\"\"") consts << "\t" << litName(ti) << " byte 0\n";
				else             consts << "\t" << litName(ti) << " byte " << v << ", 0\n";
			}
			else if (isVar(e)) {
				if (e.iddatatype == IT::IDDATATYPE::STRUCT) {
					std::string init;
					for (int fi = 0; fi < idCount(); fi++) {
						IT::Entry& f = ent(fi);
						if (!isField(f) || strcmp(f.structType, e.structType) != 0) continue;
						if (!init.empty()) init += ", ";
						init += (dtype(f) == DT::STR) ? "offset _empty" : "0";
					}
					datas << "\t" << asmName(ti) << " s_" << e.structType << " <" << init << ">\n";
				}
				else if (dtype(e) == DT::STR) 
					datas << "\t" << asmName(ti) << " dword offset _empty\n";
				else                          
					datas << "\t" << asmName(ti) << " dword 0\n";
			}
		}
		for (auto& d : extraData) datas << "\t" << d << "\n";

		std::string body = code.str();
		replaceMarker(body, "; @@GLOBAL_INIT@@", ginit.str());

		std::ostringstream out;
		out << ".586\n.model flat, stdcall\noption casemap:none\n";
		out << "includelib kernel32.lib\nincludelib " << RUNTIME_LIB << "\n\n";    
		out << "includelib ucrtd.lib\nincludelib vcruntimed.lib\nincludelib msvcrtd.lib\nincludelib msvcprtd.lib\n";
		out << "ExitProcess PROTO, dwExitCode:DWORD\n";
		out << "SetConsoleOutputCP PROTO, :DWORD\n";
		out << "SetConsoleCP PROTO, :DWORD\n";
		for (const RtFunc& r : RT) {
			out << r.name << " PROTO";
			for (int k = 0; k < r.params; k++) out << (k ? ", :DWORD" : " :DWORD");
			out << "\n";
		}
		out << "\n.stack 4096\n\n" << structDefs.str()
			<< ".const\n\t_empty byte 0\n\t_divzero byte \"Error: division by zero\", 0\n"
			<< "\t_repneg byte \"Error: repeat count must be positive\", 0\n"
			<< "\t_overflow byte \"Error: integer overflow\", 0\n"
			<< consts.str();

		out << "\n.data\n" << datas.str();
		out << "\n.code\n" << divHandler << repHandler << body << "\nend\n";

		*stream << out.str();
		stream->close();
		delete stream;
		stream = nullptr;
	}
}