#include "Roulette.h"
#include "Player.h"


using namespace std;

int main()
{
	string u;
	string p;
	cout << "Create Username (>4 characters)\nU:";
	while (true)
	{
		if (!(cin >> u))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid username: ";
			continue;
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (u.size() > 4)
			break;

		cout << "Invalid username (>4 characters): ";
	}

	cout << "Create Password (>7 characters)\nP:";
	while (true)
	{
		if (!(cin >> p))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid password: ";
			continue;
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (p.size() > 7)
			break;

		cout << "Invalid password (>7 characters): ";
	}
	system("cls");

	Player user(u, p);
	//to make sure user plays games, and doesnt jsut withdraw money
	int count = 0;
	
	//game loops until broken
	while (true)
	{
		int opt = 0;
		//add option for admin/ casino manager

		cout << "1. Check status\n";
		if (count != 3)
		{
			cout << "2. Withdraw\n";
		}
		if (count != -3)
		{
			cout << "3. Deposit\n";
		}
		cout << "4. Play\n0. Leave\n";
		while (true)
		{
			if (!(cin >> opt))
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid option: ";
				continue;
			}

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			if (opt < 6 && opt > -1)
				break;

			cout << "Invalid option: ";
		}
		system("cls");

		if (opt == 1)
		{
			//stats
			cout << "User " << user.rName() << "\nCash: " << user.rMoney() << "\nNet winnings: " << user.rNet() << "\n";
		}
		else if (opt == 5)
		{
			cout << "Secret debt: " << user.rDebt() << endl;
		}
		else if (opt == 2)
		{
			//withdraw money, add to debt
			if (count != 3)
			{
				count += 1;
				cout << "Balance: " << user.rMoney();
				cout << "\nHow much money will you withdraw:\n";
				double with;

				while (true)
				{
					if (!(cin >> with))
					{
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');

						cout << "Invalid amount: ";
						continue;
					}

					cin.ignore(numeric_limits<streamsize>::max(), '\n');

					if (with > 0)
						break;

					cout << "Invalid amount: ";
				}
				user.addBalance(round(with * 100.0) / 100.0);
			}
			else
			{
				cout << "Unavailabe right now.\n";
			}

			
		}
		else if (opt == 3)
		{
			if (count != -3)
			{
				count -= 1;
				//deposit money, remove from debt
				cout << "Balance: " << user.rMoney();
				cout << "\nHow much money will you deposit:\n";
				double dep;

				while (true)
				{
					if (!(cin >> dep))
					{
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');

						cout << "Invalid amount: ";
						continue;
					}

					cin.ignore(numeric_limits<streamsize>::max(), '\n');

					if (dep > 0)
						break;

					cout << "Invalid amount: ";
				}
				user.payBalance(round(dep * 100.0) / 100.0);
			}
			else
			{
				cout << "Unavailabe right now.\n";
			}
			
		}
		else if (opt == 4)
		{
			count = 0;
			int game = 0;
			//add list of games here
			cout << "What game would you like to play?:\n1. Roulette\n";
			while (true)
			{
				if (!(cin >> game))
				{
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');

					cout << "Invalid game: ";
					continue;
				}

				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				//edit below when adding new games
				if (game == 1)
					break;

				cout << "Invalid game: ";
			}
			system("cls");
			if (game == 1)
			{
				//ROULETTE

				int balls;
				double money;

				string loop;
				double spin;
				cout << "Welcome to Roulette!\n(1) ball table or (2) ball table?: ";
				//loops until in bounds
				while (true)
				{
					if (!(cin >> balls))
					{
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');

						cout << "Invalid table: ";
						continue;
					}

					cin.ignore(numeric_limits<streamsize>::max(), '\n');

					if (balls == 1 || balls == 2)
						break;

					cout << "Invalid table: ";
				}

				Roulette r(balls);

				cout << "Automatic rolls? (Y/N): ";
				cin >> loop;
				loop = (char)toupper(loop.at(0));
				//loops until in bounds
				while (loop != "Y" && loop != "N")
				{
					cout << "Error\nAuto? (Y/N): ";
					cin >> loop;
					loop = (char)toupper(loop.at(0));
				}

				cout << "Current funds: " << user.rMoney() << "\nHow much will you bet?: ";

				//loops until in bounds
				while (true)
				{
					if (!(cin >> money))
					{
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');

						cout << "Invalid bet: ";
						continue;
					}

					cin.ignore(numeric_limits<streamsize>::max(), '\n');

					//add betting limit here
					if ((money > 0) && (money <= user.rMoney() * 2) && (balls == 1) && (money <= round((user.rMoney() / 2) * 100.0) / 100.0))
						break;

					if ((money > 0) && (money <= user.rMoney() * 2) && (balls == 2) && (money <= round((user.rMoney() / 3) * 100.0) / 100.0))
						break;

					if ((balls == 2) && (money > user.rMoney() / 3))
					{
						cout << "Over betting limit of " << fixed << setprecision(2) << round((user.rMoney() / 3) * 100.0) / 100.0 << ": ";
					}
					else if ((balls == 1) && (money > user.rMoney() / 2))
					{
						cout << "Over betting limit of " << fixed << setprecision(2) << round((user.rMoney() / 2) * 100.0) / 100.0 << ": ";
					}
					else
					{
						cout << "Invalid funds: ";
					}
				}

				if (loop == "N")
				{
					if (money > user.rMoney())
					{
						user.gDebt(money - user.rMoney());
						user.pay(user.rMoney());
					}
					else
					{
						user.pay(money);
					}
					cout << "\n" << r.spin(money, true);
					user.earn(r.rWinnings());
					cout << "\n";
				}

				if (loop == "Y")
				{
					cout << "How many spins? (1 - 50)?: ";
					cin >> spin;
					spin = round(spin);

					while ((spin > 50 || spin < 1) || (money * spin > 2 * user.rMoney()))
					{
						cout << "Invalid number (1 - 50): ";
						cin >> spin;
					}

					if (money * spin > user.rMoney())
					{
						user.gDebt(money * spin - user.rMoney());
						user.pay(user.rMoney());
					}
					else
					{
						user.pay(money * spin);
					}
					user.earn(r.auto_spin(money, spin, false));
				}
			}
			else if (game == 2)
			{
				//game 2
			}
			else if (game == 3)
			{
				//game 3
			}
			else if (game == 4)
			{
				//game 4
			}
			else if (game == 5)
			{
				//game 5
			}
			else if (game == 6)
			{
				//game 6
			}
			else if (game == 7)
			{
				//game 7
			}
			else if (game == 8)
			{
				//game 8
			}
			else if (game == 0)
				break;
		}
		else if (opt == 0)
			break;
	}

	return 0;
}