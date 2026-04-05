#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

enum enMainMenu {ShowClientList = 1, AddClient = 2
    , DeleteClient = 3, UpdateClient = 4
    , FindClient = 5, ShowTransactionsMenu = 6, Exit = 7
};

enum enTransactions {Deposit = 1, Withdraw = 2
    , TotalBalance = 3, MainMenu = 4};

const string FileName = "Clients.txt";

void ShowMainMenu();
void ShowTransactionsMenue();

struct stClientData
{
        string AccountNumber;
        string PinCode;
        string Name;
        string PhoneNumber;
        int AccountBalance;
        bool MarkForDelete = false;
        bool ExistBefore = false;
};

void GoBacktoMainMenu()
{
    cout << "\nPress 'Enter' to return to the Main Menu...";
    cin.ignore();
    cin.get();
    ShowMainMenu();
}

void GoBackToTransactionsMenu()
{
    cout << "\nPress 'Enter' to return to the Transactions Menu...";
    cin.ignore();
    cin.get();
    ShowTransactionsMenue();
}

vector <string> Split(string S1, string Delima)
{
        int pos = 0;
        string sWord;

        vector <string> vWordsInString;

        while ((pos = S1.find(Delima)) != std::string::npos)
        {
                sWord = S1.substr(0, pos);
                if (sWord != "")
                {
                        vWordsInString.push_back(sWord);
                }
                S1.erase(0, pos + Delima.length());
        }

        if (S1 != "")
        {
                vWordsInString.push_back(S1);
        }
        return vWordsInString;
}

stClientData ConvertLineToRecord(string Line, string Seperator = "#//#")
{
        stClientData ClientData;
        vector <string> vClientData;

        vClientData = Split(Line, Seperator);

        ClientData.AccountNumber = vClientData[0];
        ClientData.PinCode = vClientData[1];
        ClientData.Name = vClientData[2];
        ClientData.PhoneNumber = vClientData[3];
        ClientData.AccountBalance = stod(vClientData[4]);

        return ClientData;
}

string ConvertRecordToLine(stClientData ClientData, string Seperator = "#//#")
{
        string stClientRecord = "";

        stClientRecord += ClientData.AccountNumber + Seperator;
        stClientRecord += ClientData.PinCode + Seperator;
        stClientRecord += ClientData.Name + Seperator;
        stClientRecord += ClientData.PhoneNumber + Seperator;
        stClientRecord += to_string(ClientData.AccountBalance);

        return stClientRecord;
}

vector<stClientData> LoadClientsDataFromFile(string FileName)
{
        vector<stClientData> vClients;

        fstream MyFile;
        MyFile.open(FileName, ios::in);

        if(MyFile.is_open())
        {
                string Line;
                stClientData Client;
                while(getline(MyFile, Line))
                {
                        Client = ConvertLineToRecord(Line);

                        vClients.push_back(Client);
                }
        }
        MyFile.close();

        return vClients;
}

vector <stClientData> SaveVectorToFile(string FileName, vector <stClientData> vClients)
{
        fstream MyFile;
        MyFile.open(FileName, ios::out);

        string Line;

        if(MyFile.is_open())
        {
                for(stClientData &C : vClients)
                {
                        if (C.MarkForDelete == false)
                        {
                                Line = ConvertRecordToLine(C);
                                MyFile << Line << endl;
                        }
                }
                MyFile.close();
        }
        return vClients;
}

bool FindClientByAccountNumber(string WantedAccNum, stClientData &Client, vector<stClientData> vClients)
{
        for (stClientData &C : vClients)
        {
                if (C.AccountNumber == WantedAccNum)
                {
                        Client = C;
                        return true;
                }
        }
        return false;
}

void PrintClientCard(stClientData ClientData)
{
        cout << "\n\nThe following is the extracted client record\n";
        cout << "\nAccount Number : " << ClientData.AccountNumber;
        cout << "\nPin Code       : " << ClientData.PinCode;
        cout << "\nName           : " << ClientData.Name;
        cout << "\nPhone          : " << ClientData.PhoneNumber;
        cout << "\nAccout Balance   : " << ClientData.AccountBalance;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
    vector <stClientData> vClients;

    fstream MyFile;
    MyFile.open(FileName, ios::in);

    if(MyFile.is_open())
    {
        string Line;
        stClientData Client;

        while(getline(MyFile, Line))
        {
            Client = ConvertLineToRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }
        MyFile.close();
    }

    return false;
}

