#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<iomanip>

using namespace std;

const string FileClientName = "MyFile.txt";

const string FileUsersName = "Users.txt";
 

void ResetScreen()
{
	system("color 0F");
	system("cls");
}

string ReadClientAccountNumber()
{
	string AccountNumber;
	cout << "\nPlease enter AccountNumber?";
	cin >> AccountNumber;

	return AccountNumber;
}

enum enMainMenueScreen{ ShowClientList=1, AddNewClient=2, DeleteClient=3, UpdateClient=4, FindClient=5,Transactions=6,ManageUsers=7,eExte=8};

enum enPermissions {
	PermissinonAlle = -1,
	PermissinonShowList = 1,
	PermissinonAddNew = 2,
	PermissinonDelete = 4,
	PermissinonUpdate = 8,
	PermissinonFind = 16,
	PermissinonTransactions = 32,
	PermissinonManage = 64
};

enum  enManageUsersManueOptiond
{
	List = 1,
	AddNew = 2,
	Delete = 3,
	Update = 4,
	Find = 5,
	Manage = 6
};

enum  enTransactions
{
	Deposit = 1,
	Withdeaw = 2,
	TotalBalances = 3,
	MainMenue = 4
};



void ShowMainMenue();
void ShowTransactionsManiScreen();
void ShowManageUsersManiScreen();
void Login();
bool CheckAccessPermission(enPermissions);
void ShowAccessDeniedessage();


struct stClient
{
	string Accouct;
	string  PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};

struct stUsers
{
	string UsersName;
	string Password;
	int Permissions;
	bool Maker = false;
};


stUsers CurrentUser;



vector<string> SplitString(string S1, string delim)
{

	vector<string>vString;

	short pos = 0;
	string sWord;
	while ((pos = S1.find(delim)) != std::string::npos)
	{
		sWord = S1.substr(0, pos);

		if (sWord != "")
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + delim.length());

	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

string ConvertRecordToLine(stClient Clinet, string Seperator = "#//#")
{
	string StrClinet = "";

	StrClinet += Clinet.Accouct + Seperator;
	StrClinet += Clinet.PinCode + Seperator;
	StrClinet += Clinet.Name + Seperator;
	StrClinet += Clinet.Phone + Seperator;
	StrClinet += to_string(Clinet.AccountBalance) + Seperator;

	return StrClinet;

}
string ConverUsersRecordToLine(stUsers Users, string Seperator = "#//#")
{
	string Clien = "";
	Clien = Users.UsersName + Seperator;
	Clien += Users.Password + Seperator;
	Clien += to_string(Users.Permissions);

	return Clien;
}


stUsers ConvertLinetoUsersRecord(string SringClinet, string Seperator = "#//#")
{
	stUsers Users;
	vector<string>vUsers;
	vUsers = SplitString(SringClinet, Seperator);

	Users.UsersName = vUsers[0];
	Users.Password = vUsers[1];
	Users.Permissions = stod(vUsers[2]);
	return Users;
}
stClient ConvertLinetoRecord(string SringClinet, string Seperator = "#//#")
{
	stClient stClient;
	vector<string>vClient;
	vClient = SplitString(SringClinet, Seperator);

	stClient.Accouct = vClient[0];
	stClient.PinCode = vClient[1];
	stClient.Name = vClient[2];
	stClient.Phone = vClient[3];
	stClient.AccountBalance = stod(vClient[4]);
	return stClient;
}

vector <stClient>  SaveClientDataToFile(string FileClientName, vector <stClient>& vClient)
{
	fstream MyFile;
	string Lien = "";
	MyFile.open(FileClientName, ios::out);

	if (MyFile.is_open())
	{
		for (stClient& C : vClient)
		{
			if (C.MarkForDelete == false)
			{
				Lien = ConvertRecordToLine(C);
				MyFile << Lien << endl;
			}
		}
		MyFile.close();
	}
	return vClient;
}
vector <stUsers>  SaveClientDataToFile(string FileClientName, vector <stUsers> vUsers)
{
	fstream MyFile;
	string Lien = "";
	MyFile.open(FileClientName, ios::out);

	if (MyFile.is_open())
	{
		for (stUsers& U : vUsers)
		{
			if (U.Maker == false)
			{
				Lien = ConverUsersRecordToLine(U);
				MyFile << Lien << endl;
			}
		}
		MyFile.close();
	}
	return vUsers;
}


vector<stClient> LoadCleintsDataFromFile(string FileName)
{
	fstream MyFile;

	vector<stClient>vClient;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		stClient Clinet;

		while (getline(MyFile >> ws, Line))
		{
			Clinet = ConvertLinetoRecord(Line);
			vClient.push_back(Clinet);
		}
		MyFile.close();

	}

	return vClient;
}
vector<stUsers> LoadUsersDataFromFile(string FileName)
{
	fstream MyFile;

	vector<stUsers>vUsers;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		stUsers Users;

		while (getline(MyFile >> ws, Line))
		{
			Users = ConvertLinetoUsersRecord(Line);
			vUsers.push_back(Users);
		}
		MyFile.close();

	}

	return vUsers;
}

