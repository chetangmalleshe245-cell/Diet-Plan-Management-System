#ifndef MEAL_H
#define MEAL_H

#include <iostream>
#include <fstream>

using namespace std;

class Meal
{
    private:

        string breakfast;
        string lunch;
        string dinner;

        int breakfastCalories;
        int lunchCalories;
        int dinnerCalories;

        int totalCalories;

    public:

        Meal();

        void inputMeals();

        void calculateCalories();

        void displayMeals();

        void saveMeals();
};

#endif