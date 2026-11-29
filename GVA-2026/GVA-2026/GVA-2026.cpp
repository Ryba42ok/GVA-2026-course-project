#include "stdafx.h"


using namespace std;

int _tmain(int argc, _TCHAR* argv[])
{
	setlocale(LC_ALL, "rus");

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

		

		std::freopen("syntax.txt", "w", stdout);

		MFST_TRACE_START;  // заголовок трассировки

		MFST::Mfst mfst(lex, GRB::getGreibach());  // создаём автомат
		mfst.start();                               // запускаем синтаксический анализ

		mfst.savededucation();  // сохраняем дерево разбора
		mfst.printrules();     // выводим правила вывода (отладка)

		std::freopen("CON", "w", stdout);

		cout << "hello\n";
		PolNot::PolishNotationAll(lt, it);

		Log::WriteLT(log, lt);
		Log::WriteIT(log, it);
		cout << endl;
		SemanticCheck(lex);
		
	}
	catch (Error::ERROR e)
	{
		cout << e.id << " -> " << e.message << endl;
		Log::WriteError(log, e);
		Log::Close(log);
	}
}