bool LoadUserInfo(stUsers& Users, string Name, string Password)
{
	vector<stUsers>vUsers = LoadUsersDataFromFile(FileUsersName);

	for (stUsers U : vUsers)
	{
		if (U.UsersName == Name && U.Password == Password)
		{
			Users = U;
			return true;

		}
	}
	return false;
}


bool ClientExistsByAccountNumber(string AccuntNumber, string FileName)
{
	fstream MyFile;

	vector<stClient>vClient;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		stClient Clinet;

		while (getline(MyFile >> ws, Line))
		{
			Clinet = ConvertLinetoRecord(Line);
			if (Clinet.Accouct == AccuntNumber)
			{
				MyFile.close();
				return true;
			}
			vClient.push_back(Clinet);
		}
		MyFile.close();

	}

	return false;
}
bool UsersExistsByUsersName(string UsersName, string FileName)
{
	fstream MyFile;

	vector<stUsers>vUsers;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		stUsers Users;

		while (getline(MyFile >> ws, Line))
		{
			Users = ConvertLinetoUsersRecord(Line);
			if (Users.UsersName == UsersName)
			{
				MyFile.close();
				return true;
			}
			vUsers.push_back(Users);
		}
		MyFile.close();

	}

	return false;
}



void PrintClientRecord(stClient Client)
{
	cout << endl;
	cout << " | " << left << setw(15) << Client.Accouct;
	cout << " | " << left << setw(14) << Client.PinCode;
	cout << " | " << left << setw(32) << Client.Name;
	cout << " | " << left << setw(14) << Client.Phone;
	cout << " | " << left << setw(14) << Client.AccountBalance;
}
void PrintAllClientsData(vector<stClient> vClients)
{
	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n" << endl;

	cout << " | " << left << setw(15) << "Account Number";
	cout << " | " << left << setw(14) << "Pin Code";
	cout << " | " << left << setw(32) << "Client Name";
	cout << " | " << left << setw(14) << "Phone";
	cout << " | " << left << setw(14) << "Balance";

	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n";

	for (stClient Client : vClients)
	{
		PrintClientRecord(Client);
		cout << endl;
	}
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n";

}
void PrintClientCard(stClient Client)
{
	cout << endl;
	cout << "-------------------------------------------------\n";
	cout << "Account Number :" << Client.Accouct << endl;
	cout << "Pin Code       :" << Client.PinCode << endl;
	cout << "Client Name    :" << Client.Name << endl;
	cout << "Phone          :" << Client.Phone << endl;
	cout << "Account Balance:" << Client.AccountBalance << endl;
	cout << "--------------------------------------------------\n";
}
void PreintUsersLine(stUsers Users)
{
	cout << "\n_______________________________________";
	cout << "\nUsersName  : " << Users.UsersName;
	cout << "\nPassword   : " << Users.Password;
	cout << "\nPermissions: " << Users.Permissions;
	cout << "\n_______________________________________\n";
}
void PreintUsersRecordBalanceLine(stUsers Users)
{
	cout << endl;
	cout << " | " << left << setw(32) << Users.UsersName;
	cout << " | " << left << setw(15) << Users.Password;
	cout << " | " << left << setw(14) << Users.Permissions;
}
void PreintClientRecordBalanceLine(stClient Client)
{
	cout << endl;
	cout << " | " << left << setw(15) << Client.Accouct;
	cout << " | " << left << setw(32) << Client.Name;
	cout << " | " << left << setw(14) << Client.AccountBalance;
}

