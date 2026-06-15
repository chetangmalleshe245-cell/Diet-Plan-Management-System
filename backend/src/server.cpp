#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <ctime>
#include <algorithm>
#include "../include/httplib.h"

using namespace std;
using namespace httplib;

int main()
{
    Server svr;

    // ================= FRONTEND =================

    svr.set_mount_point(
        "/",
        "../../frontend"
    );

    // ================= API TEST =================

    svr.Get("/api",
    [](const Request& req, Response& res)
    {
        res.set_content(
            "Backend Running Successfully",
            "text/plain"
        );
    });

   // ================= REGISTER =================

svr.Post("/register",
[](const Request& req, Response& res)
{
    string fullname =
        req.get_param_value(
            "fullname"
        );

    string username =
        req.get_param_value(
            "username"
        );

    string password =
        req.get_param_value(
            "password"
        );

    string dob =
        req.get_param_value(
            "dob"
        );

    string gender =
        req.get_param_value(
            "gender"
        );

    string foodPreference =
        req.get_param_value(
            "foodPreference"
        );

    string medicalCondition =
        req.get_param_value(
            "medicalCondition"
        );

    // REMOVE NEWLINES

    fullname.erase(
        remove(
            fullname.begin(),
            fullname.end(),
            '\n'
        ),
        fullname.end()
    );

    fullname.erase(
        remove(
            fullname.begin(),
            fullname.end(),
            '\r'
        ),
        fullname.end()
    );

    username.erase(
        remove(
            username.begin(),
            username.end(),
            '\n'
        ),
        username.end()
    );

    username.erase(
        remove(
            username.begin(),
            username.end(),
            '\r'
        ),
        username.end()
    );

    password.erase(
        remove(
            password.begin(),
            password.end(),
            '\n'
        ),
        password.end()
    );

    password.erase(
        remove(
            password.begin(),
            password.end(),
            '\r'
        ),
        password.end()
    );

    dob.erase(
        remove(
            dob.begin(),
            dob.end(),
            '\n'
        ),
        dob.end()
    );

    dob.erase(
        remove(
            dob.begin(),
            dob.end(),
            '\r'
        ),
        dob.end()
    );

    gender.erase(
        remove(
            gender.begin(),
            gender.end(),
            '\n'
        ),
        gender.end()
    );

    gender.erase(
        remove(
            gender.begin(),
            gender.end(),
            '\r'
        ),
        gender.end()
    );

    foodPreference.erase(
        remove(
            foodPreference.begin(),
            foodPreference.end(),
            '\n'
        ),
        foodPreference.end()
    );

    foodPreference.erase(
        remove(
            foodPreference.begin(),
            foodPreference.end(),
            '\r'
        ),
        foodPreference.end()
    );

    medicalCondition.erase(
        remove(
            medicalCondition.begin(),
            medicalCondition.end(),
            '\n'
        ),
        medicalCondition.end()
    );

    medicalCondition.erase(
        remove(
            medicalCondition.begin(),
            medicalCondition.end(),
            '\r'
        ),
        medicalCondition.end()
    );

    // DEBUG

    cout << "FULLNAME=[" << fullname << "]" << endl;
    cout << "USERNAME=[" << username << "]" << endl;
    cout << "PASSWORD=[" << password << "]" << endl;
    cout << "DOB=[" << dob << "]" << endl;
    cout << "GENDER=[" << gender << "]" << endl;
    cout << "FOOD=[" << foodPreference << "]" << endl;
    cout << "MEDICAL=[" << medicalCondition << "]" << endl;

    // ================= USERNAME VALIDATION =================

if(username.length() > 20)
{
    res.set_content(
        "Username cannot exceed 20 characters",
        "text/plain"
    );
    return;
}

for(char c : username)
{
    if(c == ' ')
    {
        res.set_content(
            "Username cannot contain spaces",
            "text/plain"
        );
        return;
    }
}

// ================= PASSWORD VALIDATION =================

bool validPassword = true;

// Minimum length 6

if(password.length() < 6)
{
    validPassword = false;
}

// First character must be A-Z

if(password.empty())
{
    validPassword = false;
}
else
{
    if(!isupper(password[0]))
    {
        validPassword = false;
    }

    if(isdigit(password[0]))
    {
        validPassword = false;
    }

    if(ispunct(password[0]))
    {
        validPassword = false;
    }

    if(password[0] == ' ')
    {
        validPassword = false;
    }
}

// Must contain at least one special character

bool hasSpecial = false;

for(char c : password)
{
    if(c == ' ')
    {
        validPassword = false;
    }

    if(ispunct(c))
    {
        hasSpecial = true;
    }
}

if(!hasSpecial)
{
    validPassword = false;
}

if(!validPassword)
{
    res.set_content(
        "Password must start with a Capital Letter, contain one Special Character, contain no spaces and be minimum 6 characters",
        "text/plain"
    );
    return;
}

    ifstream checkFile(
        "../../data/users.txt"
    );

    string line;

    while(getline(checkFile, line))
    {
        vector<string> data;

        string temp = "";

        for(char c : line)
        {
            if(c == '|')
            {
                data.push_back(temp);
                temp = "";
            }
            else
            {
                temp += c;
            }
        }

        data.push_back(temp);

        if(data.size() >= 2)
        {
            if(data[1] == username)
            {
                res.set_content(
                    "Username Already Exists",
                    "text/plain"
                );

                checkFile.close();
                return;
            }
        }
    }

    checkFile.close();

    int birthYear =
stoi(
    dob.substr(0,4)
);

int age =
2025 - birthYear;

if(age < 5)
{
    res.set_content(
        "Age must be at least 5 years",
        "text/plain"
    );
    return;
}

if(age > 120)
{
    res.set_content(
        "Invalid Date Of Birth",
        "text/plain"
    );
    return;
}

if(birthYear > 2025)
{
    res.set_content(
        "Future Date Of Birth Not Allowed",
        "text/plain"
    );
    return;
}

    ofstream file(
        "../../data/users.txt",
        ios::app
    );

    file
    << fullname << "|"
    << username << "|"
    << password << "|"
    << dob << "|"
    << gender << "|"
    << foodPreference << "|"
    << medicalCondition << "|"
    << "ACTIVE"
    << "\n";

    file.close();

    res.set_content(
        "User Registered Successfully",
        "text/plain"
    );
});

  // ================= LOGIN =================

svr.Post("/login",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    string password =
        req.get_param_value(
            "password"
        );

    cout << "LOGIN ROUTE CALLED" << endl;
    cout << "Entered User: "
         << username
         << endl;

    cout << "Entered Pass: "
         << password
         << endl;

    ifstream file(
        "../../data/users.txt"
    );

    string line;

    while(getline(file, line))
    {
        vector<string> data;

        string temp = "";

        for(char c : line)
        {
            if(c == '|')
            {
                data.push_back(temp);
                temp = "";
            }
            else
            {
                temp += c;
            }
        }

        data.push_back(temp);

        if(data.size() >= 8)
        {
            cout << "User Found: "
                 << data[1]
                 << endl;

            cout << "Pass Found: "
                 << data[2]
                 << endl;

            if(data[1] == username &&
               data[2] == password)
            {
                cout << "LOGIN SUCCESS HIT"
                     << endl;

                if(data[7] == "BLOCKED")
                {
                    res.set_content(
                        "Account Blocked By Admin",
                        "text/plain"
                    );

                    file.close();
                    return;
                }

                ofstream history(
                    "../../data/history.txt",
                    ios::app
                );

                history
                << username
                << " logged in"
                << endl;

                history.close();

                res.set_content(
                    "Login Successful",
                    "text/plain"
                );

                cout << "RESPONSE SENT"
                     << endl;

                file.close();
                return;
            }
        }
    }

    file.close();

    cout << "INVALID LOGIN"
         << endl;

    res.set_content(
        "Invalid Username or Password",
        "text/plain"
    );
});

    // ================= BMI =================

