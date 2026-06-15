#include "../include/BMI.h"

BMI::BMI()
{
    weight = 0;
    height = 0;
    bmi = 0;
}

void BMI::inputData()
{
    cout << "\n========== BMI CALCULATOR ==========\n";

    try
    {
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
    catch(float)
    {
        cout << "\nInvalid Weight or Height!\n";

        exit(0);
    }
}

void BMI::calculateBMI()
{
    bmi = weight / (height * height);
}

void BMI::showBMI()
{
    cout << "\nYour BMI is: " << bmi << endl;

    if(bmi < 18.5)
    {
        cout << "Category: Underweight\n";
    }
    else if(bmi >= 18.5 && bmi <= 24.9)
    {
        cout << "Category: Normal Weight\n";
    }
    else
    {
        cout << "Category: Overweight\n";
    }
}

void BMI::recommendDiet()
{
    cout << "\n========== DIET RECOMMENDATION ==========\n";

    if(bmi < 18.5)
    {
        cout << "Recommended Diet: High Protein Diet\n";

        cout << "Suggested Foods:\n";
        cout << "- Milk\n";
        cout << "- Eggs\n";
        cout << "- Chicken\n";
        cout << "- Banana\n";
        cout << "- Peanut Butter\n";

        cout << "\nDaily Calories: 2500+\n";
    }
    else if(bmi >= 18.5 && bmi <= 24.9)
    {
        cout << "Recommended Diet: Balanced Diet\n";

        cout << "Suggested Foods:\n";
        cout << "- Rice\n";
        cout << "- Vegetables\n";
        cout << "- Fruits\n";
        cout << "- Fish\n";
        cout << "- Nuts\n";

        cout << "\nDaily Calories: 2000\n";
    }
    else
    {
        cout << "Recommended Diet: Low Calorie Diet\n";

        cout << "Suggested Foods:\n";
        cout << "- Salad\n";
        cout << "- Oats\n";
        cout << "- Fruits\n";
        cout << "- Green Tea\n";
        cout << "- Soup\n";

        cout << "\nDaily Calories: 1500\n";
    }
}