void ShowListUsersScreen()
{
	vector<stUsers>vUsers = LoadUsersDataFromFile(FileUsersName);

	ResetScreen();
	cout << "\n\t\t\t\t\tUsers List (" << vUsers.size() << ") Users(s).";
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n" << endl;

	cout << " | " << left << setw(32) << "Users Name";
	cout << " | " << left << setw(15) << "Password";
	cout << " | " << left << setw(14) << "Permissions";
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n";

	if (vUsers.size() == 0)
	{
		return;
	}
	else
	{
		for (stUsers Users : vUsers)
		{
			PreintUsersRecordBalanceLine(Users);
		}
	}
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n";
}
void ShowClientListScreen()
{

	if (!CheckAccessPermission(enPermissions::PermissinonShowList))
	{
		ShowAccessDeniedessage();
		return;
	}

	ResetScreen();
	vector<stClient>vClients = LoadCleintsDataFromFile(FileClientName);
	PrintAllClientsData(vClients);

}

//Add New Client:
stClient ReadNewClitent()
{
	stClient Client;
	 
    cout << "Enter Account Number? ";
	getline(cin >> ws, Client.Accouct);

	//Usage fo std::ws
	if (ClientExistsByAccountNumber(Client.Accouct,FileClientName))
	{
		cout << "Client with ,[" << Client.Accouct << "] already exists, Enter another Account Number? ";
		getline(cin >> ws, Client.Accouct);
	}
	cout << "Enter PinCode? ";
	getline(cin, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccuntBalance? ";
	cin >> Client.AccountBalance;

	return Client;
}
void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream Myfile;

	Myfile.open(FileName, ios::out | ios::app);

	if (Myfile.is_open())
	{
		Myfile << stDataLine << endl;
	}
	Myfile.close();
}
void AddNewClien()
{
	vector<stClient> vClient =LoadCleintsDataFromFile(FileClientName);
	stClient Client = ReadNewClitent();

	AddDataLineToFile(FileClientName, ConvertRecordToLine(Client));

}
void AddCline()
{
	char AddMore = 'Y';
	do
	{
		//system("cls");
		cout << "Adding New Clinet:\n\n";

		AddNewClien();

		cout << "\nClient Added Successfully, do you want ti add mire clients? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');

}
void ShowAddNewClientsScreen()
{
	if (!CheckAccessPermission(enPermissions::PermissinonAddNew))
	{
		ShowAccessDeniedessage();
		return;
	}

	ResetScreen();
	cout << "-----------------------------------\n";
	cout << "\tAdd New Client Screen\n";
	cout << "-----------------------------------\n";
	AddCline();
}

//Find CLients
bool FindClientByAccuntNumber(stClient& Client, string AccountNumber, vector<stClient>& vClient)
{

	for (stClient& C : vClient)
	{
		if (C.Accouct == AccountNumber)
		{
			Client = C;

			return true;
		}
	}
	return false;
}
void ShowFindClientScreen()
{
	if (!CheckAccessPermission(enPermissions::PermissinonFind))
	{
		ShowAccessDeniedessage();
		return;
	}

	ResetScreen();
	cout << "--------------------------\n";
	cout << "\tFind Client Screen\n";
	cout << "--------------------------\n";

	stClient  Client;
	vector<stClient>vClient = LoadCleintsDataFromFile(FileClientName);

	string AccountNumber = ReadClientAccountNumber();
	if(FindClientByAccuntNumber(Client, AccountNumber,vClient))
	{
		cout << "The following are the Client datails:\n";
		PrintClientCard(Client);
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") Not Found!" << endl;
	}

}

//Delete Clients
bool MarkClientForDeleteByAccounyNumber(string AccountNumber, vector<stClient>& vClient)
{
	for (stClient& C : vClient)
	{
		if (AccountNumber == C.Accouct)
		{
			C.MarkForDelete = true;
			return true;
		}
	}

	return false;
}
bool DeleteClientByAccountNumber(string AccountNumber, vector<stClient>& vClient)
{

	stClient Client;
	char Answer = 'n';
	if (FindClientByAccuntNumber(Client, AccountNumber, vClient))
	{

		PrintClientCard(Client);

		cout << "\n\nArq you sure you want delete this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientForDeleteByAccounyNumber(AccountNumber, vClient);
			SaveClientDataToFile(FileClientName, vClient);

			vClient = LoadCleintsDataFromFile(FileClientName);

			cout << "\n\nClient Deleted Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!" << endl;
		return false;
	}

}
void ShowDeletClientScreen()
{
	if (!CheckAccessPermission(enPermissions::PermissinonDelete))
	{
		ShowAccessDeniedessage();
		return;
	}

	ResetScreen();
	cout << "---------------------------------\n";
	cout << "\tdelete Client Screen\n";
	cout << "----------------------------------\n";
	vector<stClient> vClient = LoadCleintsDataFromFile(FileClientName);
	string AccountNumber =ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClient);
}

