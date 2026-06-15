#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <fstream>

#include "User.h"

using namespace std;

class Admin : public User
{
    private:

        string adminUsername;
        string adminPassword;

    public:

        Admin();

        bool adminLogin();

        void viewUsers();

        void viewMeals();
};

#endif