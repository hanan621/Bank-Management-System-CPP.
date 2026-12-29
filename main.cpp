
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <cstdlib>
using namespace std;

const string ClientFile = "TheClient.Text";
fstream MyFile;

enum entransactionmenue
{
	Deposit = 1,
	Withdraw = 2,
	TotalBalances = 3,
	MainMenu = 4
};

enum enShowMenu
{
	ShowClient = 1,
	AddNewClient = 2,
	DeleteClient = 3,
	UpdateClientInfo = 4,
	FindClient = 5,
	Transactions = 6,
	Exit = 7
};

void ShowMainMenu();
void ShowTransactionMenu();
void GoBackToTransactionMainMenu();
void performTransactionOption(entransactionmenue transaction);

struct stClient
{
	string AccountNumber;
	string PinCode;
	string UserName;
	string PhoneNumber;
	double AccountBalance;
	bool MarkForDelete = false;
};

stClient ReadNewstClient()
{
	stClient Client;
	cout << "Please Enter Your Account Number ? \n";
	getline(cin >> ws, Client.AccountNumber);
	cout << "Please Enter Your PinCode ? \n";
	getline(cin, Client.PinCode);
	cout << "Please Enter Your User Name ? \n";
	getline(cin, Client.UserName);
	cout << "Please Enter Your Phone Number ? \n";
	getline(cin, Client.PhoneNumber);
	cout << "Please Enter Your Account Balance ? \n";
	cin >> Client.AccountBalance;

	return Client;
}

string ConvertRecordToLine(stClient Client, string Separator = "||")
{
	string stClientInRecord = "";

	stClientInRecord += Client.AccountNumber + Separator;
	stClientInRecord += Client.PinCode + Separator;
	stClientInRecord += Client.UserName + Separator;
	stClientInRecord += Client.PhoneNumber + Separator;
	stClientInRecord += to_string(Client.AccountBalance) + Separator;
	return stClientInRecord;
}

void AddDataLineInFile(string FileName, string StDataName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);
	if (MyFile.is_open())
	{
		MyFile << StDataName << endl;
		MyFile.close();
	}
}

void addNewclient()
{
	stClient Client;
	Client = ReadNewstClient();
	AddDataLineInFile(ClientFile, ConvertRecordToLine(Client));
}

vector <string> SplitString(string Si, string delim = " ")
{
	vector <string> vstring;
	short pos = 0;
	string sword;

	while ((pos = Si.find(delim)) != std::string::npos)
	{
		sword = Si.substr(0, pos);
		if (sword != "")
		{
			vstring.push_back(sword);
		}

		Si.erase(0, pos + delim.length());
	}
	if (Si != "")
	{
		vstring.push_back(Si);
	}
	return vstring;
}

stClient ConvertLineToRecord(string Line, string Separator = "||")
{
	stClient Client;
	vector <string> VClientData;
	VClientData = SplitString(Line, Separator);
	Client.AccountNumber = VClientData[0];
	Client.PinCode = VClientData[1];
	Client.UserName = VClientData[2];
	Client.PhoneNumber = VClientData[3];
	Client.AccountBalance = stod(VClientData[4]);

	return Client;
}

vector <stClient> LoadClientDataFromFile(string FileName)
{
	fstream MyFile;
	vector <stClient> VClients;

	MyFile.open(FileName, ios::in);
	if (MyFile.is_open())
	{
		string Line;
		stClient Client;
		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			VClients.push_back(Client);
		}

		MyFile.close();
	}
	return VClients;
}

stClient ChangeClientData(string AccountNumber)
{
	stClient Client;
	Client.AccountNumber = AccountNumber;
	cout << "\nEnter Pin Code ?\n";
	getline(cin >> ws, Client.PinCode);
	cout << "\nEnter Name ?\n";
	getline(cin, Client.UserName);
	cout << "\nEnter Number?\n";
	getline(cin, Client.PhoneNumber);
	cout << "\nEnter Account Balance?\n";
	cin >> Client.AccountBalance;

	return Client;
}