//Update Clients
stClient ChangeClientRecord(string AccountNumber)
{
	stClient Client;

	Client.Accouct = AccountNumber;
	//cout << "Enter Account Number? ";
	////Usage fo std::ws
	//getline(cin >> ws, Client.Accouct);

	cout << "Enter PinCode? ";
	getline(cin >> ws, Client.PinCode);

	cout << "Enter Name? ";
	getline(cin, Client.Name);

	cout << "Enter Phone? ";
	getline(cin, Client.Phone);

	cout << "Enter AccuntBalance? ";
	cin >> Client.AccountBalance;

	return Client;
}
bool UpdataClientByAccountNumber(vector<stClient>& vClient, string AccountNumber)
{
	stClient Client;
	char Answer = 'n';
	if (FindClientByAccuntNumber(Client, AccountNumber, vClient))
	{

		PrintClientCard(Client);

		cout << "\n\nArq you sure you want update this client? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{

			for (stClient & C : vClient)
			{
				if (C.Accouct == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveClientDataToFile(FileClientName, vClient);

			vClient = LoadCleintsDataFromFile(FileClientName);

			cout << "\n\nClient Update Successfully.";
			return true;
		}
	}
	else
	{
		cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!" << endl;
		return false;
	}

}
void ShowUpdataClientScreen()
{

	if (!CheckAccessPermission(enPermissions::PermissinonUpdate))
	{
		ShowAccessDeniedessage();
		return;
	}
	ResetScreen();
	cout << "---------------------------------\n";
	cout << "\nUpdate Client Screen\n";
	cout << "---------------------------------\n";
	vector<stClient>vClient = LoadCleintsDataFromFile(FileClientName);
	string AccountNumber = ReadClientAccountNumber();
	UpdataClientByAccountNumber(vClient, AccountNumber);
}

short ReadMainMenueOption()
{
	cout << "Cjoose what do you Want to do? [1 to 8]?";
	short Choice=0;
	cin >> Choice;
	return Choice;
}

short ReadMainMenueTr()
{
	cout << "Cjoose what do you Want to do? [1 to 4]?";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}
short ReadManageUsers()
{
	cout << "Choose what do you Want to do? [1 to 6]?";
	short Choice = 0;
	cin >> Choice;
	return Choice;
}
string ReadUsersName()
{
	cout << "\nPleass Enter Name: ";
	string name;
	cin >> name;
	return name;
}
bool Access(string as)
{
	return (as == "Y" || as == "y");
}
int ReadPermissionToSet()
{
	int PermissionSum = 0;
	string access = "Y";

	cout << "\nDy you want to give full access y/n? ";
	cin >> access;
	if (Access(access))
	{
		PermissionSum = -1;
	}

	cout << "\nshow Client? y/n ";
	getline(cin >> ws, access);
	if (Access(access))
	{
		PermissionSum = enPermissions::PermissinonShowList;
	}

	cout << "\nAdd Nwe Client? y/n ";
	getline(cin, access);
	if (Access(access))
	{
		PermissionSum += enPermissions::PermissinonAddNew;
	}

	cout << "\nDelete Client? y/n ";
	getline(cin, access);
	if (Access(access))
	{
		PermissionSum += enPermissions::PermissinonDelete;
	}

	cout << "\nUpdate Client? y/n ";
	getline(cin, access);
	if (Access(access))
	{
		PermissionSum += enPermissions::PermissinonUpdate;
	}
	cout << "\nFind Client? y/n ";
	getline(cin, access);
	if (Access(access))
	{
		PermissionSum += enPermissions::PermissinonFind;
	}

	cout << "\nTransactions? y/n ";
	getline(cin, access);
	if (Access(access))
	{
		PermissionSum += enPermissions::PermissinonTransactions;
	}

	cout << "\nManage Users? y/n ";
	getline(cin, access);
	if (Access(access))
	{
		PermissionSum += enPermissions::PermissinonManage;
	}

	return PermissionSum;
}


void GoBackToManageUsersMenue()
{
	cout << "\n\nPress any key to go back to Main Menue..";
	system("pause");
	ShowManageUsersManiScreen();
}
void GoBackToTrabsactionsMenue()
{
	cout << "\n\nPress any key to go back to Main Menue..";
	system("pause");
	ShowTransactionsManiScreen();
}
void GoBackToMainMenue()
{
	cout << "\n\nPress any key to go back to Main Menue..";
	system("pause");
	ShowMainMenue();
}

void ShowExitScreen()
{
	ResetScreen();
	cout << "---------------------------------\n";
	cout << "\tProgram Ends :-)\n";
	cout << "---------------------------------\n";
}
void ShowAccessDeniedessage()
{
	ResetScreen();
	cout << "\n------------------------------------------\n";
	cout << "Access Denied, \nYou dont Have Permission To Do this,\nPleasse Conact Your Admin.\n ";
	cout << "\n------------------------------------------\n";
}


//TransactionsMani

bool DepositBalanceToClientByAccountNumber(string AccountNumber, vector<stClient>& vClient, float Balance)
{ 
	char Answer = 'Y';
	cout << "\n\nArq you sure you want perfrom this trabsaction? y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
 
		for (stClient& C : vClient)
		{
			if (C.Accouct == AccountNumber)
			{
				C.AccountBalance += Balance;
				SaveClientDataToFile(FileClientName, vClient);
				cout << "\n\nDone Successfully New balance is: " << C.AccountBalance;

				return true;
			}
		}
	}

	return false;
}
void ShowDepositScreen()
{
	ResetScreen();
	cout << "---------------------------------\n";
	cout << "\tDeposit Screen\n";
	cout << "---------------------------------\n";


	vector<stClient>vClient = LoadCleintsDataFromFile(FileClientName);
	stClient Client;

	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccuntNumber(Client, AccountNumber, vClient))
	{
		cout << "\nClient with (" << AccountNumber << ") does Not extst." << endl;
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	float Balance = 0;
	cout << "\n\nPlease enter deposit amount? ";
	cin >> Balance;

	DepositBalanceToClientByAccountNumber(AccountNumber, vClient, Balance);

}
void ShowWithdeawScreen()
{
	ResetScreen();
	cout << "---------------------------------\n";
	cout << "\tWithdeaw Screen\n";
	cout << "---------------------------------\n";
 

	vector<stClient>vClient = LoadCleintsDataFromFile(FileClientName);
	stClient Client;

	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccuntNumber(Client, AccountNumber, vClient))
	{
		cout << "\nClient with (" << AccountNumber << ") does Not extst." << endl;
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	float Balance = 0;
	cout << "\n\nPlease enter wtuhdeaw amount? ";
	cin >> Balance;

	while (Balance > Client.AccountBalance)
	{
		cout << "Amount Exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount? ";
		cin >> Balance;
	}
	DepositBalanceToClientByAccountNumber(AccountNumber, vClient, Balance * -1);

}
void ShowTotalBalancesScreen()
{
	vector<stClient>vClient = LoadCleintsDataFromFile(FileClientName);

	ResetScreen();
	cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s).";
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n" << endl;

	cout << " | " << left << setw(15) << "Account Number";
	cout << " | " << left << setw(32) << "Client Name";
	cout << " | " << left << setw(14) << "Balance";
	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n";

	float Amen = 0;
	if (vClient.size() == 0)
	{
		cout << "\t\t\t\tNo Clients Available In the System!";
	}
	else
	{
		for (stClient Client : vClient)
		{
			PreintClientRecordBalanceLine(Client);
			Amen += Client.AccountBalance;
			cout << endl;
		}
	}

	cout << "\n______________________________________________________________________________________";
	cout << "______________________________________________\n";
	cout << "\n\t\t\tTotal Balances = " << Amen << endl;

}