svr.Post("/bmi",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    float weight =
        stof(
        req.get_param_value(
            "weight"
        ));

    float height =
        stof(
        req.get_param_value(
            "height"
        ));

    float bmi =
        weight /
        (height * height);

    string category;

    if(bmi < 18.5)
    {
        category =
        "Underweight";
    }
    else if(bmi < 25)
    {
        category =
        "Normal Weight";
    }
    else if(bmi < 30)
    {
        category =
        "Overweight";
    }
    else
    {
        category =
        "Obese";
    }

    ofstream bmiFile(
        "../../data/" +
        username +
        "_bmi.txt",
        ios::app
    );

    bmiFile
    << weight
    << "|"

    << height
    << "|"

    << bmi
    << "|"

    << category
    << endl;

    bmiFile.close();

    // ACTIVITY LOG

    time_t now =
        time(0);

    tm* ltm =
        localtime(&now);

    string date =
        to_string(
            1900 +
            ltm->tm_year
        )
        + "-"

        +
        to_string(
            1 +
            ltm->tm_mon
        )
        + "-"

        +
        to_string(
            ltm->tm_mday
        );

    string timeStr =
        to_string(
            ltm->tm_hour
        )
        + ":"

        +
        to_string(
            ltm->tm_min
        )
        + ":"

        +
        to_string(
            ltm->tm_sec
        );

    ofstream activity(
        "../../data/activity_log.txt",
        ios::app
    );

    activity
    << date
    << "|"

    << timeStr
    << "|"

    << username
    << "|BMI_CALCULATED"
    << endl;

    activity.close();

    string risk;

if(category == "Normal Weight")
{
    risk = "Low";
}
else if(category == "Underweight")
{
    risk = "Moderate";
}
else if(category == "Overweight")
{
    risk = "High";
}
else
{
    risk = "Very High";
}

string tip;

if(category ==
   "Underweight")
{
    tip =
    "Increase protein intake.\n"
    "Drink milk daily.\n"
    "Eat nuts and fruits.";
}
else if(category ==
        "Normal Weight")
{
    tip =
    "Maintain current diet.\n"
    "Exercise regularly.\n"
    "Stay hydrated.";
}
else if(category ==
        "Overweight")
{
    tip =
    "Reduce sugary foods.\n"
    "Walk 30 minutes daily.\n"
    "Increase vegetables.";
}
else
{
    tip =
    "Avoid junk food.\n"
    "Daily exercise required.\n"
    "Consult a dietician.";
}

string response =
"BMI = "
+ to_string(bmi)

+ "\n\nCategory = "
+ category

+ "\n\nRisk Level = "
+ risk

+ "\n\nHealth Tips:\n"
+ tip;

    res.set_content(
        response,
        "text/plain"
    );
});

    // ================= DIET =================