stClientData ReadNewClient()
{
    stClientData Client;
    cout << "Enter Account Number: ";
    getline(cin >> ws, Client.AccountNumber);

    while(ClientExistsByAccountNumber(Client.AccountNumber, FileName))
    {
        cout << "\nClient with [" << Client.AccountNumber << "] already exists, enter another Account Number";
        getline(cin >> ws, Client.AccountNumber);
    }

    cout << "Enter Pin Code: ";
    getline(cin, Client.PinCode);

    cout << "Enter Name: ";
    getline(cin, Client.Name);
        
    cout << "Enter Phone: ";
    getline(cin, Client.PhoneNumber);
                
    cout << "Enter account Balance: ";
    cin >> Client.AccountBalance;

    return Client;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
        fstream MyFile;

        MyFile.open(FileName, ios::out | ios::app);

        if(MyFile.is_open())
        {
            MyFile << stDataLine << endl;
        }
        
        MyFile.close();
}

void PrintClientRecord(stClientData Client)
{
        cout << "| " << left << setw(15) << Client.AccountNumber;
        cout << "| " << left << setw(10) << Client.PinCode;
        cout << "| " << left << setw(40) << Client.Name;
        cout << "| " << left << setw(12) << Client.PhoneNumber;
        cout << "| " << left << setw(15) << Client.AccountBalance;
}

void PrintAllClients(vector<stClientData> vClients)
{
        cout << "\n\t\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)";
        cout << "\n_________________________________________________________________________________________________\n";

        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(40) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(15) << "Balance";

        cout << "\n_________________________________________________________________________________________________\n";

        for (stClientData &Client : vClients)
        {
                PrintClientRecord(Client);
                cout << endl;
        }
        cout << endl;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <stClientData> & vClients)
{
        for (stClientData &C : vClients)
        {
                if (C.AccountNumber == AccountNumber)
                {
                        C.MarkForDelete = true;
                        return true;
                }
        }
        return false;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <stClientData> &vClients)
{
    stClientData Client;
    char Ansewr = 'n';

    if (FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        PrintClientCard(Client);

        cout << "\n\nAre you suer you want to delete this client? y/n\n";
        cin >> Ansewr;
        if (Ansewr == 'y' || Ansewr == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveVectorToFile(FileName, vClients);

            //refresh vClients after Deleting
            vClients = LoadClientsDataFromFile(FileName);

            cout << "\n\nClient Deleted successfully.";
            return true;
            }
        }
    else
    {
        cout << "\n Client with Account Number(" << AccountNumber << ") Was Not Found\n";
        return false;
    }
    return false;
}

string ReadClientAccountNumber()
{
    string S1 = "";
    cout << "Please Enter Acount  Number: ";
    getline(cin >> ws, S1);
    return S1;
}

stClientData ChangeClientRecord(string AccountNumber)
{
        stClientData Client;

        Client.AccountNumber = AccountNumber;

        cout << "Enter Pin Code: ";
        getline(cin >> ws, Client.PinCode);

        cout << "Enter Name: ";
        getline(cin, Client.Name);
        
        cout << "Enter Phone: ";
        getline(cin, Client.PhoneNumber);
                
        cout << "Enter account Balance: ";
        cin >> Client.AccountBalance;

        return Client;
}

