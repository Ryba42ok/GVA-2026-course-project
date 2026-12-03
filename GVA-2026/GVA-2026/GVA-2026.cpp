#include "stdafx.h"


using namespace std;

int _tmain(int argc, _TCHAR* argv[])
{
	setlocale(LC_ALL, ".1251");

	Log::LOG log = Log::INITLOG;
	out::OUT out = out::INITOUT;
	try
	{
		Parm::PARM parm = Parm::getparm(argc, argv);
		In::IN in = In::getin(parm.in);
		out = out::initout(parm.out);
		log = Log::getlog(parm.log);
		
		out::WriteOut(out, in.text);


		LT::LexTable lt = LT::Create(LT_MAXSIZE);
		IT::IdTable it = IT::Create(TI_MAXSIZE);

		Lexer::LEX lex = Lexer::analyse(in, lt, it);

		

		

		MFST_TRACE_START;  // заголовок трассировки

		MFST::Mfst mfst(lex, GRB::getGreibach());  // создаём автомат
		

		

		std::ofstream syntaxLog("../Debug/syntax.txt");
		std::streambuf* oldCoutBuf = nullptr;
		if (syntaxLog.is_open()) {
			oldCoutBuf = std::cout.rdbuf(syntaxLog.rdbuf());
		}
		mfst.start();                               // запускаем синтаксический анализ
		mfst.savededucation();  // сохраняем дерево разбора
		mfst.printrules();     // выводим правила вывода (отладка)

		if (oldCoutBuf) {
			std::cout.rdbuf(oldCoutBuf);
			syntaxLog.close();
		}
		

		Log::WriteLT(log, lt);
		Log::WriteIT(log, it);
		

		SemanticCheck(lex);

		PolNot::PolishNotationAll(lt, it);

		
		Generation::generateAssembly(lex);
	}
	catch (Error::ERROR e)
	{
		cout << e.id << " -> " << e.message << endl;
		Log::WriteError(log, e);
		Log::Close(log);
	}
}