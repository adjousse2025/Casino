#include "Player.h"

Player::Player()
{
	username = "";
	pass = "";
	money = 500;
	net = 0;
	debt = 0;
}

Player::Player(string u, string p, double m, double n, double d)
{
	username = u;
	pass = p;
	money = m;
	net = n;
	debt = d;
}

void Player::changeUser(string newU)
{
	username = newU;
}

void Player::changePass(string newP)
{
	pass = newP;
}

void Player::setMoney(double m)
{
	money = m;
}

void Player::setNet(double n)
{
	net = n;
}

void Player::setDebt(double d)
{
	debt = d;
}

void Player::addBalance(double withdraw)
{
	if (withdraw > 2 * money)
	{
		//edit future
		cout << "Too large of a withdrawal.\n";
	}
	else
	{
		money += withdraw;
		debt += withdraw;
	}
	
}

void Player::payBalance(double deposit)
{
	//might add that if pay more than owed, knowingly would give the user something good?
	if (deposit + (-1 * debt) >= 0)
	{
		money -= debt;
		debt -= debt;
		cout << "Debt paid in full.\n";
	}
	else if (deposit <= money)
	{
		money -= deposit;
		debt -= deposit;
	}
	else
	{
		//future edit
		cout << "Not enough to deposit.\n";
	}

}

void Player::pay(double bet)
{
	net -= bet;
	money -= bet;
}

void Player::gDebt(double amnt)
{
	debt += amnt;
}

void Player::earn(double payout)
{
	net += payout;
	money += payout;
}

double Player::rMoney()
{
	return money;
}

double Player::rDebt()
{
	return debt;
}

double Player::rNet()
{
	return net;
}

string Player::rName()
{
	return username;
}

string Player::rPass()
{
	return pass;
}

//implement for r roulette later
void Player::clearDebt()
{
	debt = 0;
}

//deconstructor
Player::~Player()
{
}