bool FindClientByAccountNumber(string AccountNumber, vector <stClient>& VClients, stClient& Client)
{
	for (stClient c : VClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			Client = c;
			return true;
		}
	}
	return false;
}

void PrintClientData(stClient Client)
{
	cout << "The Following are The Client Details : \n\n";
	cout << "Account Number  :" << Client.AccountNumber << endl;
	cout << "Pin Code        :" << Client.PinCode << endl;
	cout << "Name            :" << Client.UserName << endl;
	cout << "Phone Number    :" << Client.PhoneNumber << endl;
	cout << "Account Balance :" << Client.AccountBalance << endl;
}

vector <stClient> SaveClientDataToFile(string FileName, vector <stClient> VClients)
{
	fstream MyFile;

	MyFile.open(FileName, ios::out);
	string DataLine;
	if (MyFile.is_open())
	{
		for (stClient c : VClients)
		{
			if (c.MarkForDelete == false)
			{
				DataLine = ConvertRecordToLine(c);
				MyFile << DataLine << endl;
			}
		}

		MyFile.close();
	}
	return VClients;
}

bool UpdateAccountByAccountNumber(string AccountNumber, vector <stClient>& VClients)
{
	stClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, VClients, Client))
	{
		PrintClientData(Client);
		cout << "Are you Sure You Want To Update This Client Y/N ? \n";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			for (stClient& c : VClients)
			{
				if (c.AccountNumber == AccountNumber)
				{
					c = ChangeClientData(AccountNumber);
					break;
				}
			}

			SaveClientDataToFile(ClientFile, VClients);
			cout << "\n\n Client Updated Successfully. \n";
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		cout << "\n Client With Account Number (" << AccountNumber << ") NOT Found!";
		return false;
	}
}

void AddNewClients()
{
	char playAgain = 'y';
	do
	{
		cout << "Adding New Client: \n\n";

		addNewclient();
		cout << " Client Added Successfully, Do You Want To Add More Clients Y/N ?\n";
		cin >> playAgain;
	} while (towupper(playAgain) == 'Y');
}

void AddClient()
{
	char PlayAgain = 'Y';
	do
	{
		system("cls");
		cout << "-------------------------------------\n";
		cout << "\t\t Add New Clients Screen.\n";
		cout << "-------------------------------------\n";
		cout << "Adding New Clients : \n\n";
		AddNewClients();

		cout << " Client Added Successfully, Do You Want To Add More Clients ? \n";
		cin >> PlayAgain;
	} while (toupper(PlayAgain) == 'Y');
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "Please Enter Account Number ? \n\n";
	cin >> AccountNumber;

	return AccountNumber;
}

bool FindClientByAccountNumber(string AccountNumber, stClient& Client)
{
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);
	for (stClient c : VClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			Client = c;
			return true;
		}
	}
	return false;
}

bool MarkAccountByAccountNumber(string AccountNumber, vector <stClient>& VClients)
{
	for (stClient& c : VClients)
	{
		if (c.AccountNumber == AccountNumber)
		{
			c.MarkForDelete = true;
			return true;
		}
	}
	return false;
}

bool DeleteAccountByAccountNumber(string AccountNumber, vector <stClient>& VClients)
{
	stClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, VClients, Client))
	{
		PrintClientData(Client);
		cout << "Are you Sure You Want Delete This Client ? \n";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkAccountByAccountNumber(AccountNumber, VClients);
			SaveClientDataToFile(ClientFile, VClients);
			VClients = LoadClientDataFromFile(ClientFile);

			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
		else
		{
			cout << "\n Client With Account Number (" << AccountNumber << ") NOT Found!";
			return false;
		}
	}

	cout << "\n Client With Account Number (" << AccountNumber << ") NOT Found!";
	return false;
}

void PrintClientRecord(stClient Client)
{
	cout << "|" << setw(15) << left << Client.AccountNumber;
	cout << "|" << setw(10) << left << Client.PinCode;
	cout << "|" << setw(40) << left << Client.UserName;
	cout << "|" << setw(12) << left << Client.PhoneNumber;
	cout << "|" << setw(12) << left << Client.AccountBalance;
}

