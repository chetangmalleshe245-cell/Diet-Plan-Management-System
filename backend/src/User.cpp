#include "../include/User.h"

User::User()
{
    name = "";
    age = 0;
    weight = 0;
    height = 0;
    goal = "";

    username = "";
    password = "";
}

void User::registerUser()
{
    cout << "\n========== USER REGISTRATION ==========\n";

    cin.ignore();

    cout << "Enter Full Name: ";
    getline(cin, name);

    try
    {
        cout << "Enter Age: ";
        cin >> age;

        if(age <= 0)
        {
            throw age;
        }

        cout << "Enter Weight (kg): ";
        cin >> weight;

        if(weight <= 0)
        {
            throw weight;
        }

        cout << "Enter Height (m): ";
        cin >> height;

        if(height <= 0)
        {
            throw height;
        }
    }
    catch(int)
    {
        cout << "\nInvalid Age Entered!\n";

        exit(0);
    }
    catch(float)
    {
        cout << "\nInvalid Weight/Height Entered!\n";

        exit(0);
    }

    cin.ignore();

    cout << "Enter Fitness Goal: ";
    getline(cin, goal);

    cout << "Create Username: ";
    getline(cin, username);

    cout << "Create Password: ";
    getline(cin, password);
}

void User::saveToFile()
{
    ofstream file;

    file.open("../../data/users.txt", ios::app);

    if(file.is_open())
    {
        file << name << "|"
             << age << "|"
             << weight << "|"
             << height << "|"
             << goal << "|"
             << username << "|"
             << password << endl;

        file.close();

        cout << "\nUser Registered Successfully!\n";
    }
    else
    {
        cout << "\nError Opening File!\n";
    }
}

bool User::loginUser()
{
    string inputUsername;
    string inputPassword;

    ifstream file;

    file.open("../../data/users.txt");

    cout << "\n========== USER LOGIN ==========\n";

    cin.ignore();

    cout << "Enter Username: ";
    getline(cin, inputUsername);

    cout << "Enter Password: ";
    getline(cin, inputPassword);

    string line;

    while(getline(file, line))
    {
        int pos = 0;

        string data[7];

        for(int i = 0; i < 7; i++)
        {
            int nextPos = line.find('|', pos);

            if(nextPos == string::npos)
            {
                data[i] = line.substr(pos);
            }
            else
            {
                data[i] = line.substr(pos, nextPos - pos);

                pos = nextPos + 1;
            }
        }

        if(inputUsername == data[5] &&
           inputPassword == data[6])
        {
            name = data[0];
            age = stoi(data[1]);
            weight = stof(data[2]);
            height = stof(data[3]);
            goal = data[4];
            username = data[5];
            password = data[6];

            cout << "\nLogin Successful!\n";

            saveHistory("Logged In");

            file.close();

            return true;
        }
    }

    file.close();

    cout << "\nInvalid Username or Password!\n";

    return false;
}

void User::displayUser()
{
    cout << "\n========== USER DETAILS ==========\n";

    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Weight: " << weight << endl;
    cout << "Height: " << height << endl;
    cout << "Goal: " << goal << endl;
    cout << "Username: " << username << endl;
}

void User::showDashboard()
{
    cout << "\n====================================\n";
    cout << "         USER DASHBOARD\n";
    cout << "====================================\n";

    cout << "\nName           : " << name << endl;
    cout << "Age            : " << age << endl;
    cout << "Weight         : " << weight << " kg" << endl;
    cout << "Height         : " << height << " m" << endl;
    cout << "Fitness Goal   : " << goal << endl;
    cout << "Username       : " << username << endl;
}

void User::saveHistory(string activity)
{
    ofstream file;

    file.open("../../data/history.txt", ios::app);

    if(file.is_open())
    {
        file << username
             << " : "
             << activity
             << endl;

        file.close();
    }
}

void User::updateProfile()
{
    string searchUsername;

    cout << "\nEnter Username to Update: ";

    cin.ignore();

    getline(cin, searchUsername);

    ifstream file;
    ofstream tempFile;

    file.open("../../data/users.txt");

    tempFile.open("../../data/temp.txt");

    string line;

    bool found = false;

    while(getline(file, line))
    {
        if(line.find(searchUsername) != string::npos)
        {
            found = true;

            cout << "\nEnter New Name: ";
            getline(cin, name);

            cout << "Enter New Age: ";
            cin >> age;

            cout << "Enter New Weight: ";
            cin >> weight;

            cout << "Enter New Height: ";
            cin >> height;

            cin.ignore();

            cout << "Enter New Goal: ";
            getline(cin, goal);

            cout << "Enter New Username: ";
            getline(cin, username);

            cout << "Enter New Password: ";
            getline(cin, password);

            tempFile << name << "|"
                     << age << "|"
                     << weight << "|"
                     << height << "|"
                     << goal << "|"
                     << username << "|"
                     << password << endl;

            cout << "\nProfile Updated Successfully!\n";
        }
        else
        {
            tempFile << line << endl;
        }
    }

    file.close();

    tempFile.close();

    remove("../../data/users.txt");

    rename("../../data/temp.txt",
           "../../data/users.txt");

    if(!found)
    {
        cout << "\nUser Not Found!\n";
    }
}

void User::deleteProfile()
{
    string searchUsername;

    cout << "\nEnter Username to Delete: ";

    cin.ignore();

    getline(cin, searchUsername);

    ifstream file;
    ofstream tempFile;

    file.open("../../data/users.txt");

    tempFile.open("../../data/temp.txt");

    string line;

    bool found = false;

    while(getline(file, line))
    {
        if(line.find(searchUsername) != string::npos)
        {
            found = true;

            cout << "\nUser Deleted Successfully!\n";
        }
        else
        {
            tempFile << line << endl;
        }
    }

    file.close();

    tempFile.close();

    remove("../../data/users.txt");

    rename("../../data/temp.txt",
           "../../data/users.txt");

    if(!found)
    {
        cout << "\nUser Not Found!\n";
    }
}