#include <iostream>
#include <fstream>
#include <string>

#include "../include/Admin.h"

Admin::Admin()
{
    adminUsername = "admin";
    adminPassword = "admin123";
}

bool Admin::adminLogin()
{
    string username;
    string password;

    cout << "\n========== ADMIN LOGIN ==========\n";

    cin.ignore();

    cout << "Enter Admin Username: ";
    getline(cin, username);

    cout << "Enter Admin Password: ";
    getline(cin, password);         

    if(username == adminUsername &&
       password == adminPassword)
    {
        cout << "\nAdmin Login Successful!\n";

        return true;
    }

    cout << "\nInvalid Admin Credentials!\n";

    return false;
}

void Admin::viewUsers()
{
    ifstream file;

    string line;

    file.open("../../data/users.txt");

    cout << "\n========== REGISTERED USERS ==========\n";

    while(getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void Admin::viewMeals()
{
    ifstream file;

    string line;

    file.open("../../data/meals.txt");

    cout << "\n========== MEAL REPORTS ==========\n";

    while(getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}