bool UpdateClietnByAccountNumber(string AccountNumber, vector <stClientData> &vClients)
{
    stClientData Client;
    char answer = 'n';

    if (FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        PrintClientCard(Client);

        cout << "\nAre you sure you want to update this client? y/n ? ";
        cin >> answer;
        if (tolower(answer) == 'y')
        {
            for(stClientData &C: vClients)
            {
                if(C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveVectorToFile(FileName, vClients);
            cout << "Client Updated successfully";
            return true;
        }
    }

        else
        {
                cout << "\n Client with Account Number(" << AccountNumber << ") Was Not Found";
                return false;
        }

    return false;
}

void AddNewClient()
{
    stClientData Client;
    Client = ReadNewClient();
    AddDataLineToFile(FileName, ConvertRecordToLine(Client));
}

void AddNewClients()
{
    char AddMore = 'n';
    do 
    {
        system("clear");

        AddNewClient();
        cout << "\nClient Added Successfully, do you want to Add more Clients? y/n";
        cin >> AddMore;

    }while(toupper(AddMore) == 'Y');
}

void ShowAllClientScreen()
{
    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);

    cout << "\n\t\t\t\t\t\tClient List (" << vClients.size() << ") Client(s)";
    cout << "\n_________________________________________________________________________________________________\n";

    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(15) << "Balance";
    cout << "\n_________________________________________________________________________________________________\n";

    if (vClients.size() == 0)
        cout << "\t\t\tNo Client available In the system";
    else
    {
        for (stClientData &Client : vClients)
        {
            PrintClientRecord(Client);
            cout << endl;
        }
    }
    cout << "\n_________________________________________________________________________________________________\n";
}

void ShowAddNewClientsScreen()
{
    cout << "\n______________________________";
    cout << "\tAdd new Clients Screen";
    cout << "\n______________________________";

    AddNewClients();
}

void ShowDleleteClientScreen()
{
    cout << "\n______________________________";
    cout << "\tDelete Clients Screen";
    cout << "\n______________________________";   

    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateClientScreen()
{
    cout << "\n______________________________";
    cout << "\tUpdate Clients Screen";
    cout << "\n______________________________"; 
    
    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClietnByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen()
{
    cout << "\n______________________________";
    cout << "\nFind Clients Screen";
    cout << "\n______________________________"; 
    
    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);
    stClientData Client;
    string AccountNumber = ReadClientAccountNumber();
    if(FindClientByAccountNumber(AccountNumber, Client, vClients))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number[" << AccountNumber << "] was Not Fount!";
}

void ShowEndScreen()
{
    cout << "\n______________________________";
    cout << "\nProgram Ends";
    cout << "\n______________________________"; 
}

void PerfromMainMenuOption(enMainMenu MainMenuOption)
{
    switch (MainMenuOption)
    {
    case enMainMenu::ShowClientList:
    {
        system("clear");
        ShowAllClientScreen();
        GoBacktoMainMenu();
        break;
    }

    case enMainMenu::AddClient:
    {
        system("clear");
        ShowAddNewClientsScreen();
        GoBacktoMainMenu();
        break;
    }

    case enMainMenu::DeleteClient:
    {
        system("clear");
        ShowDleleteClientScreen();
        GoBacktoMainMenu();
        break;
    }

    case enMainMenu::UpdateClient:
    {
        system("clear");
        ShowUpdateClientScreen();
        GoBacktoMainMenu();
        break;
    }

    case enMainMenu::FindClient:
    {
        system("clear");
        ShowFindClientScreen();
        GoBacktoMainMenu();
        break;
    }
    
    case enMainMenu::ShowTransactionsMenu:
    {
        system("clear");
        ShowTransactionsMenue();
        break;
    }

    case enMainMenu::Exit:
    {
        system("clear");
        ShowEndScreen();
        break;
    }

    default:
        break;
    }
}

bool DepositBalancetoClientByAccountNumber(string AccountNumber, double Amount, vector <stClientData> vClients)
{
    char answer = 'n';

    cout << "\nAre you sure you want to perform this transaction? y/n\n";
    cin >> answer;

    if (answer == 'y' || answer == 'Y')
    {
        for(stClientData &C : vClients)
        {
            if (C.AccountNumber == AccountNumber)
            {
                C.AccountBalance += Amount;
                SaveVectorToFile(FileName, vClients);
                cout << "\n\nDone Successfully. New Balance is: " << C.AccountBalance;

                return true;
            }

        }

        return false;
    }
    return false;
}

void PrintClientRecordBalaneLine(stClientData Client)
{
    cout << "| " << left << setw(15) << Client.PhoneNumber;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.AccountBalance;

    cout << "\n_________________________________________________________________________________________________\n";   
}

void ShowDepositScreen()
{
    cout << "\n---------------------------------";
    cout << "\n\tDeposit Screen";
    cout << "\n---------------------------------\n";
    
    stClientData Client;

    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);
    string AccountNumber = ReadClientAccountNumber();

    while(!FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        cout << "\nClient with[" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    double amount = 0;
    cout << "\nPlease enter deposit amount: ";
    cin >> amount;

    DepositBalancetoClientByAccountNumber(AccountNumber, amount, vClients);
}

void ShowWithDrawScreen()
{
    cout << "\n---------------------------------";
    cout << "\n\tWithDraw Screen";
    cout << "\n---------------------------------\n";
    
    stClientData Client;

    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);
    string AccountNumber = ReadClientAccountNumber();

    while(!FindClientByAccountNumber(AccountNumber, Client, vClients))
    {
        cout << "\nClient with[" << AccountNumber << "] does not exist.\n";
        AccountNumber = ReadClientAccountNumber();
    }

    PrintClientCard(Client);

    double amount = 0;
    cout << "\nPlease enter WithDraw amount: ";
    cin >> amount;

    //Validate Taht the amount does not exceeds the balance
    while(amount > Client.AccountBalance)
    {
        cout << "\nAmount Exceeds the balance, you can withdraw up to: " << Client.AccountNumber;
        cout << "\nPlease enter WithDraw amount: ";
        cin >> amount;
    }

    DepositBalancetoClientByAccountNumber(AccountNumber, amount * -1, vClients);
}

void ShowTotalBalanceScreen()
{
    vector <stClientData> vClients = LoadClientsDataFromFile(FileName);

    cout << "\n\t\t\t\t\tBalances List (" << vClients.size() << ") Client(s)";
    cout << "\n_________________________________________________________________________________________________\n";

    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Account Name";
    cout << "| " << left << setw(12) << "Balnce";

    cout << "\n_________________________________________________________________________________________________\n";

    double TotalBalances = 0;

    if(vClients.size() == 0)
    {
        cout << "\t\t\tNo Clients available In the System";
    }
    else
    {
        for (stClientData Client : vClients)
        {
            PrintClientRecordBalaneLine(Client);

            TotalBalances += Client.AccountBalance;

            cout << endl;
        }

    }
    cout << "\n_________________________________________________________________________________________________\n";
    cout << "\t\t\t\t\t Total Balances = " << TotalBalances;
}

void PerfromTransactionsMenuOption(enTransactions TransactionsMenuOption)
{
    switch (TransactionsMenuOption)
    {
    case enTransactions::Deposit:
    {
        system("clear");
        ShowDepositScreen();
        GoBackToTransactionsMenu();
        break;
    }

    case enTransactions::Withdraw:
    {
        system("clear");
        ShowWithDrawScreen();
        GoBackToTransactionsMenu();
        break;
    }

    case enTransactions::TotalBalance:
    {
        system("clear");
        ShowTotalBalanceScreen();
        GoBackToTransactionsMenu();
        break;
    }

    case enTransactions::MainMenu:
    {
        GoBacktoMainMenu();
        break;
    }
    
    default:
    ShowTransactionsMenue();
        break;
    }
}

short ReadMainMenuOptions()
{
    cout << "Choose what do you want to do? [1 to 7]\n";
    short choice = 0;
    cin >> choice;

    return choice;
}

short ReadTrancationsMenuOption()
{
    cout << "Choose what do you want to do? [1 to 4]\n";
    short choice = 0;
    cin >> choice;

    return choice;
}

void ShowMainMenu()
{
    system("clear");
    cout << "=============================================================\n";
    cout << "\t\t\tMain Menu Screen\n";
    cout << "=============================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add a New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transactions.\n";
    cout << "\t[7] Exit.\n";

    cout << "=============================================================\n";
    PerfromMainMenuOption((enMainMenu) ReadMainMenuOptions());
}

void ShowTransactionsMenue()
{
    system("clear");
    cout << "=============================================================\n";
    cout << "\t\t\tTransactions Menu Screen\n";
    cout << "=============================================================\n";  
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n"; 
    cout << "\t[4] Back to Main Menu.\n";
    cout << "=============================================================\n";  
    PerfromTransactionsMenuOption((enTransactions) ReadTrancationsMenuOption());
}

int main()
{
    ShowMainMenu();

    return 0;
}