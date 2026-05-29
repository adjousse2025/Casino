#include "Roulette.h"

Roulette::Roulette(int b) // constructor for roulette table, set wheel size, can be used for 1 ball and 2 ball table
{
	balls = b;
	range = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36 };
	payout = 0;
	select_a = 0;
	select_b = 0;
	select_c = 0;
	select_v = 0;
	winnings = 0;
}

//bet selection 
void Roulette::bet_selec(vector<int> list/*num*/, int a/*opt2*/, int b/*opt3*/, int c/*opt4*/, int d/*v*/)
{
	cout << "How will you bet?\n1. Low risk\n2. Column\n3. Line\n4. Corner\n5. Street\n6. Split\n7. Straight Up\n";
	cin >> a;

	while (a <= 0 || a > 7)
	{
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << "Invalid betting type: ";
		cin >> a;
	}

	switch (a) {
	case 1:
		//low risk bet x2
		cout << "Pick a betting type:\n1. Red and Black\n2. High and Low\n3. Odd and Even\n";
		cin >> b;
		//loops until in bounds
		while (b <= 0 || b > 3)
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid betting type: ";
			cin >>b;
		}
		switch (b) {
		case 1:
			cout << "1. Red\n2. Black\n";
			cin >> c;
			//loops until in bounds
			while (c <= 0 || c > 2)
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid bet: \n";
				cin >> c;
			}

			for (int i = c; i < 37; i += 2)
			{
				list.push_back(i);
				if (i == 9 || i == 27 || i == 17)
				{
					i += 1;
				}
				if (i == 18 || i == 10 || i == 28)
				{
					i -= 1;
				}
			}
			cout << "Bet's are in!\n";
			break;
		case 2:
			cout << "1. High\n2. Low\n";
			cin >> c;
			while (c <= 0 || c > 2)
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid bet: \n";
				cin >> c;
			}

			d = static_cast<int>(pow(19, c % 2));
			for (int i = static_cast<int>(pow(19, c % 2)); i < d + 18; i++)
			{
				list.push_back(i);
			}
			cout << "Bet's are in!\n";
			break;
		case 3:
			cout << "1. Odd\n2. Even\n";
			cin >> c;
			while (c <= 0 || c > 2)
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid bet: \n";
				cin >> c;
			}

			for (int i = c; i < 37; i += 2)
			{
				list.push_back(i);
			}
			cout << "Bet's are in!\n";
			break;
		default:
			cout << "Invalid\n";
		}
		if (this->balls == 2)
		{
			payout = 1.5;
		}
		else
		{
			payout = 2;
		}
		break;
	case 2:
		//column bet x3
		cout << "Enter column 1, 2, or 3:\n";
		cin >> b;
		while (b <= 0 || b > 3)
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid bet: \n";
			cin >> b;
		}

		for (int i = b; i < 37; i += 3)
		{
			list.push_back(i);
		}
		cout << "Bet's are in!\n";

		payout = 3;
		break;
	case 3:
		//line bet x6
		cout << "Enter top left number of street:\n";
		cin >> b;
		while (!(b % 3 == 1 && b > 0 && b < 33))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid bet: \n";
			cin >> b;
		}

		for (int i = 0; i < 6; i++)
		{
			list.push_back(b + i);
		}
		cout << "Bet's are in!\n";

		payout = 6;
		break;
	case 4:
		//corner bet x9
		cout << "Enter top left number of corner:\n";
		cin >> b;
		while (!(b % 3 != 0 && b > 0 && b < 33))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid bet: \n";
			cin >> b;
		}

		list.push_back(b);
		list.push_back(b + 1);
		list.push_back(b + 3);
		list.push_back(b + 4);
		cout << "Bet's are in!\n";		
				
		payout = 9;
		break;
	case 5:
		//street bet x12
		cout << "Enter start of street:\n";
		cin >> b;
		//ensures numbers are in first row and in bounds
		while (!(b % 3 == 1 && b > 0 && b < 35))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid bet: \n";
			cin >> b;
		}
			
		list.push_back(b);
		list.push_back(b + 1);
		list.push_back(b + 2);
		cout << "Bet's are in!\n";
			
		payout = 12;
		break;
	case 6:
		//split bet x18
		cout << "Which number(s) separated by a space:\n";

		while (true)
		{
			cin >> b >> c;

			if (cin.fail())
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid bet: \n";
				continue;
			}

			bool inBounds =
				(b > 0 && b < 37 && c > 0 && c < 37);

			bool adjacent =
				(abs(b - c) == 1 || abs(b - c) == 3);

			bool wrapsBoard =
				((b % 3 == 1 && c % 3 == 0) ||
					(b % 3 == 0 && c % 3 == 1));

			if (inBounds && adjacent && !wrapsBoard)
			{
				
				break;
			}

			cout << "Invalid bet: \n";
		}

		list.push_back(b);
		list.push_back(c);
		cout << "Bet's are in!\n";

		payout = 18;
		break;
	case 7:
		//straight up bet x37
		cout << "Which number:\n";
		cin >> b;
		while (b <= 0 || b > 36)
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid bet: \n";
			cin >> b;
		}

		list.push_back(b);
		payout = 37;
		break;
	default:
		cout << "Invalid bet.\n";
	}

	select_a = a;
	select_b = b;
	select_c = c;
	select_v = d;
	bets = list;
}

