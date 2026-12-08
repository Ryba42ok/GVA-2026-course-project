#include "stdafx.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <Windows.h>

#ifdef ERROR
#undef ERROR
#endif
#ifdef IN
#undef IN
#endif
#ifdef OUT
#undef OUT
#endif

using namespace std;

int _tmain(int argc, _TCHAR* argv[])
{
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);

	Log::LOG log = Log::INITLOG;
	out::OUT out = out::INITOUT;
	In::IN in;
	in.text = nullptr;
	int rc = 0;
	try
	{
		Parm::PARM parm = Parm::getparm(argc, argv);
		log = Log::getlog(parm.log);     
		Log::WriteLog(log);              
		Log::WriteParm(log, parm);       
		in = In::getin(parm.in);         
	
		out = out::initout(parm.out);
		out::WriteOut(out, in.text);



		LT::LexTable lt = LT::Create(LT_MAXSIZE);
		IT::IdTable it = IT::Create(TI_MAXSIZE);

		Lexer::LEX lex = Lexer::analyse(in, lt, it);
		MFST::Mfst mfst(lex, GRB::getGreibach()); 

		std::ofstream syntaxLog("../Debug/syntax.txt");
		std::streambuf* oldCoutBuf = nullptr;
		if (syntaxLog.is_open()) {
			oldCoutBuf = std::cout.rdbuf(syntaxLog.rdbuf());
		}
		bool syntaxOk = mfst.start();
		mfst.savededucation();
		mfst.printrules();
		if (oldCoutBuf) { std::cout.rdbuf(oldCoutBuf); syntaxLog.close(); }
		if (!syntaxOk) {
			MFST::Mfst::MfstDiagnosis d = mfst.diagnosis[0];
			int line = (d.lenta_position >= 0 && d.lenta_position < lex.lt.size)
				? lex.lt.table[d.lenta_position].sn : -1;
			int errid = (d.nrule >= 0 && d.nrule < mfst.greibach.size)
				? mfst.greibach.rules[d.nrule].iderror : 600;
			throw ERROR_THROW_IN(errid, line, 0);
		}
		

		
		
		

		if (!SemanticCheck(lex, log)) {
			cout << "Ошибка семантического анализа, подробности в протоколе\n";
			rc = -1;
		}
		else {
			PolNot::PolishNotationAll(lt, it);
			Log::WriteLT(log, lt);
			Log::WriteIT(log, it);
			Generation::generateAssembly(lex);
		}
	}
	catch (Error::ERROR e)
	{
		cout << e.id << " -> " << e.message << endl;
		Log::WriteError(log, e);
		out::WriteError(out, e);
		rc = -1;
	}
	Log::Close(log);
	out::Close(out);
	delete[] in.text;
	return rc;
}