svr.Post("/diet",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    string category =
        req.get_param_value(
            "category"
        );

    string medicalCondition =
        req.get_param_value(
            "medicalCondition"
        );

    string foodPreference =
        req.get_param_value(
            "foodPreference"
        );

    string ageCategory =
        req.get_param_value(
            "ageCategory"
        );

    string diet;

    // DIABETES

    if(medicalCondition ==
       "Diabetes")
    {
        if(foodPreference ==
           "Vegetarian")
        {
            diet =
            "Oats\n"
            "Brown Rice\n"
            "Salad\n"
            "Sprouts";
        }
        else
        {
            diet =
            "Boiled Egg\n"
            "Fish\n"
            "Brown Rice\n"
            "Vegetable Soup";
        }
    }

    // BLOOD PRESSURE

    else if(medicalCondition ==
            "Blood Pressure")
    {
        diet =
        "Low Salt Diet\n"
        "Banana\n"
        "Oats\n"
        "Vegetables";
    }

    // HEART DISEASE

    else if(medicalCondition ==
            "Heart Disease")
    {
        diet =
        "Low Fat Diet\n"
        "Green Vegetables\n"
        "Fruits\n"
        "Whole Grains";
    }

    // THYROID

    else if(medicalCondition ==
            "Thyroid")
    {
        diet =
        "Iodine Rich Foods\n"
        "Milk\n"
        "Eggs\n"
        "Nuts";
    }

    // ASTHMA

    else if(medicalCondition ==
            "Asthma")
    {
        diet =
        "Vitamin C Fruits\n"
        "Fish\n"
        "Leafy Vegetables";
    }

    // NO MEDICAL CONDITION

    else
    {
        // SENIOR CITIZEN

        if(ageCategory ==
           "Senior")
        {
            diet =
            "Soft Foods\n"
            "Milk\n"
            "Vegetable Soup\n"
            "Oats";
        }

        // TEEN

        else if(ageCategory ==
                "Teen")
        {
            diet =
            "Milk\n"
            "Eggs\n"
            "Fruits\n"
            "Protein Foods";
        }

        // CHILD

        else if(ageCategory ==
                "Child")
        {
            diet =
            "Milk\n"
            "Banana\n"
            "Vegetables\n"
            "Rice";
        }

        // ADULT

        else
        {
            if(category ==
               "Underweight")
            {
                diet =
                "Milk\n"
                "Eggs\n"
                "Rice\n"
                "Chicken";
            }
            else if(category ==
                    "Normal Weight")
            {
                diet =
                "Vegetables\n"
                "Fruits\n"
                "Salad";
            }
            else if(category ==
                    "Overweight")
            {
                diet =
                "Oats\n"
                "Green Tea\n"
                "Soup";
            }
            else
            {
                diet =
                "Boiled Vegetables\n"
                "Soup";
            }
        }
    }

    ofstream file(
        "../../data/" +
        username +
        "_diet.txt",

        ios::app
    );

    file
    << diet
    << endl;

    file.close();

    // ACTIVITY LOG

    time_t now =
        time(0);

    tm* ltm =
        localtime(&now);

    string date =
        to_string(
            1900 +
            ltm->tm_year
        )
        + "-"

        +
        to_string(
            1 +
            ltm->tm_mon
        )
        + "-"

        +
        to_string(
            ltm->tm_mday
        );

    string timeStr =
        to_string(
            ltm->tm_hour
        )
        + ":"

        +
        to_string(
            ltm->tm_min
        )
        + ":"

        +
        to_string(
            ltm->tm_sec
        );

    ofstream activity(
        "../../data/activity_log.txt",
        ios::app
    );

    activity
    << date
    << "|"

    << timeStr
    << "|"

    << username
    << "|DIET_GENERATED"
    << endl;

    activity.close();

    res.set_content(
        diet,
        "text/plain"
    );
});

    // ================= CALORIES =================

    svr.Post("/calories",
    [](const Request& req, Response& res)
    {
        string username =
            req.get_param_value("username");

        string food =
            req.get_param_value("food");

        string calories =
            req.get_param_value("calories");

        ofstream file(
            "../../data/" +
            username +
            "_calories.txt",

            ios::app
        );

        file
            << food
            << " | "
            << calories
            << " kcal"
            << endl;

        file.close();

        res.set_content(
            "Calories Saved Successfully",
            "text/plain"
        );
    });

    // ================= MEALS =================

    svr.Post("/meals",
    [](const Request& req, Response& res)
    {
        string username =
            req.get_param_value("username");

        string mealType =
            req.get_param_value("mealType");

        string meal =
            req.get_param_value("meal");

        ofstream file(
            "../../data/meals.txt",
            ios::app
        );

        file
            << username
            << " | "
            << mealType
            << " | "
            << meal
            << endl;

        file.close();

        res.set_content(
            "Meal Saved Successfully",
            "text/plain"
        );
    });

    // ================= REPORT =================

    svr.Post("/report",
    [](const Request& req, Response& res)
    {
        string username =
            req.get_param_value("username");

        string report;

        string line;

        ifstream bmiFile(
            "../../data/" +
            username +
            "_bmi.txt"
        );

        while(getline(bmiFile, line))
        {
            report += line + "\n";
        }

        bmiFile.close();

        ifstream dietFile(
            "../../data/" +
            username +
            "_diet.txt"
        );

        while(getline(dietFile, line))
        {
            report += line + "\n";
        }

        dietFile.close();

        ifstream calorieFile(
            "../../data/" +
            username +
            "_calories.txt"
        );

        while(getline(calorieFile, line))
        {
            report += line + "\n";
        }

        calorieFile.close();

        res.set_content(
            report,
            "text/plain"
        );
    });

    // ================= ADMIN USERS =================

    svr.Get("/admin/users",
    [](const Request& req, Response& res)
    {
        ifstream file(
            "../../data/users.txt"
        );

        string line;
        string output;

        while(getline(file, line))
        {
            output += line + "\n";
        }

        file.close();

        if(output == "")
        {
            output =
            "No Registered Users Found";
        }

        res.set_content(
            output,
            "text/plain"
        );
    });

    // ================= ADMIN HISTORY =================

    svr.Get("/admin/history",
    [](const Request& req, Response& res)
    {
        ifstream file(
            "../../data/history.txt"
        );

        string line;
        string output;

        while(getline(file, line))
        {
            output += line + "\n";
        }

        file.close();

        if(output == "")
        {
            output =
            "No Login History Found";
        }

        res.set_content(
            output,
            "text/plain"
        );
    });


    // ================= ADMIN ACTIVITIES =================

