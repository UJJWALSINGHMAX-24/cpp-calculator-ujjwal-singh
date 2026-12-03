#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>   // sqrt() और cbrt() के लिए
#include <fstream> // Permanent History के लिए

using namespace std;

double AllResult = 0.0;

double AddLaw(double a, double b)
{
    AllResult = a + b;
    return AllResult;
}

double SubtractLaw(double a, double b)
{
    AllResult = a - b;
    return AllResult;
}

double MultiplyLaw(double a, double b)
{
    AllResult = a * b;
    return AllResult;
}

double DivideLaw(double a, double b)
{
    if (b == 0)
    {
        cout << "Error : Zero Divide Nhi Kiya Ja Sakta.\n";
        return 0;
    }
    AllResult = a / b;
    return AllResult;
}

double SquareRootLaw(double a)
{
    if (a < 0)
    {
        cout << "Error : Negative Number Ka Square Root Nhi Nikal Sakta.\n";
        return 0;
    }
    AllResult = sqrt(a);
    return AllResult;
}

double CubeRootLaw(double a)
{
    AllResult = cbrt(a);
    return AllResult;
}

void SavePermanentHistory(const string &Record)
{
    ofstream OutFile("calc_history.txt", ios::app);
    if (OutFile.is_open())
    {
        OutFile << Record << endl;
        OutFile.close();
    }
}

void LoadPermanentHistory(vector<string> &InHistory)
{
    ifstream InFile("calc_history.txt");
    string Line;
    if (InFile.is_open())
    {
        while (getline(InFile, Line))
        {
            if (!Line.empty())
            {
                InHistory.push_back(Line);
            }
        }
        InFile.close();
    }
}

void FullHistory(const vector<string> &InHistory)
{
    if (InHistory.empty())
    {
        cout << "History No Available.\n";
    }
    else
    {
        for (size_t a = 0; a < InHistory.size(); a++)
        {
            cout << a + 1 << " > " << InHistory[a] << endl;
        }
    }
}

int main()
{
    vector<string> AllHistory;
    bool Calc_On_Off = 1;

    LoadPermanentHistory(AllHistory);

    while (Calc_On_Off)
    {
        char UserChoice;
        double Num1, Num2;
        string AllRecord;

        cout << "\n >>> SMART CALCULATOR (LEVEL 4) <<<\n\n";
        cout << "Calculator On > Press [ C ] \n";
        cout << "Calculator Show History > Press [ H ]\n";
        cout << "Calculator Clear Memory > Press [ M ]\n";
        cout << "Calculator Quit > Press [ Q ]\n";
        cout << endl
             << "Choose Your Option > Press And Enter : ";

        cin >> UserChoice;

        if (UserChoice == 'C' || UserChoice == 'c')
        {
            cout << "\nChoose Your Operator [ + , - , * , / , S (SquareRoot) , K (CubeRoot) ] : ";
            cin >> UserChoice;

            if (UserChoice == 'S' || UserChoice == 's')
            {
                cout << "Enter Your Number : ";
                cin >> Num1;

                if (Num1 < 0)
                {
                    SquareRootLaw(Num1);
                    continue;
                }
                SquareRootLaw(Num1);

                stringstream ss;
                ss << fixed << setprecision(2);
                ss << "sqrt(" << Num1 << ") = " << AllResult;
                AllRecord = ss.str();

                AllHistory.push_back(AllRecord);
                SavePermanentHistory(AllRecord);

                cout << "\nResult : " << AllRecord << endl;
            }
            else if (UserChoice == 'K' || UserChoice == 'k')
            {
                cout << "Enter Your Number : ";
                cin >> Num1;

                CubeRootLaw(Num1);

                stringstream ss;
                ss << fixed << setprecision(2);
                ss << "cbrt(" << Num1 << ") = " << AllResult;
                AllRecord = ss.str();

                AllHistory.push_back(AllRecord);
                SavePermanentHistory(AllRecord);

                cout << "\nResult : " << AllRecord << endl;
            }
            else if (UserChoice == '+' || UserChoice == '-' || UserChoice == '*' || UserChoice == '/')
            {
                cout << "Enter Your First Number : ";
                cin >> Num1;
                cout << "Enter Your Second Number : ";
                cin >> Num2;

                if (UserChoice == '+')
                {
                    AddLaw(Num1, Num2);

                    stringstream ss;
                    ss << fixed << setprecision(2);
                    ss << Num1 << " + " << Num2 << " = " << AllResult;
                    AllRecord = ss.str();

                    AllHistory.push_back(AllRecord);
                    SavePermanentHistory(AllRecord);
                }
                else if (UserChoice == '-')
                {
                    SubtractLaw(Num1, Num2);

                    stringstream ss;
                    ss << fixed << setprecision(2);
                    ss << Num1 << " - " << Num2 << " = " << AllResult;
                    AllRecord = ss.str();

                    AllHistory.push_back(AllRecord);
                    SavePermanentHistory(AllRecord);
                }
                else if (UserChoice == '*')
                {
                    MultiplyLaw(Num1, Num2);

                    stringstream ss;
                    ss << fixed << setprecision(2);
                    ss << Num1 << " * " << Num2 << " = " << AllResult;
                    AllRecord = ss.str();

                    AllHistory.push_back(AllRecord);
                    SavePermanentHistory(AllRecord);
                }
                else if (UserChoice == '/')
                {
                    if (Num2 == 0)
                    {
                        DivideLaw(Num1, Num2);
                        continue;
                    }
                    DivideLaw(Num1, Num2);

                    stringstream ss;
                    ss << fixed << setprecision(2);
                    ss << Num1 << " / " << Num2 << " = " << AllResult;
                    AllRecord = ss.str();

                    AllHistory.push_back(AllRecord);
                    SavePermanentHistory(AllRecord);
                }

                cout << "\nResult : " << AllRecord << endl;
            }
            else
            {
                cout << "Error : Choose Wrong Operator ? \n";
                continue;
            }
        }
        else if (UserChoice == 'H' || UserChoice == 'h')
        {
            cout << endl
                 << " > ALL HISTORY <\n"
                 << endl;
            FullHistory(AllHistory);
        }
        else if (UserChoice == 'M' || UserChoice == 'm')
        {
            AllHistory.clear();
            ofstream ClearFile("calc_history.txt", ios::trunc);
            ClearFile.close();

            cout << "\nAll Memory Successfully Cleared.\n";
        }
        else
        {
            cout << "\nCalculator OFF \n\n";
            Calc_On_Off = 0;
        }
    }

    return 0;
}