//return value won, not net gain
double Roulette::spin(double bet, bool au) //simulates the spin of a roulette wheel, returns value after calculation based on bet
{
	//random seed gen 
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(0, 36);
	uniform_int_distribution<> dist_2(2, 11);
	uniform_int_distribution<> dist_3(1, 3);
	int rand;
	int rand2;

	//bet selection array
	vector<int> num;

	//bet type selection
	int opt2 = 0;
	int opt3 = 0;
	int opt4 = 0;
	int v = 0;
	if (au)
	{
		bet_selec(num, opt2, opt3, opt4, v);
	}
	
	//spins
	if(au)
	{
		//spinning fast
		for (int i = 0; i < 300; i++)
		{
			rand = range.at(dist(gen));
			rand2 = range.at(dist(gen));

			cout << "\r" << setw(2) << setfill(' ') << rand;
			if (this->balls == 2)
			{
				cout << "\t" << setw(2) << setfill(' ') << rand2;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(4)); //wait
		}
		//spinning less fast
		for (int i = 0; i < 25; i++)
		{
			rand = range.at(dist(gen));
			rand2 = range.at(dist(gen));

			cout << "\r" << setw(2) << setfill(' ') << rand;
			if (this->balls == 2)
			{
				cout << "\t" << setw(2) << setfill(' ') << rand2;
			}
			std::this_thread::sleep_for(std::chrono::milliseconds(100)); //wait
		}
	}

	//setting outcome (change here for desired outcome)
	rand = range.at(dist(gen));
	rand2 = range.at(dist(gen));

	//slow spin for 1 spin
	if (au){

		for (int i = dist_2(gen); i > 0; i--) //count up vfx
		{
			int index = (rand - i + 37) % 37;
			cout << "\r" << setw(2) << setfill(' ') << range.at(index);

			if (this->balls == 2)
			{
				int index2 = (rand2 - i + 37) % 37;
				cout << "\t" << setw(2) << setfill(' ') << range.at(index2);
			}

			cout.flush();

			std::this_thread::sleep_for(std::chrono::milliseconds(750)); //wait
		}
	}

	//slow spin for auto
	if (!au) {
		for (int i = dist_3(gen); i > 0; i--) //count up vfx
		{
			int index = (rand - i + 37) % 37;
			cout << "\r" << setw(2) << setfill(' ') << range.at(index);

			if (this->balls == 2)
			{
				int index2 = (rand2 - i + 37) % 37;
				cout << "\t" << setw(2) << setfill(' ') << range.at(index2);
			}

			cout.flush();

			std::this_thread::sleep_for(std::chrono::milliseconds(600)); //wait
		}
	}

	//print number outcome
	cout << "\r" << setw(2) << setfill(' ') << rand;
	if (this->balls == 2)
	{
		cout << "\t     " << setw(2) << setfill(' ') << rand2;
	}

	//color outcome
	if (rand == 0) //0
	{
		this->color1 = "Green";
	}
	if (rand % 2 == 0 && rand > 0 && rand <= 10) //1-10
	{
		this->color1 = "Black";
	}
	if (rand % 2 == 1 && rand > 0 && rand <= 10)
	{
		this->color1 = "Red";
	}
	if (rand % 2 == 0 && rand >= 11 && rand <= 18) //11-18
	{
		this->color1 = "Red";
	}
	if (rand % 2 == 1 && rand >= 11 && rand <= 18)
	{
		this->color1 = "Black";
	}
	if (rand % 2 == 0 && rand >= 19 && rand <= 28) //19-28
	{
		this->color1 = "Black";
	}
	if (rand % 2 == 1 && rand >= 19 && rand <= 28)
	{
		this->color1 = "Red";
	}
	if (rand % 2 == 0 && rand >= 29 && rand <= 36) //29-36
	{
		this->color1 = "Red";
	}
	if (rand % 2 == 1 && rand >= 29 && rand <= 36)
	{
		this->color1 = "Black";
	}

	if (rand2 == 0) //0
	{
		this->color2 = "Green";
	}
	if (rand2 % 2 == 0 && rand2 > 0 && rand2 <= 10) //1-10
	{
		this->color2 = "Black";
	}
	if (rand2 % 2 == 1 && rand2 > 0 && rand2 <= 10)
	{
		this->color2 = "Red";
	}
	if (rand2 % 2 == 0 && rand2 >= 11 && rand2 <= 18) //11-18
	{
		this->color2 = "Red";
	}
	if (rand2 % 2 == 1 && rand2 >= 11 && rand2 <= 18)
	{
		this->color2 = "Black";
	}
	if (rand2 % 2 == 0 && rand2 >= 19 && rand2 <= 28) //19-28
	{
		this->color2 = "Black";
	}
	if (rand2 % 2 == 1 && rand2 >= 19 && rand2 <= 28)
	{
		this->color2 = "Red";
	}
	if (rand2 % 2 == 0 && rand2 >= 29 && rand2 <= 36) //29-36
	{
		this->color2 = "Red";
	}
	if (rand2 % 2 == 1 && rand2 >= 29 && rand2 <= 36)
	{
		this->color2 = "Black";
	}

	//print color outcome
	cout << endl << this->color1;
	if (this->balls == 2)
	{
		cout << "\t     " << this->color2;
	}
	cout << endl;

	int count = 0;
	//payout switch
	switch (select_a) {
	case 1:
		//low risk bet
		switch (select_b) {
			//red and black bet
		case 1:
			if (select_c == 1)
			{
				if (this->balls == 2)
				{
					if (this->color1 == "Red" && this->color2 == "Red")
					{
						//2 ball mult jackpot x2
						setWin(2 * bet);
						return winnings;
					}
					else
					{
						if (this->color1 == "Red" || this->color2 == "Red")
						{
							setWin(payout * bet);
							return winnings;

						}
					}
				}
				if (this->color1 == "Red")
				{
					//1 ball mult x2
					setWin(payout * bet);
					return winnings;
				}
				else
				{
					setWin(0);
					return winnings;
				}
			}
			else if (select_c == 2)
			{
				if (this->balls == 2)
				{
					if (this->color1 == "Black" && this->color2 == "Black")
					{
						//2 ball mult jackpot x2
						setWin(2 * bet);
						return winnings;
					}
					else
					{
						if (this->color1 == "Black" || this->color2 == "Black")
						{
							setWin(payout* bet);
							return winnings;

						}
					}
				}
				if (this->color1 == "Black")
				{
					//1 ball mult x2
					setWin(payout * bet);
					return winnings;
				}
				else
				{
					setWin(0);
					return winnings;
				}
			}
			break;
		case 2:
			//high low bet
			if (select_c == 1)
			{
				if (this->balls == 2)
				{
					//jackpot check
					for (int i = 0; i < bets.size(); i++)
					{
						if (rand == bets.at(i) || rand2 == bets.at(i))
						{
							count++;
						}
						
					}
					if (count == 2)
					{
						//2 ball mult jackpot x2
						setWin(2 * bet);
						return winnings;
					}
					else if (count == 1)
					{
						//2 ball mult x1.5
						setWin(payout * bet);
						return winnings;
					}
				}
				//1 ball check
				for (int i = 0; i < bets.size(); i++)
				{

					if (rand == bets.at(i))
					{
						//1 ball mult x2
						setWin(payout * bet);
						return winnings;
					}
				}
				setWin(0);
				return winnings;
			}
			else if (select_c == 2)
			{
				if (this->balls == 2)
				{
					//jackpot check
					for (int i = 0; i < bets.size(); i++)
					{
						if (rand == bets.at(i) || rand2 == bets.at(i))
						{
							count++;
						}

					}
					if (count == 2)
					{
						//2 ball mult jackpot x2
						setWin(2 * bet);
						return winnings;
					}
					else if (count == 1)
					{
						//2 ball mult x1.5
						setWin(payout * bet);
						return winnings;
					}
				}
				//1 ball check
				for (int i = 0; i < bets.size(); i++)
				{

					if (rand == bets.at(i))
					{
						//1 ball mult x2
						setWin(payout* bet);
						return winnings;
					}
				}
				setWin(0);
				return winnings;
			}
			break;
		case 3:
			//odd even bet
			if (select_c == 1)
			{
				if (this->balls == 2)
				{
					//jackpot check
					for (int i = 0; i < bets.size(); i++)
					{
						if (rand == bets.at(i) || rand2 == bets.at(i))
						{
							count++;
						}
					}
					if (count == 2)
					{
						//2 ball mult jackpot x2
						setWin(2 * bet);
						return winnings;
					}
					else if (count == 1)
					{
						//2 ball mult x1.5
						setWin(payout * bet);
						return winnings;
					}
				}
				//1 ball check
				for (int i = 0; i < bets.size(); i++)
				{

					if (rand == bets.at(i))
					{
						//1 ball mult x2

						setWin(payout * bet);
						return winnings;
					}
				}
				setWin(0);
				return winnings;
			}
			else if (select_c == 2)
			{
				if (this->balls == 2)
				{
					//jackpot check
					for (int i = 0; i < bets.size(); i++)
					{
						if (rand == bets.at(i) || rand2 == bets.at(i))
						{
							count++;
						}

					}
					if (count == 2)
					{
						//2 ball mult jackpot x2
						setWin(2 * bet);
						return winnings;
					}
					else if (count == 1)
					{
						//2 ball mult x1.5
						setWin(payout* bet);
						return winnings;
					}
				}
				//1 ball check
				for (int i = 0; i < bets.size(); i++)
				{

					if (rand == bets.at(i))
					{
						//1 ball mult x2
						setWin(payout * bet);
						return winnings;
					}
				}
				setWin(0);
				return winnings;
			}
			break;
		default:
			cout << "Invalid";
		}
		break;
	case 2:
		//column bet
		if (this->balls == 2)
		{
			for (int i = 0; i < bets.size(); i++)
			{
				if (rand == bets.at(i) || rand2 == bets.at(i))
				{
					count++;
				}

			}
			if (count == 2)
			{
				//2 ball mult jackpot x6
				setWin(2 * payout * bet);
				return winnings;
			}
			else if (count == 1)
			{
				//2 ball mult x2
				setWin(payout / 3 * 2 * bet);
				return winnings;
			}
		}
		//1 ball check
		for (int i = 0; i < bets.size(); i++)
		{

			if (rand == bets.at(i))
			{
				//1 ball mult x3
				setWin(payout * bet);
				return winnings;
			}
		}
		setWin(0);
		return winnings;
		break;
	case 3:
		//line bet
		if (this->balls == 2)
		{
			for (int i = 0; i < bets.size(); i++)
			{
				if (rand == bets.at(i) || rand2 == bets.at(i))
				{
					count++;
				}

			}
			if (count == 2)
			{
				//2 ball mult jackpot x12
				setWin(2 * payout * bet);
				return winnings; 
			}
			else if (count == 1)
			{
				//2 ball mult x4
				setWin(payout / 3 * 2 * bet);
				return winnings; 
			}
		}
		//1 ball check
		for (int i = 0; i < bets.size(); i++)
		{

			if (rand == bets.at(i))
			{
				//1 ball mult x6
				setWin(payout* bet);
				return winnings;
			}
		}
		setWin(0);
		return winnings;
		break;
	case 4:
		//corner bet
		if (this->balls == 2)
		{
			for (int i = 0; i < bets.size(); i++)
			{
				if (rand == bets.at(i) || rand2 == bets.at(i))
				{
					count++;
				}

			}
			if (count == 2)
			{
				//2 ball mult jackpot x18
				setWin(2 * payout * bet);
				return winnings;
			}
			else if (count == 1)
			{
				//2 ball mult x6
				setWin(payout / 3 * 2 * bet);
				return winnings;
			}
		}
		//1 ball check
		for (int i = 0; i < bets.size(); i++)
		{

			if (rand == bets.at(i))
			{
				//1 ball mult x9
				setWin(payout * bet);
				return winnings;
			}
		}
		setWin(0);
		return winnings;
		break;
	case 5:
		//street bet
		if (this->balls == 2)
		{
			for (int i = 0; i < bets.size(); i++)
			{
				if (rand == bets.at(i) || rand2 == bets.at(i))
				{
					count++;
				}

			}
			if (count == 2)
			{
				//2 ball mult jackpot x24
				setWin(2 * payout * bet);
				return winnings;
			}
			else if (count == 1)
			{
				//2 ball mult x8
				setWin(payout / 3 * 2 * bet);
				return winnings;	
			}
		}
		//1 ball check
		for (int i = 0; i < bets.size(); i++)
		{

			if (rand == bets.at(i))
			{
				//1 ball mult x12
				setWin(payout * bet);
				return winnings;
			}
		}
		setWin(0);
		return winnings;
		break;
	case 6:
		//split bet
		if (this->balls == 2)
		{
			for (int i = 0; i < bets.size(); i++)
			{
				if (rand == bets.at(i) || rand2 == bets.at(i))
				{
					count++;
				}

			}
			if (count == 2)
			{
				//2 ball mult jackpot x36
				setWin(2 * payout * bet);
				return winnings;
			}
			else if (count == 1)
			{
				//2 ball mult x12
				setWin(payout / 3 * 2 * bet);
				return winnings;
			}
		}
		//1 ball check
		for (int i = 0; i < bets.size(); i++)
		{

			if (rand == bets.at(i))
			{
				//1 ball mult x18
				setWin(payout * bet);
				return winnings;
			}
		}
		setWin(0);
		return winnings;
		break;
	case 7:
		//straight up bet
		if (this->balls == 2)
		{
			if (rand == bets.at(0) && rand2 == bets.at(0))
			{
				//2 ball mult jackpot x900
				setWin(900 * bet);
				return winnings;
				
			}
			else if (rand == bets.at(0) || rand2 == bets.at(0))
			{
				//2 ball mult x36
				setWin(36 * bet);
				return winnings;
			}
			else
			{
				setWin(0);
				return winnings;
			}
		}
		//1 ball check
		if (rand == bets.at(0))
		{
			//1 ball mult x37
			setWin(payout * bet);
			return winnings;
		}
		setWin(0);
		return winnings;
		break;
	default:
		cout << "Invalid bet.\n";
	}
	return 0;
}

//returns winnings for user class mostly
double Roulette::rWinnings() 
{
	return winnings;
}


//sets winnings
void Roulette::setWin(double n)
{
	winnings = n;
	
}

//for auto spins, prints wins and losses after every spin, and after all spins, prints total amount bet
// and returns total won based on, not net winning
double Roulette::auto_spin(double bet, int l, bool au)
{

	string bal;
	//bet selection array
	vector<int> num;

	//bet type selection
	int opt2 = 0;
	int opt3 = 0;
	int opt4 = 0;
	int v = 0;
	bet_selec(bets, select_a, select_b, select_c, select_v);
	
	for (int i = 0; i < l; i++)
	{
		cout << "Roll " << i + 1 << ":\n";
		a_balance.push_back(this->Roulette::spin(bet, au));
		if (a_balance.at(i) == 0)
		{
			cout << -bet << endl;
		}
		else
		{
			cout << "+" << a_balance.at(i) << endl;
		}
	}
	double x = 0;
	for (double i : a_balance)
	{
		x += i;
	}

	cout << "Total bet:\n" << bet * l << "\nTotal won:\n" << x << "\n";
	return x;
}

Roulette::~Roulette()
{
}