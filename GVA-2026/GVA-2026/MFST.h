#include <stack>
#include "stdafx.h"
#define MFST_DIAGN_MAXSIZE 2*ERROR_MAXSIZE_MESSAGE
#define MFST_DIAGN_NUMBER 3

#define MFST_TRACE_START std::cout<<std::setw(4)<<std::left<<"Ўаг"<<":" \
    <<std::setw(20)<<std::left<<"ѕравило" \
    <<std::setw(30)<<std::left<<"¬ходна€ лента" \
    <<std::setw(20)<<std::left<<"—тек" \
    <<std::endl;

#define NS(n)  GRB::Rule::Chain::N(n)
#define TS(n)  GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)

static int FST_TRACE_n = -1;
static char rbuf[205], sbuf[205], lbuf[1024];

#define MFST_TRACE1 std::cout<<std::setw(4)<<std::left<<++FST_TRACE_n<<": " \
    <<std::setw(20)<<std::left<<rule.getCRule(rbuf,nrulechain) \
    <<std::setw(30)<<std::left<<getCLenta(lbuf, lenta_position) \
    <<std::setw(20)<<std::left<<getCSt(sbuf) \
    <<std::endl;

#define MFST_TRACE2 std::cout<<std::setw(4)<<std::left<<FST_TRACE_n<<": " \
    <<std::setw(20)<<std::left<<" " \
    <<std::setw(30)<<std::left<<getCLenta(lbuf, lenta_position) \
    <<std::setw(20)<<std::left<<getCSt(sbuf) \
    <<std::endl;

#define MFST_TRACE3 std::cout<<std::setw(4)<<std::left<<++FST_TRACE_n<<": " \
    <<std::setw(20)<<std::left<<" " \
    <<std::setw(30)<<std::left<<getCLenta(lbuf, lenta_position) \
    <<std::setw(20)<<std::left<<getCSt(sbuf) \
    <<std::endl;

#define MFST_TRACE4(c) std::cout<<std::setw(4)<<std::left<<++FST_TRACE_n<<": "<<std::setw(20)<<std::left<<c<<std::endl;
#define MFST_TRACE5(c) std::cout<<std::setw(4)<<std::left<<FST_TRACE_n<<": "<<std::setw(20)<<std::left<<c<<std::endl;
#define MFST_TRACE6(c) std::cout<<std::setw(4)<<std::left<<FST_TRACE_n<<": "<<std::setw(20)<<std::left<<c<<std::endl;
#define MFST_TRACE7 std::cout<<std::setw(4)<<std::left<<FST_TRACE_n<<": " \
    <<std::setw(20)<<std::left<<rule.getCRule(rbuf,state.nrulechain) \
    <<std::endl;

class MFSTSTACK : public std::stack<short> {
public:
	using std::stack<short>::c;
};

namespace MFST {
	struct MfstState {
		short lenta_position; //текуща€ позици€
		short nrule;		  //текущее правило
		short nrulechain; //текуща€ цепочка, правило

		MFSTSTACK st;     //stack avtomata
		MfstState();
		MfstState(
			short pposition,
			MFSTSTACK pst,
			short pnrulechain
		);
		MfstState(
			short pposition,
			MFSTSTACK pst,
			short pnrule,
			short pnrulechain
		);
	};
	class MFSTSTATE : public std::stack<MfstState> {
	public:
		using std::stack<MfstState>::c;
	};

	struct Mfst { // магазинный автомат
		enum RC_STEP {
			NS_OK,     		   //найдено правило и цепочка
			NS_NORULE,		   //не найдено правило граматики
			NS_NORULECHAIN,	   //не найдена подход€ща€ цепочка правила
			NS_ERROR,		   //неизвестный нетерминальный символ граматики
			TS_OK,			   //текст символ ленты == верш стека
			TS_NOK,			   // не равен вершине стека
			LENTA_END,		   // lenta_size <= тек позиции ленты
			SURPRISE		   //неопределЄнность
		};
		struct MfstDiagnosis {
			short lenta_position;
			RC_STEP rc_step;
			short nrule;
			short nrule_chain;
			MfstDiagnosis();
			MfstDiagnosis(
				short plenta_position,
				RC_STEP prc_step,
				short nrule,
				short pnrule_chain
			);

		} diagnosis[MFST_DIAGN_NUMBER];

		GRBALPHABET* lenta;
		short lenta_position;
		short nrule;
		short nrulechain;
		short lenta_size;
		GRB::Greibach greibach;
		Lexer::LEX lex;
		MFSTSTACK st;
		MFSTSTATE storestate;

		Mfst();
		Mfst(
			Lexer::LEX plex,
			GRB::Greibach pgreibach
		);
		char* getCSt(char* buf);
		char* getCLenta(char* buf, short pos, short n = 25);
		char* getDiagnosis(short n, char* buf);
		bool savestate();
		bool reststate();
		bool push_chain(
			GRB::Rule::Chain chain
		);
		RC_STEP step();
		bool start();
		bool savediagnosis(
			RC_STEP pprc_step
		);
		void printrules();

		struct Deducation {
			short size;
			short* nrules;
			short* nrulechains;
			Deducation() { size = 0; nrules = 0; nrulechains = 0; };
		} deducation;
		bool savededucation();
	};
}