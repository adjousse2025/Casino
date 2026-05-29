#include "Roulette.h"
#include "Player.h"
#include "sqlite3.h"

using namespace std;

void executeSQL(sqlite3* DB, string sql);

//adds user to player db
void static createPlayer(sqlite3* DB, Player p)
{
	string sql =
		"INSERT INTO PLAYER VALUES ('" +
		p.rName() + "', '" +
		p.rPass() + "', " +
		to_string(p.rMoney()) + ", " +
		to_string(p.rNet()) + ", " +
		to_string(p.rDebt()) + ");";

	executeSQL(DB, sql);
}

//checks if username is in db
bool static validUsername(sqlite3* DB, string name)
{
	if (name.find('\'') != string::npos)
	{
		return false;
	}

	string sql =
		"SELECT * FROM PLAYER WHERE USERNAME='" + name + "';";

	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK)
	{
		return false;
	}

	bool found = (sqlite3_step(stmt) == SQLITE_ROW);

	sqlite3_finalize(stmt);

	return found;
}

//checks if password matches chosen username
bool static validPassword(sqlite3* DB, string name, string pass)
{
	string sql =
		"SELECT * FROM PLAYER WHERE USERNAME='" + name +
		"' AND PASSWORD='" + pass + "';";

	sqlite3_stmt* stmt;

	if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK)
	{
		return false;
	}

	bool found = (sqlite3_step(stmt) == SQLITE_ROW);

	sqlite3_finalize(stmt);

	return found;
}

//after game update db
void static updatePlayer(sqlite3* DB, Player p)
{
	string sql =
		"UPDATE PLAYER SET "
		"PASSWORD='" + p.rPass() +
		"', MONEY=" + to_string(p.rMoney()) +
		", NET=" + to_string(p.rNet()) +
		", DEBT=" + to_string(p.rDebt()) +
		" WHERE USERNAME='" + p.rName() + "';";

	executeSQL(DB, sql);
}

//for db
static int callback(void* NotUsed, int argc, char** argv, char** azColName)
{
	for (int i = 0; i < argc; i++)
	{
		cout << azColName[i] << ": "
			<< (argv[i] ? argv[i] : "NULL") << endl;
	}

	cout << "-----------------------------" << endl;
	return 0;
}

void executeSQL(sqlite3* DB, string sql)
{
	char* messageError;

	int exit = sqlite3_exec(DB, sql.c_str(), callback, NULL, &messageError);

	if (exit != SQLITE_OK)
	{
		cerr << "Error: " << messageError << endl;
		sqlite3_free(messageError);
	}
	else
	{
		//cout << "SQL operation successful.\n";
	}
}