svr.Get("/admin/activities",
[](const Request& req, Response& res)
{
    ifstream file(
        "../../data/activity_log.txt"
    );

    string line;

    string output;

    while(getline(file, line))
    {
        output += line + "\n";
    }

    file.close();

    if(output == "")
    {
        output =
        "No Activities Found";
    }

    res.set_content(
        output,
        "text/plain"
    );
});


    // ================= SEARCH USER ACTIVITY =================

svr.Get("/admin/userActivity",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    ifstream file(
        "../../data/activity_log.txt"
    );

    string line;

    string output;

    while(getline(file, line))
    {
        if(line.find(username)
           != string::npos)
        {
            output +=
            line + "\n";
        }
    }

    file.close();

    if(output == "")
    {
        output =
        "No Records Found";
    }

    res.set_content(
        output,
        "text/plain"
    );
});


    // ================= SEARCH DATE ACTIVITY =================

svr.Get("/admin/dateActivity",
[](const Request& req, Response& res)
{
    string date =
        req.get_param_value(
            "date"
        );

    ifstream file(
        "../../data/activity_log.txt"
    );

    string line;

    string output;

    while(getline(file, line))
    {
        if(line.find(date)
           != string::npos)
        {
            output +=
            line + "\n";
        }
    }

    file.close();

    if(output == "")
    {
        output =
        "No Records Found";
    }

    res.set_content(
        output,
        "text/plain"
    );
});


    // ================= BLOCK USER =================

