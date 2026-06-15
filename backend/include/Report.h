#ifndef REPORT_H
#define REPORT_H

#include <iostream>

using namespace std;

class Report
{
    public:

        virtual void generateReport()
        {
            cout << "\nGenerating Generic Report...\n";
        }
};

class HealthReport : public Report
{
    public:

        void generateReport() override;
};

#endif