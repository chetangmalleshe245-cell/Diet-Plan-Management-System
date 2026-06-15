#include "../include/Meal.h"

Meal::Meal()
{
    breakfast = "";
    lunch = "";
    dinner = "";

    breakfastCalories = 0;
    lunchCalories = 0;
    dinnerCalories = 0;

    totalCalories = 0;
}

void Meal::inputMeals()
{
    cin.ignore();

    cout << "\n========== MEAL PLANNER ==========\n";

    cout << "Enter Breakfast: ";
    getline(cin, breakfast);

    cout << "Breakfast Calories: ";
    cin >> breakfastCalories;

    cin.ignore();

    cout << "Enter Lunch: ";
    getline(cin, lunch);

    cout << "Lunch Calories: ";
    cin >> lunchCalories;

    cin.ignore();

    cout << "Enter Dinner: ";
    getline(cin, dinner);

    cout << "Dinner Calories: ";
    cin >> dinnerCalories;
}

void Meal::calculateCalories()
{
    totalCalories =
        breakfastCalories +
        lunchCalories +
        dinnerCalories;
}

void Meal::displayMeals()
{
    cout << "\n========== DAILY MEAL REPORT ==========\n";

    cout << "\nBreakfast: " << breakfast << endl;
    cout << "Calories: " << breakfastCalories << endl;

    cout << "\nLunch: " << lunch << endl;
    cout << "Calories: " << lunchCalories << endl;

    cout << "\nDinner: " << dinner << endl;
    cout << "Calories: " << dinnerCalories << endl;

    cout << "\nTotal Daily Calories: "
         << totalCalories << endl;
}

void Meal::saveMeals()
{
    ofstream file;

    file.open("../../data/meals.txt", ios::app);

    if(file.is_open())
    {
        file << breakfast << "|"
             << breakfastCalories << "|"
             << lunch << "|"
             << lunchCalories << "|"
             << dinner << "|"
             << dinnerCalories << "|"
             << totalCalories << endl;

        file.close();

        cout << "\nMeal Data Saved Successfully!\n";
    }
    else
    {
        cout << "\nError Opening meals.txt File!\n";
    }
}