svr.Get("/admin/blockUser",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    ifstream file(
        "../../data/users.txt"
    );

    vector<string> users;
    if(username.empty())
{
    res.set_content(
        "Please Enter Username",
        "text/plain"
    );
    return;
}

    string line;

    while(getline(file, line))
    {
        if(line.find("|" + username + "|")
           != string::npos)
        {
            size_t lastPipe =
                line.rfind('|');

            line =
            line.substr(
                0,
                lastPipe + 1
            ) +
            "BLOCKED";
        }

        users.push_back(line);
    }

    file.close();

    ofstream out(
        "../../data/users.txt"
    );

    for(string u : users)
    {
        out << u << endl;
    }

    out.close();

    res.set_content(
        "User Blocked Successfully",
        "text/plain"
    );
});

    // ================= UNBLOCK USER =================

svr.Get("/admin/unblockUser",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    ifstream file(
        "../../data/users.txt"
    );

    vector<string> users;

    if(username.empty())
{
    res.set_content(
        "Please Enter Username",
        "text/plain"
    );
    return;
}

    string line;

    while(getline(file, line))
    {
        if(line.find("|" + username + "|")
           != string::npos)
        {
            size_t lastPipe =
                line.rfind('|');

            line =
            line.substr(
                0,
                lastPipe + 1
            ) +
            "ACTIVE";
        }

        users.push_back(line);
    }

    file.close();

    ofstream out(
        "../../data/users.txt"
    );

    for(string u : users)
    {
        out << u << endl;
    }
    

    out.close();

    res.set_content(
        "User Activated Successfully",
        "text/plain"
    );
});

    // ================= FORGOT PASSWORD =================

