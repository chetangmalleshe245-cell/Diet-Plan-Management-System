#ifndef BMI_H
#define BMI_H

#include <iostream>

using namespace std;

class BMI
{
    private:

        float weight;
        float height;
        float bmi;

    public:

        BMI();

        void inputData();

        void calculateBMI();

        void showBMI();

        void recommendDiet();
};

#endif