void PerfromTransactionsMenueOption(enTransactions Transactions)
{

	switch (Transactions)
	{
	case enTransactions::Deposit:
	{
		ShowDepositScreen();
		GoBackToTrabsactionsMenue();
		break;
	}
	case enTransactions::Withdeaw:
	{
		ShowWithdeawScreen();
		GoBackToTrabsactionsMenue();
		break;
	}
	case enTransactions::TotalBalances:
	{
		ShowTotalBalancesScreen();
		GoBackToTrabsactionsMenue();
		break;
	}
	case enTransactions::MainMenue:
	{
		ShowMainMenue();
		break;
	} 
	}
}
void ShowTransactionsManiScreen()
{

	if (!CheckAccessPermission(enPermissions::PermissinonTransactions))
	{
		ShowAccessDeniedessage();
		return;
	}

	ResetScreen();
	cout << "=====================================\n";
	cout << "\tTransactions Menue Screen\n";
	cout << "=====================================\n";
	cout << "\t[1] Deposit.\n";		
	cout << "\t[2] Withdeaw.\n";
	cout << "\t[3]  Total Balances.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "=====================================\n";
	PerfromTransactionsMenueOption((enTransactions)ReadMainMenueTr());

}
//--------------//

/// <summary>
///
/// </summary>