svr.Post("/forgotPassword",
[](const Request& req, Response& res)
{
    string username =
    req.get_param_value(
        "username"
    );

    string dob =
    req.get_param_value(
        "dob"
    );

    string newPassword =
    req.get_param_value(
        "newPassword"
    );

    ifstream file(
        "../../data/users.txt"
    );

    vector<string> users;

    string line;

    bool updated =
    false;

    while(getline(file,line))
    {
        vector<string> data;

        string temp="";

        for(char c : line)
        {
            if(c=='|')
            {
                data.push_back(temp);
                temp="";
            }
            else
            {
                temp+=c;
            }
        }

        data.push_back(temp);

        if(data.size() >= 8)
        {
            if(data[1] == username &&
               data[3] == dob)
            {
                data[2] =
                newPassword;

                updated =
                true;
            }

            string newLine =
            data[0];

            for(int i=1;i<data.size();i++)
            {
                newLine +=
                "|" +
                data[i];
            }

            users.push_back(
                newLine
            );
        }
    }

    file.close();

    ofstream out(
        "../../data/users.txt"
    );

    for(string u : users)
    {
        out << u << endl;
    }

    out.close();

    if(updated)
    {
        res.set_content(
        "Password Updated Successfully",
        "text/plain"
        );
    }
    else
    {
        res.set_content(
        "Invalid Username Or DOB",
        "text/plain"
        );
    }
});

    // ================= USER PROFILE =================

svr.Get("/profile",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    ifstream file(
        "../../data/users.txt"
    );

    string line;

    string output =
    "User Not Found";

    while(getline(file, line))
    {
        vector<string> data;

        string temp = "";

        for(char c : line)
        {
            if(c == '|')
            {
                data.push_back(temp);
                temp = "";
            }
            else
            {
                temp += c;
            }
        }

        data.push_back(temp);

        if(data.size() >= 8)
        {
            if(data[1] == username)
            {
                string fullname =
                data[0];

                string dob =
                data[3];

                string gender =
                data[4];

                string food =
                data[5];

                string medical =
                data[6];

                int birthYear =
                stoi(
                dob.substr(0,4)
                );

                time_t now =
                time(0);

                tm* ltm =
                localtime(&now);

                int currentYear =
                1900 +
                ltm->tm_year;

                int age =
                currentYear -
                birthYear;

                string ageCategory;

                if(age <= 12)
                {
                    ageCategory =
                    "Child";
                }
                else if(age <= 19)
                {
                    ageCategory =
                    "Teen";
                }
                else if(age <= 59)
                {
                    ageCategory =
                    "Adult";
                }
                else
                {
                    ageCategory =
                    "Senior Citizen";
                }

                output =
                "Name : " +
                fullname +

                "\n\nDOB : " +
                dob +

                "\n\nAge : " +
                to_string(age) +

                "\n\nCategory : " +
                ageCategory +

                "\n\nGender : " +
                gender +

                "\n\nFood Preference : " +
                food +

                "\n\nMedical Condition : " +
                medical;

                break;
            }
        }
    }

    file.close();

    res.set_content(
        output,
        "text/plain"
    );
});


    // ================= ADMIN STATS =================

svr.Get("/admin/stats",
[](const Request& req, Response& res)
{
    ifstream file(
        "../../data/users.txt"
    );

    string line;

    int totalUsers = 0;
    int activeUsers = 0;
    int blockedUsers = 0;

    while(getline(file,line))
    {
        totalUsers++;

        if(line.find("ACTIVE")
           != string::npos)
        {
            activeUsers++;
        }

        if(line.find("BLOCKED")
           != string::npos)
        {
            blockedUsers++;
        }
    }

    file.close();

    ifstream history(
        "../../data/history.txt"
    );

    int totalLogins = 0;

    while(getline(history,line))
    {
        totalLogins++;
    }

    history.close();

    string result =
    to_string(totalUsers)
    + "|"
    + to_string(activeUsers)
    + "|"
    + to_string(blockedUsers)
    + "|"
    + to_string(totalLogins);

    res.set_content(
        result,
        "text/plain"
    );
});

    // ================= LOGOUT =================