void showAllClientData()
{
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);
	cout << "\n\t\t\t\t\tClient List (" << VClients.size() << ") Client(s)";
	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------\n" << endl;

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(10) << left << "Pin Code";
	cout << "|" << setw(40) << left << "Client Name";
	cout << "|" << setw(12) << left << "Number";
	cout << "|" << setw(12) << left << "Balance";
	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------\n" << endl;

	if (VClients.size() == 0)
	{
		cout << "\t\t\t No Client Available In The System ! ";
	}
	else
	{
		for (stClient Client : VClients)
		{
			PrintClientRecord(Client);
			cout << endl;
		}
	}

	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------\n" << endl;
}

void ShowTotalBalances()
{
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);
	cout << "\n\t\t\t\t\tClient List (" << VClients.size() << ") Client(s)";
	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------\n" << endl;

	cout << "|" << setw(15) << left << "Account Number";
	cout << "|" << setw(10) << left << "Client Number";
	cout << "|" << setw(40) << left << "Balance";
	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------\n" << endl;

	double TotalBalance = 0;
	if (VClients.size() == 0)
	{
		cout << "\t\t\t No Client Available In The System ! ";
	}
	else
	{
		for (stClient Client : VClients)
		{
			PrintClientRecord(Client);
			TotalBalance += Client.AccountBalance;
			cout << endl;
		}
	}

	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------\n" << endl;
	cout << "\t\t\t Total Balance " << TotalBalance << endl;
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double amount, vector <stClient>& VClients)
{
	char answer = 'y';
	cout << "\nAre you sure you want perform this transaction? Y/N? ";
	cin >> answer;

	if (answer == 'y' || answer == 'Y')
	{
		for (stClient& c : VClients)
		{
			if (c.AccountNumber == AccountNumber)
			{
				c.AccountBalance += amount;
				SaveClientDataToFile(ClientFile, VClients);
				cout << "\n\n Done Successfully. New Balance is : " << c.AccountBalance;
				return true;
			}
		}
	}
	return false;
}

void ShowAddNewClient2()
{
	cout << "\n--------------------------------------\n";
	cout << "\t Add New Clients Screen \n";
	cout << "--------------------------------------\n";
	AddNewClients();
}

void ShowDeleteClientScreen()
{
	cout << "\n--------------------------------------\n";
	cout << "\t Delete Clients Screen";
	cout << "\n--------------------------------------\n";
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);
	string AccountNumber = ReadClientAccountNumber();
	DeleteAccountByAccountNumber(AccountNumber, VClients);
}

void ShowUpdateClientScreen()
{
	cout << "\n--------------------------------------\n";
	cout << "\t Update Client Info Screen \n";
	cout << "\n--------------------------------------\n";
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);
	string AccountNumber = ReadClientAccountNumber();
	UpdateAccountByAccountNumber(AccountNumber, VClients);
}

void ShowFindClientScreen()
{
	cout << "\n--------------------------------------\n";
	cout << "\t Find Client Screen \n";
	cout << "\n--------------------------------------\n";
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);
	string AccountNumber = ReadClientAccountNumber();
}

void showDepositScreen()
{
	cout << "\n--------------------------------------\n";
	cout << "\t Deposit Screen \n";
	cout << "--------------------------------------\n";
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);

	stClient Client;
	string AccountNumber;
	while (!FindClientByAccountNumber(AccountNumber, VClients, Client))
	{
		cout << "\n Client With Account Number (" << AccountNumber << ") NOT found !\n";
		AccountNumber = ReadClientAccountNumber();
	}
	PrintClientData(Client);

	double Amount = 0;
	cout << "\n Enter Deposit Amount ? ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, VClients);
}

