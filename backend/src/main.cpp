#include <iostream>

#include "../include/User.h"
#include "../include/BMI.h"
#include "../include/Meal.h"
#include "../include/Admin.h"
#include "../include/Report.h"

using namespace std;

int main()
{
    int choice;

    User user;

    BMI bmi;

    Meal meal;

    Admin admin;

    Report* report;

    while(true)
    {
        cout << "\n====================================\n";
        cout << " DIET PLAN MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "\n1. Register User\n";
        cout << "2. Login User\n";
        cout << "3. BMI Calculator\n";
        cout << "4. Meal Planner\n";
        cout << "5. Admin Panel\n";
        cout << "6. Generate Health Report\n";
        cout << "7. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:

                user.registerUser();

                user.saveToFile();

                break;

            case 2:

                if(user.loginUser())
                {
                    user.showDashboard();
                }

                break;

            case 3:

                bmi.inputData();

                bmi.calculateBMI();

                bmi.showBMI();

                bmi.recommendDiet();

                break;

            case 4:

                meal.inputMeals();

                meal.calculateCalories();

                meal.displayMeals();

                meal.saveMeals();

                break;

            case 5:

                if(admin.adminLogin())
                {
                    int adminChoice;

                    cout << "\n========== ADMIN PANEL ==========\n";

                    cout << "\n1. View Users\n";
                    cout << "2. View Meal Reports\n";

                    cout << "\nEnter Choice: ";
                    cin >> adminChoice;

                    switch(adminChoice)
                    {
                        case 1:

                            admin.viewUsers();

                            break;

                        case 2:

                            admin.viewMeals();

                            break;

                        default:

                            cout << "\nInvalid Choice!\n";
                    }
                }

                break;

            case 6:

                report = new HealthReport();

                report->generateReport();

                delete report;

                break;

            case 7:

                cout << "\nProgram Exited Successfully.\n";

                return 0;

            default:

                cout << "\nInvalid Menu Choice!\n";
        }
    }

    return 0;
}