#include <iostream>
#include <string>
#include <fstream>
#include "advisement.h"
#include "utils.h"

using namespace std;

void advisement::printAndSave(ofstream &, string text)// instead of writing cout and fout every time, I made this function to do both together
{
    cout << text << endl;
}

void advisement::divider(ofstream &) {
    printDivider();
}

void advisement::CNT() {
    int questionChoice;
    int planChoice;
    int semesterChoice;
    ofstream fout;
    printHeader("Welcome to Chatbot Advising!");

    cout << "First let's start off by asking some important questions" << endl;
    cout << "so I can more fully understand what information you need!" << endl;
    cout << "First off: what question did you have?" << endl << endl;

    cout << "1. How many credits do I need to take this semester?" << endl;
    cout << "2. What classes do I have to take?" << endl;
    cout << "3. How many credits do I still need to take?" << endl;
    cout << "4. DegreeWorks." << endl;
    getUserInput(questionChoice);
    cout << endl;

    cout << "Do you want to graduate on a 2 year plan or a 3 year plan? (Required):" << endl;
    cout << "[1] 2 year plan" << endl;
    cout << "[2] 3 year plan" << endl;

    getUserInput(planChoice);

    if (planChoice == 1) {
        printHeader("2 Years Plan");
        cout << "You will be at BMCC for 4 semester." << endl;
        cout << "What semester are you inquiring about?" << endl;
        cout << "[1] Semester (1)" << endl;
        cout << "[2] Semester (2)" << endl;
        cout << "[3] Semester (3)" << endl;
        cout << "[4] Semester (4)" << endl;

        getUserInput(semesterChoice);

        if (semesterChoice == 1) {
            ifstream fin("advisement/CNT/2year_sem1.txt");      //READS from files
            string line;                                            
            getline(fin, line);                                 //first line in each file is amout of credits per semester
            int credits = stoi(line);                           //converts credits from string to int

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 2 year plan for CNT, you should take 16 credits for your first semester.");
                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                fout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                printAndSave(fout, "**During your program you MUST take at least ONE Writing Intensive (WI) course");
                cout << endl;
                fout << endl;

                while (getline(fin, line)) {            //READS Line by Line and OUTPUTS info for 1st semester
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }

                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 1st semester as a CNT student you should plan to take:");
                printAndSave(fout, "**During your program you MUST take at least ONE Writing Intensive (WI) course");
                cout << endl;
                fout << endl;

                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }

                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - credits;
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT2Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 2) {
            ifstream fin("advisement/CNT/2year_sem2.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 2 year plan for CNT, you should take 16 credits for your second semester.");
                printAndSave(fout, "For your 2nd semester as a CNT student you should plan to take:");

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }

                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 2nd semester as a CNT student you should plan to take:");

                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }

                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT2Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 3) {
            ifstream fin("advisement/CNT/2year_sem3.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 2 year plan for CNT, you should take 16 credits for your third semester.");
                printAndSave(fout, "For your 3rd semester as a CNT student you should plan to take:");

                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }

                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 3rd semester as a CNT student you should plan to take:");

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }

                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + 16 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT2Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 4) {
            ifstream fin("advisement/CNT/2year_sem4.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 2 year plan for CNT, you should take 12 credits for your fourth semester.");
                printAndSave(fout, "For your 4th semester as a CNT student you should plan to take:");

                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }

                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 4th semester as a CNT student you should plan to take:");

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }

                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + 16 + 16 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT2Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else {
            printAndSave(fout, "Invalid Input");
            divider(fout);
        }
    }

    else if (planChoice == 2) {
        printHeader("3 Years Plan");
        cout << "You will be at BMCC for 5 semester." << endl;
        cout << "What semester are you inquiring about?" << endl;
        cout << "[1] Semester (1)" << endl;
        cout << "[2] Semester (2)" << endl;
        cout << "[3] Semester (3)" << endl;
        cout << "[4] Semester (4)" << endl;
        cout << "[5] Semester (5)" << endl;
        getUserInput(semesterChoice);

        if (semesterChoice == 1) {
            ifstream fin("advisement/CNT/3year_sem1.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);
            if (questionChoice == 1) {
                printAndSave(fout, "Following a 3 year plan for CNT, you should take 10 credits for your first semester.");
                printAndSave(fout, "For your 1st semester as a CNT student you should plan to take:");
                printAndSave(fout, "**During your program you MUST take at least ONE Writing Intensive (WI) course");

                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }

                divider(fout);
            }else if (questionChoice == 2) {
                printAndSave(fout, "For your 1st semester as a CNT student you should plan to take:");
                printAndSave(fout, "**During your program you MUST take at least ONE Writing Intensive (WI) course");

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }

                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - credits;
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT3Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 2) {
            ifstream fin("advisement/CNT/3year_sem2.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 3 year plan for CNT, you should take 13 credits for your second semester.");
                printAndSave(fout, "For your 2nd semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }
                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 2nd semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }
                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT3Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 3) {
            ifstream fin("advisement/CNT/3year_sem3.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 3 year plan for CNT, you should take 12 credits for your third semester.");
                printAndSave(fout, "For your 3rd semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }
                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 3rd semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }
                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT3Years();
                return;
            }
            else
            {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 4) {
            ifstream fin("advisement/CNT/3year_sem4.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 3 year plan for CNT, you should take 13 credits for your fourth semester.");
                printAndSave(fout, "For your 4th semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }
                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 4th semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }
                divider(fout);
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + 12 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT3Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }

        else if (semesterChoice == 5) {
            ifstream fin("advisement/CNT/3year_sem5.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                printAndSave(fout, "Following a 3 year plan for CNT, you should take 12 credits for your fifth semester.");
                printAndSave(fout, "For your 5th semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    printAndSave(fout, "- " + line);
                }
                divider(fout);
            }
            else if (questionChoice == 2) {
                printAndSave(fout, "For your 5th semester as a CNT student you should plan to take:");
                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                    fout << "- " << line << endl;
                }
                divider(fout);
            }


            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + 12 + 13 + credits);
                printAndSave(fout, "You still need to take " + to_string(remainingCredits) + " credits to graduate.");
                divider(fout);
            }
            else if (questionChoice == 4) {
                fout.close();
                degreeWorksCNT3Years();
                return;
            }
            else {
                printAndSave(fout, "Invalid Input");
                divider(fout);
            }
        }



        else {
            printAndSave(fout, "Invalid Input");
            divider(fout);
        }
    }

    else 
    {
        printAndSave(fout, "Invalid Input");
        divider(fout);
    }

    fout.close();
}

void advisement::degreeWorksCNT2Years() {
    ifstream fin("advisement/CNT/degreeworks_cnt_2years.txt");
    string line;
    printHeader("2 Years Plan Degreeworks");

    while (getline(fin, line)) {
        if (line == "---") {
            printDivider();
        }
        else {
            cout << line << endl;
        }
    }
    fin.close();
}

void advisement::degreeWorksCNT3Years() {
    ifstream fin("advisement/CNT/degreeworks_cnt_3years.txt");
    string line;
    printHeader("3 Years Plan Degreeworks");

    while (getline(fin, line)) {
        if (line == "---") {
            printDivider();
        }
        else {
            cout << line << endl;
        }
    }
    fin.close();
}