void showWithdrawScreen()
{
	cout << "\n--------------------------------------\n";
	cout << "\t Withdraw Screen \n";
	cout << "--------------------------------------\n";
	vector <stClient> VClients = LoadClientDataFromFile(ClientFile);

	stClient Client;
	string AccountNumber;
	while (!FindClientByAccountNumber(AccountNumber, VClients, Client))
	{
		cout << "\n Client With Account Number (" << AccountNumber << ") NOT found !\n";
		AccountNumber = ReadClientAccountNumber();
	}
	PrintClientData(Client);

	double Amount = 0;
	cout << "\n Enter Deposit Amount ? ";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "\nAmount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance;
		cout << "Please Enter another Amount? ";
		cin >> Amount;
	}
	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, VClients);
}

void ShowTotalBalancesScreen()
{
	ShowTotalBalances();
}

void ShowExit()
{
	cout << "--------------------------------------\n";
	cout << "\t Program Ends :-) \n";
	cout << "--------------------------------------\n";
	system("pause");
}

short ReadTransactionOption()
{
	short choice = 0;
	cout << "Choice What Do You Want To Do [ 1 To 4 ] ? \n ";
	cin >> choice;
	return choice;
}

void GoBackToMainMenu()
{
	cout << "Press any Key To Go Back To The Main Menu ...\n";
	system("pause");
	ShowMainMenu();
}

void GoBackToTransactionMainMenu()
{
	cout << "Press any Key To Go Back To The Transaction Main Menu ...\n";
	system("pause");
	ShowTransactionMenu();
}

void performTransactionOption(entransactionmenue transaction)
{
	switch (transaction)
	{
	case entransactionmenue::Deposit:
		system("cls");
		showDepositScreen();
		GoBackToTransactionMainMenu();
		break;

	case entransactionmenue::Withdraw:
		system("cls");
		showWithdrawScreen();
		GoBackToTransactionMainMenu();
		break;

	case entransactionmenue::TotalBalances:
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionMainMenu();
		break;

	case entransactionmenue::MainMenu:
		system("cls");
		ShowMainMenu();
		break;
	}
}

void ShowTransactionMenu()
{
	system("cls");
	cout << "============================================\n";
	cout << "\t\t Transaction Menu Screen \n";
	cout << "============================================\n";
	cout << "\t [1] Deposit.\n";
	cout << "\t [2] Withdraw.\n";
	cout << "\t [3] Total Balances.\n";
	cout << "\t [4] Main Menu.\n";
	cout << "============================================\n";
	performTransactionOption((entransactionmenue)ReadTransactionOption());
}

short ReadMainMenuOption()
{
	short choice = 0;
	cout << "Choice What Do You Want To Do [ 1 To 7 ] ? \n ";
	cin >> choice;
	return choice;
}

void performMainMenuOption(enShowMenu MainMenuOption)
{
	switch (MainMenuOption)
	{
	case enShowMenu::ShowClient:
		system("cls");
		showAllClientData();
		GoBackToMainMenu();
		break;

	case enShowMenu::AddNewClient:
		system("cls");
		ShowAddNewClient2();
		break;
	case enShowMenu::DeleteClient:
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenu();
		break;
	case enShowMenu::UpdateClientInfo:
		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenu();
		break;
	case enShowMenu::FindClient:
		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenu();
		break;
	case enShowMenu::Transactions:
		system("cls");
		ShowTransactionMenu();
		break;

	case enShowMenu::Exit:
		system("cls");
		ShowExit();
		GoBackToMainMenu();
		break;
	}
}

void ShowMainMenu()
{
	system("cls");
	cout << "============================================\n";
	cout << "\t\t Main Menu Screen \n";
	cout << "============================================\n";
	cout << "\t\t [1] Show Client List.\n";
	cout << "\t\t [2] Add New Client.\n";
	cout << "\t\t [3] Delete Client.\n";
	cout << "\t\t [4] Update Client Info.\n";
	cout << "\t\t [5] Find Client.\n";
	cout << "\t\t [6] Transactions.\n";
	cout << "\t\t [7] Exit.\n";
	cout << "============================================\n";
	performMainMenuOption((enShowMenu)ReadMainMenuOption());
}

int main()
{
	ShowMainMenu();
	system("pause");
	return 0;
}