int main()
{

	sqlite3* DB;
	int exit = sqlite3_open("users.db", &DB);

	/*if (exit) {
		cout << "Error opening database!" << endl;
	}
	else {
		cout << "Database opened successfully!" << endl;
	}*/

	string createPlayerTable =
		"CREATE TABLE IF NOT EXISTS PLAYER ("
		"USERNAME TEXT PRIMARY KEY NOT NULL,"
		"PASSWORD TEXT NOT NULL,"
		"MONEY DOUBLE NOT NULL,"
		"NET DOUBLE NOT NULL,"
		"DEBT DOUBLE NOT NULL);";
	executeSQL(DB, createPlayerTable);

	int log;
	string u;
	string p;
	cout << "Sign up(1) or Log in(2):";
	while (true)
	{
		if (!(cin >> log))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid option: ";
			continue;
		}

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (log > 0 && log < 3)
			break;

		cout << "Invalid option: ";
	}
	system("cls");

	Player user;
	string sql = "";

	switch (log)
	{
	case 1:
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

			if (u.size() > 4 && !validUsername(DB, u))
				break;

			if (validUsername(DB, u))
			{
				cout << "Username already exists: ";
			}
			else
			{

				cout << "Invalid username (>4 characters): ";
			}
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
		user.changeUser(u);
		user.changePass(p);
		createPlayer(DB, user);
		system("cls");
		break;
	case 2:
		//add code that checks for user and password case in db, to users attributes
		cout << "Enter Username (x to exit)\nU:";
		while (true)
		{
			if (!(cin >> u))
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid username: ";
				continue;
			}

			if (u == "x")
				break;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			if (u.size() > 4 && validUsername(DB, u))
				break;

			cout << "Invalid username (>4 characters): ";
		}

		if (u == "x")
			break;

		cout << "Enter Password (x to exit)\nP:";
		while (true)
		{
			if (!(cin >> p))
			{
				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid password: ";
				continue;
			}

			if (p == "x")
				break;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			if (p.size() > 7 && validPassword(DB, u, p))
				break;

			cout << "Invalid password (>7 characters): ";
		}

		//log in
		sql =
			"SELECT * FROM PLAYER WHERE USERNAME='" + u + "';";

		sqlite3_stmt* stmt;

		if (sqlite3_prepare_v2(DB, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK)
		{
			cout << "Query failed.\n";
			return 0;
		}

		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			user.changeUser(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
			user.changePass(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
			user.setMoney(sqlite3_column_double(stmt, 2));
			user.setNet(sqlite3_column_double(stmt, 3));
			user.setDebt(sqlite3_column_double(stmt, 4));
		}
		else
		{
			cout << "Player not found.\n";
		}
		system("cls");
		break;
	default:
		cout << "Error";
	}

	if (u == "x" || p == "x")
	{
		return 0;
	}
	
	//Player user(u, p);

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
				double limit = 0;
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

					if ((money > 0) && (money <= user.rMoney() * 2) && (balls == 1) && (money <= round((user.rMoney() / 2) * 100.0) / 100.0))
						break;

					if ((money > 0) && (money <= user.rMoney() * 2) && (balls == 2) && (money <= round((user.rMoney() / 3) * 100.0) / 100.0))
						break;

					if ((balls == 2) && (money > user.rMoney() / 3))
					{
						//2 ball betting limit, now 33% of user money is max bet
						limit = round((user.rMoney() / 3) * 100.0) / 100.0;
						cout << "Over betting limit of " << fixed << setprecision(2) << limit << ": ";
					}
					else if ((balls == 1) && (money > user.rMoney() / 2))
					{
						//1 ball betting limit, now 50% of user money is max bet
						limit = round((user.rMoney() / 2) * 100.0) / 100.0;
						cout << "Over betting limit of " << fixed << setprecision(2) << limit << ": ";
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
						//currently wont run because logic cases for limit prevent withdrawl during game, may change later
						user.gDebt(money - user.rMoney());
						cout << "Withdrawn: " << money - user.rMoney() << endl;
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

					while ((spin > 50 || spin < 1) || (money * spin > limit))
					{
						cout << "Invalid number (1 - 50): ";
						cin >> spin;
					}

					if (money * spin > user.rMoney())
					{
						//currently wont run because logic cases for limit prevent withdrawl during game, may change later
						user.gDebt(money * spin - user.rMoney());
						cout << "Withdrawn: " << money * spin - user.rMoney() << endl;
						user.pay(user.rMoney());
					}
					else
					{
						user.pay(money * spin);
					}
					user.earn(r.auto_spin(money, spin, false));
				}
				updatePlayer(DB, user);
			}
			else if (game == 2)
			{
				//game 2
				updatePlayer(DB, user);
			}
			else if (game == 3)
			{
				//game 3
				updatePlayer(DB, user);
			}
			else if (game == 4)
			{
				//game 4
				updatePlayer(DB, user);
			}
			else if (game == 5)
			{
				//game 5
				updatePlayer(DB, user);
			}
			else if (game == 6)
			{
				//game 6
				updatePlayer(DB, user);
			}
			else if (game == 7)
			{
				//game 7
				updatePlayer(DB, user);
			}
			else if (game == 8)
			{
				//game 8
				updatePlayer(DB, user);
			}
			else if (game == 0)
				break;
		}
		else if (opt == 0)
			break;
	}
	updatePlayer(DB, user);
	sqlite3_close(DB);
	system("cls");
	return 0;
}