svr.Post("/logout",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    time_t now =
        time(0);

    tm* ltm =
        localtime(&now);

    string date =
        to_string(
            1900 +
            ltm->tm_year
        )
        + "-"

        +
        to_string(
            1 +
            ltm->tm_mon
        )
        + "-"

        +
        to_string(
            ltm->tm_mday
        );

    string timeStr =
        to_string(
            ltm->tm_hour
        )
        + ":"

        +
        to_string(
            ltm->tm_min
        )
        + ":"

        +
        to_string(
            ltm->tm_sec
        );

    ofstream history(
        "../../data/history.txt",
        ios::app
    );

    history
    << date
    << "|"
    << timeStr
    << "|"
    << username
    << "|LOGOUT"
    << endl;

    history.close();

    ofstream activity(
        "../../data/activity_log.txt",
        ios::app
    );

    activity
    << date
    << "|"
    << timeStr
    << "|"
    << username
    << "|LOGOUT"
    << endl;

    activity.close();

    res.set_content(
        "Logout Saved",
        "text/plain"
    );
});

    // ================= USER TIMELINE =================

    svr.Get("/admin/timeline",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    ifstream file(
        "../../data/activity_log.txt"
    );

    string line;

    string output =
    "========== USER TIMELINE ==========\n\n";

    while(getline(file,line))
    {
        if(line.find(username)
           != string::npos)
        {
            output +=
            line +
            "\n";
        }
    }

    file.close();

    if(output ==
       "========== USER TIMELINE ==========\n\n")
    {
        output =
        "No Activity Found";
    }

    res.set_content(
        output,
        "text/plain"
    );
});

    svr.Get("/admin/mostActiveUser",
[](const Request& req, Response& res)
{
    ifstream file(
        "../../data/activity_log.txt"
    );

    map<string,int> count;

    string line;

    while(getline(file,line))
    {
        vector<string> parts;

        string temp="";

        for(char c : line)
        {
            if(c=='|')
            {
                parts.push_back(temp);
                temp="";
            }
            else
            {
                temp+=c;
            }
        }

        parts.push_back(temp);

        if(parts.size()>=4)
        {
            count[parts[2]]++;
        }
    }

    file.close();

    string user="None";
    int maxCount=0;

    for(auto x : count)
    {
        if(x.second>maxCount)
        {
            maxCount=x.second;
            user=x.first;
        }
    }

    string output=
    "Most Active User : "
    + user +

    "\nActivities : "
    + to_string(maxCount);

    res.set_content(
        output,
        "text/plain"
    );
});

    svr.Get("/bmiHistory",
[](const Request& req, Response& res)
{
    string username =
    req.get_param_value(
        "username"
    );

    ifstream file(
        "../../data/" +
        username +
        "_bmi.txt"
    );

    string line;
    string output;

    while(getline(file,line))
    {
        output +=
        line + "\n";
    }

    file.close();

    res.set_content(
        output,
        "text/plain"
    );
});

    svr.Get("/dietHistory",
[](const Request& req, Response& res)
{
    string username =
    req.get_param_value(
        "username"
    );

    ifstream file(
        "../../data/" +
        username +
        "_diet.txt"
    );

    string line;
    string output;

    while(getline(file,line))
    {
        output +=
        line + "\n";
    }

    file.close();

    res.set_content(
        output,
        "text/plain"
    );
});

// ================= HEALTH SCORE =================

svr.Get("/healthscore",
[](const Request& req, Response& res)
{
    string username =
        req.get_param_value(
            "username"
        );

    ifstream file(
        "../../data/users.txt"
    );

    string line;

    while(getline(file,line))
    {
        vector<string> data;

        string temp="";

        for(char c : line)
        {
            if(c=='|')
            {
                data.push_back(temp);
                temp="";
            }
            else
            {
                temp+=c;
            }
        }

        data.push_back(temp);

        if(data.size() >= 8)
        {
            if(data[1] == username)
            {
                int score = 0;

                string food =
                    data[5];

                string medical =
                    data[6];

                // Food Preference Score

                if(food == "Vegetarian")
                    score += 20;
                else
                    score += 15;

                // Medical Condition Score

                if(medical == "None")
                    score += 20;
                else if(medical == "Diabetes")
                    score += 10;
                else if(medical == "BP")
                    score += 10;
                else
                    score += 5;

                // Default BMI Score

                score += 40;

                // Default Calorie Score

                score += 20;

                string status;

                if(score >= 90)
                    status = "Excellent";
                else if(score >= 70)
                    status = "Good";
                else if(score >= 50)
                    status = "Average";
                else
                    status = "Poor";

                string output =
                    "Health Score : "
                    + to_string(score)
                    + "/100\n\nStatus : "
                    + status;

                res.set_content(
                    output,
                    "text/plain"
                );

                file.close();
                return;
            }
        }
    }

    file.close();

    res.set_content(
        "User Not Found",
        "text/plain"
    );
});
    // ================= HEALTH ANALYTICS =================

