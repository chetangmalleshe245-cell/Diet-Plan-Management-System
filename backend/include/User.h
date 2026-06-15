#ifndef USER_H
#define USER_H

#include <iostream>
#include <fstream>

using namespace std;

class User
{
    protected:

        string name;
        int age;
        float weight;
        float height;
        string goal;

        string username;
        string password;

    public:

        User();

        void registerUser();

        bool loginUser();

        void displayUser();

        void saveToFile();

        void showDashboard();

        void saveHistory(string activity);

        void updateProfile();

        void deleteProfile();
};

#endif
