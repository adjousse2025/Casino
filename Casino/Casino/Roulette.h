#pragma once
#include "header.h"


class Roulette
{
	//attributes
	int balls;
	vector<int> range;
	double winnings;
	vector<double> a_balance;
	string color1;
	string color2; 
	double payout;

	int select_a;
	int select_b;
	int select_c;
	int select_v;
	vector<int> bets;

	//constructor
public:
	Roulette(int b);
	//methods
	void setWin(double n);
	double rWinnings();
	void bet_selec(vector<int> list, int a, int b, int c, int d);
	double spin(double bet, bool au);
	double auto_spin(double bet, int l, bool au);

	//destruct
	~Roulette();
};