svr.Get("/admin/healthAnalytics",
[](const Request& req, Response& res)
{
    int under = 0;
    int normal = 0;
    int over = 0;
    int obese = 0;

    ifstream users(
        "../../data/users.txt"
    );

    string line;

    while(getline(users,line))
    {
        vector<string> data;

        string temp="";

        for(char c : line)
        {
            if(c=='|')
            {
                data.push_back(temp);
                temp="";
            }
            else
            {
                temp+=c;
            }
        }

        data.push_back(temp);

        if(data.size()>=2)
        {
            string username =
            data[1];

            ifstream bmi(
            "../../data/" +
            username +
            "_bmi.txt"
            );

            string bmiLine;
            string lastCategory;

            while(getline(bmi,bmiLine))
            {
                vector<string> bmiData;

                string t="";

                for(char c : bmiLine)
                {
                    if(c=='|')
                    {
                        bmiData.push_back(t);
                        t="";
                    }
                    else
                    {
                        t+=c;
                    }
                }

                bmiData.push_back(t);

                if(bmiData.size()>=4)
                {
                    lastCategory =
                    bmiData[3];
                }
            }

            bmi.close();

            if(lastCategory ==
               "Underweight")
                under++;

            else if(lastCategory ==
                    "Normal Weight")
                normal++;

            else if(lastCategory ==
                    "Overweight")
                over++;

            else if(lastCategory ==
                    "Obese")
                obese++;
        }
    }

    users.close();

    string output =
    "===== HEALTH ANALYTICS =====\n\n"

    "Underweight : "
    + to_string(under)

    + "\n\nNormal Weight : "
    + to_string(normal)

    + "\n\nOverweight : "
    + to_string(over)

    + "\n\nObese : "
    + to_string(obese);

    res.set_content(
    output,
    "text/plain"
    );
});

    // ================= SESSION REPORT =================

svr.Get("/admin/sessionReport",
[](const Request& req, Response& res)
{
    ifstream file(
        "../../data/history.txt"
    );

    string line;

    string output =
    "===== SESSION REPORT =====\n\n";

    while(getline(file,line))
    {
        output +=
        line + "\n";
    }

    file.close();

    res.set_content(
        output,
        "text/plain"
    );
});

svr.Get("/admin/ageAnalytics",
[](const Request& req, Response& res)
{
    int child = 0;
    int teen = 0;
    int adult = 0;
    int senior = 0;

    ifstream file(
        "../../data/users.txt"
    );

    string line;

    while(getline(file, line))
    {
        vector<string> data;
        string temp = "";

        for(char c : line)
        {
            if(c == '|')
            {
                data.push_back(temp);
                temp = "";
            }
            else
            {
                temp += c;
            }
        }

        data.push_back(temp);

        if(data.size() >= 8)
        {
            string dob = data[3];

            int birthYear =
                stoi(
                    dob.substr(0,4)
                );

            int age =
                2025 - birthYear;

            if(age <= 12)
                child++;

            else if(age <= 19)
                teen++;

            else if(age <= 59)
                adult++;

            else
                senior++;
        }
    }

    file.close();

    string output =
    "===== AGE ANALYTICS =====\n\n"

    "Children : "
    + to_string(child)

    + "\n\nTeenagers : "
    + to_string(teen)

    + "\n\nAdults : "
    + to_string(adult)

    + "\n\nSenior Citizens : "
    + to_string(senior);

    res.set_content(
        output,
        "text/plain"
    );
});
    cout << "Server Running On Port 8050...\n";

    svr.listen("0.0.0.0", 8050);
}