stUsers ReadNewUsers()
{
	stUsers Users;
	 

	cout << "Enter Users Name? ";
	getline(cin >> ws, Users.UsersName);

	//Usage fo std::ws
	if (UsersExistsByUsersName(Users.UsersName, FileUsersName))
	{
		cout << "Users with ,[" << Users.UsersName << "] already exists, Enter another Users Name? ";
		getline(cin >> ws, Users.UsersName);
	}
	cout << "Enter Password? ";
	getline(cin, Users.Password);

	Users.Permissions = ReadPermissionToSet();
	
	return Users;

}

void AddNweUsers()
{
	stUsers Users;
	Users = ReadNewUsers();
	AddDataLineToFile(FileUsersName, ConverUsersRecordToLine(Users));
}
void ShowAddNewUsersScreen()
{
	ResetScreen();
	cout << "\n_______________________________________\n";
	cout << "\tAdd New Users Manage Screen.\n";
	cout << "_______________________________________\n";

	char AddMore = 'Y';
	do
	{
		//system("cls");
		cout << "Adding New Clinet:\n\n";

		AddNweUsers();
		cout << "\nUsers Added Successfully, do you want ti add mire Users? ";
		cin >> AddMore;
	} while (toupper(AddMore) == 'Y');

}

bool CheckAccessPermission(enPermissions ManegnMain)
{
	if (CurrentUser.Permissions == enPermissions::PermissinonAlle)
		return true;

	if ((ManegnMain & CurrentUser.Permissions)==ManegnMain)
		return true;
	else
		return false;

	
}

bool FindUsersByName(stUsers& Users,string UsersNamw, vector<stUsers> vUsers)
{
	for (stUsers U : vUsers)
	{
		if (U.UsersName == UsersNamw)
		{
			Users = U;
			return true;
		}
	}
	return false;
}

bool MaskUsresDelete(stUsers Users, vector<stUsers>& vUsers)
{
	for (stUsers &U : vUsers)
	{
		if (U.UsersName == Users.UsersName)
		{
			U.Maker = true;
			return true;
		}
	}
	return false;
}

void  DeleteUsersNameScreen(string UsersName,vector<stUsers> vUsers)
{
	stUsers Users;
	char As = 'n';
	if (FindUsersByName(Users, UsersName, vUsers))
	{
		PreintUsersLine(Users);
		cout << "\nAre you sure you want update this User? y/n ";
		cin >> As;
		if (As == 'Y' || As =='y')
		{
			MaskUsresDelete(Users, vUsers);
			SaveClientDataToFile(FileUsersName, vUsers);

			vUsers=LoadUsersDataFromFile(FileUsersName);
			cout << "\n\nClient Deleted Successfully.";
		}
	}
	else
	{
		cout << "\nClient with Users Name (" << UsersName << ") is Not Found!" << endl;
	}
	 
}
void ShowDeleteUsersScreen()
{
	ResetScreen();
	cout << "\n_______________________________________\n";
	cout << "\tDelete Users Manage Screen.\n";
	cout << "_______________________________________\n";

	vector<stUsers>vUsers = LoadUsersDataFromFile(FileUsersName);
	string  UsersName = ReadUsersName();
	if (UsersName == "Admin")
	{
		cout << "\n\nPleas Enter Users?";
		GoBackToManageUsersMenue();
	}
	DeleteUsersNameScreen(UsersName, vUsers);


}

stUsers ChangeUsersRecord(string UserName)
{
	stUsers Users;

	cout << "Enter Password? ";
	getline(cin, Users.Password);

	Users.Permissions = ReadPermissionToSet();

	return Users;
}

