#include "header.h"

class Player
{
	//attributes
	string username;
	string pass;
	double money;
	double net;
	double debt;

	//constructor
public:
	Player(string u, string p);
	//methods
	void changeUser(string newU);
	void changePass(string newP);

	//gain or lose betting money buy adding or losing debt
	void addBalance(double withdraw);
	void payBalance(double deposit);

	//gain/lose betting money
	void pay(double bet);
	void earn(double payout);

	//return money and debt and net profit of player
	double rMoney();
	double rDebt();
	double rNet();

	//get debt if betting more than you have, less that 2 * money have
	void gDebt(double amnt);

	//return username
	string rName();

	//implement for r roulette later
	void clearDebt();

	//deconstructor
	~Player();
};