void ShowUpdateUsersByNameScreen()
{
	vector<stUsers>vUsers = LoadUsersDataFromFile(FileUsersName);
	string UserName = ReadUsersName();

	stUsers Users;
	char Answer = 'n';
	if (FindUsersByName(Users, UserName, vUsers))
	{

		PreintUsersLine(Users);

		cout << "\n\nArq you sure you want update this User? y/n ? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{

			for (stUsers& U : vUsers)
			{
				if (U.UsersName==UserName)
				{
					U = ChangeUsersRecord(UserName);
					break;
				}
			}
			SaveClientDataToFile(FileUsersName, vUsers);

			vUsers = LoadUsersDataFromFile(FileUsersName);

			cout << "\n\nClient Update Successfully.";
		}
	}
}

void  ShowFindUsersScreen()
{
	ResetScreen();
	cout << "--------------------------\n";
	cout << "\tFind Users Screen\n";
	cout << "--------------------------\n";

	stUsers Users;
	vector<stUsers>vUsers = LoadUsersDataFromFile(FileUsersName);

	string UsresName = ReadUsersName();
	if (FindUsersByName(Users, UsresName, vUsers))
	{
		cout << "The following are the Users datails:\n";
		PreintUsersLine(Users);
	}
	else
	{
		cout << "\nUsers with Name (" << UsresName << ") Not Found!" << endl;
	}

}

void PerfromUsersManageMenueOption(enManageUsersManueOptiond ManageUsers)
{

	switch (ManageUsers)
	{
	case enManageUsersManueOptiond::List:
	{
		ShowListUsersScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUsersManueOptiond::AddNew:
	{
		ShowAddNewUsersScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUsersManueOptiond::Delete:
	{
		
		ShowDeleteUsersScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUsersManueOptiond::Update:
	{
		ShowUpdateUsersByNameScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUsersManueOptiond::Find:
	{
		ShowFindUsersScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUsersManueOptiond::Manage:
	{
		ShowMainMenue();
		break;
	}


	}
}

void ShowManageUsersManiScreen()
{

	if (!CheckAccessPermission(enPermissions::PermissinonManage))
	{
		ShowAccessDeniedessage();
		return;
	}

	ResetScreen();
	cout << "=====================================\n";
	cout << "\t\Manage Users Manue Screen\n";
	cout << "=====================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New Users.\n";
	cout << "\t[3] Delete Users.\n";
	cout << "\t[4] Update Users.\n";
	cout << "\t[5] Find Users.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "=====================================\n";
	PerfromUsersManageMenueOption((enManageUsersManueOptiond)ReadManageUsers());

}

void PerfromMainMenueOption(enMainMenueScreen MainMenueScreen)
{
	 
	switch (MainMenueScreen)
	{
	case enMainMenueScreen::ShowClientList:
	{
		ShowClientListScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueScreen::AddNewClient:
	{
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueScreen::DeleteClient:
	{
		ShowDeletClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueScreen::UpdateClient:
	{
		ShowUpdataClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueScreen::FindClient:
	{
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueScreen::Transactions:
	{
		ShowTransactionsManiScreen();
		GoBackToMainMenue();
		break;
	}
	case enMainMenueScreen::ManageUsers:
	{

		ShowManageUsersManiScreen();
		GoBackToMainMenue();
		break;

	}
	case enMainMenueScreen::eExte:
	{
		Login();
	}
	}
}

void ShowMainMenue()
{
	ResetScreen();
	cout << "=====================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "=====================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions.\n";
	cout << "\t[7] Manage Users.\n";
	cout << "\t[8] Logout.\n";
	cout << "=====================================\n";
	PerfromMainMenueOption((enMainMenueScreen)ReadMainMenueOption());
}

void Login()
{
	string UserName;
	string Password;
	bool Pare = false;
	do
	{

		ResetScreen();
		cout << "\n_________________________________";
		cout << "\n\tLogin Screen  ";
		cout << "\n_________________________________";

		if (Pare)
		{
			cout << "\nInvlaid Username/Password!";
		}
		cout << "\nEnter UserName? ";
		cin >> UserName;
		cout << "Enter Password? ";
		cin >> Password;

		Pare = !LoadUserInfo(CurrentUser, UserName, Password);

	} while (Pare);
		 
	ShowMainMenue();
}

int main()
{
	
	Login();
	system("pause>0");
	return 0;
}