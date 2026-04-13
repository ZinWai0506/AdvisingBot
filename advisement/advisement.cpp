#include <iostream>
#include <string>
#include <fstream>
#include "advisement.h"
#include "../utils/utils.h"
#include <cctype>
using namespace std;

void advisement::divider() {
    printDivider();
}

void advisement::majors() {
    int questionChoice;
    int majorChoice;    //User should choose major
    int planChoice;
    int semesterChoice;
    string input;
    printHeader("Welcome to Chatbot Advising!");

    cout << "First let's start off by asking some important questions" << endl;
    cout << "so I can more fully understand what information you need!" << endl;
    cout << "First off: what question did you have?" << endl << endl;

    cout << "1. How many credits do I need to take this semester?" << endl;
    cout << "2. What classes do I have to take?" << endl;
    cout << "3. How many credits do I still need to take?" << endl;
    cout << "4. DegreeWorks." << endl;
    getUserInput(input);
    questionChoice = questionCheck(input);
    cout << endl;

    cout << "Your major is:" << endl;
    cout << "1. CNT" << endl;
    cout << "2. GIS" << endl;
    cout << "3. CIS" << endl;
    getUserInput(input);
    majorChoice = majorCheck(input);
    cout << endl;

    if (majorChoice != 1 && majorChoice != 2 && majorChoice != 3) {
        cout << "Invalid major selection. Returning to main menu." << endl;
        return;
    }

    cout << "Do you want to graduate on a 2 year plan or a 3 year plan? (Required):" << endl;
    cout << "[1] 2 year plan" << endl;
    cout << "[2] 3 year plan" << endl;

    getUserInput(input);
    planChoice = planCheck(input);

    // DegreeWorks does not require a semester selection.
    if (questionChoice == 4) {
        if (planChoice == 1 && majorChoice == 1) {
            degreeWorksCNT2Years();
            return;
        }
        else if (planChoice == 1 && majorChoice == 2) {
            degreeWorksGIS2years();
            return;
        }
        else if (planChoice == 1 && majorChoice == 3) {
            degreeWorksCIS2years();
            return;
        }
        else if (planChoice == 2 && majorChoice == 1) {
            degreeWorksCNT3Years();
            return;
        }
        else if (planChoice == 2 && majorChoice == 2) {
            degreeWorksGIS3years();
            return;
        }
        else if (planChoice == 2 && majorChoice == 3) {
            cout << "CIS does not have a 3 year plan yet. Returning to main menu. " << endl;
            return;
        }
        else {
            cout << "Invalid Input" << endl;
            divider();
            return;
        }
    }

    if (planChoice == 1) {
        printHeader("2 Years Plan");
        cout << "You will be at BMCC for 4 semester." << endl;
        cout << "What semester are you inquiring about?" << endl;
        cout << "[1] Semester (1)" << endl;
        cout << "[2] Semester (2)" << endl;
        cout << "[3] Semester (3)" << endl;
        cout << "[4] Semester (4)" << endl;

        getUserInput(input);
        semesterChoice = semesterCheck(input);
//Jeffrey added major choices on every semester choice to prevent users from accessing wrong major's advisement info
        if (semesterChoice == 1 && majorChoice == 1) {
            ifstream fin("advisement/CNT/2year_sem1.txt");      //READS from files
            string line;
            getline(fin, line);                                 //first line in each file is amount of credits per semester
            int credits = stoi(line);                           //converts credits from string to int

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CNT, you should take 16 credits for your first semester." << endl;
                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;
                cout << endl;

                while (getline(fin, line)) {            //READS Line by Line and OUTPUTS info for 1st semester
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;
                cout << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT2Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 1) {
            ifstream fin("advisement/CNT/2year_sem2.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CNT, you should take 16 credits for your second semester." << endl;
                cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - 16;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT2Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 1) {
            ifstream fin("advisement/CNT/2year_sem3.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CNT, you should take 16 credits for your third semester." << endl;
                cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + 16);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT2Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 1) {
            ifstream fin("advisement/CNT/2year_sem4.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CNT, you should take 12 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + 16 + 16);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT2Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 1 && majorChoice == 3) {
            ifstream fin("advisement/CIS/2year_sem1CIS.txt");      
            string line;
            getline(fin, line);                                    
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CIS, you should take 15 credits for your first semester." << endl;
                cout << "For your 1st semester as a CIS student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;
                cout << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a CIS student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;
                cout << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 3) {
            ifstream fin("advisement/CIS/2year_sem2CIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CIS, you should take 15 credits for your second semester." << endl;
                cout << "For your 2nd semester as a CIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a CIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - 15;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 3) {
            ifstream fin("advisement/CIS/2year_sem3CIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CIS, you should take 15 credits for your third semester." << endl;
                cout << "For your 3rd semester as a CIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a CIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (15 + 15);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 3) {
            ifstream fin("advisement/CIS/2year_sem4CIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CIS, you should take 15 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a CIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a CIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (15 + 15 + 15);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 1 && majorChoice == 2) {
            ifstream fin("advisement/GIS/2year_sem1GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for GIS, you should take 17 credits for your first semester." << endl;
                cout << "For your 1st semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 2) {
            ifstream fin("advisement/GIS/2year_sem2GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for GIS, you should take 15 credits for your second semester." << endl;
                cout << "For your 2nd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - 17;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 2) {
            ifstream fin("advisement/GIS/2year_sem3GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for GIS, you should take 15 credits for your third semester." << endl;
                cout << "For your 3rd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - (17 + 15);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 2) {
            ifstream fin("advisement/GIS/2year_sem4GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for GIS, you should take 15 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - (17 + 15 + 15);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS2years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else {
            cout << "Invalid Input" << endl;
            divider();
        }
    }
    //CIS does not have a 3 year plan.
    else if (planChoice == 2 && majorChoice == 3){
        cout << "CIS does not have a 3 year plan yet. Returning to main menu. " << endl;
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
        getUserInput(input);
        semesterChoice = semesterCheck(input);

        if (semesterChoice == 1 && majorChoice == 1) {
            ifstream fin("advisement/CNT/3year_sem1.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CNT, you should take 10 credits for your first semester." << endl;
                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 1) {
            ifstream fin("advisement/CNT/3year_sem2.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CNT, you should take 13 credits for your second semester." << endl;
                cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - 10;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 1) {
            ifstream fin("advisement/CNT/3year_sem3.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CNT, you should take 12 credits for your third semester." << endl;
                cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 1) {
            ifstream fin("advisement/CNT/3year_sem4.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CNT, you should take 13 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + 12);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 5 && majorChoice == 1) {
            ifstream fin("advisement/CNT/3year_sem5.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CNT, you should take 12 credits for your fifth semester." << endl;
                cout << "For your 5th semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 5th semester as a CNT student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + 12 + 13);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCNT3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 1 && majorChoice == 2) {
            ifstream fin("advisement/GIS/3year_sem1GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for GIS, you should take 10 credits for your first semester." << endl;
                cout << "For your 1st semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS3years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 2) {
            ifstream fin("advisement/GIS/3year_sem2GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for GIS, you should take 14 credits for your second semester." << endl;
                cout << "For your 2nd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - 10;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS3years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 2) {
            ifstream fin("advisement/GIS/3year_sem3GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for GIS, you should take 13 credits for your third semester." << endl;
                cout << "For your 3rd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - (10 + 14);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS3years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 2) {
            ifstream fin("advisement/GIS/3year_sem4GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for GIS, you should take 13 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - (10 + 14 + 13);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS3years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 5 && majorChoice == 2) {
            ifstream fin("advisement/GIS/3year_sem5GIS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for GIS, you should take 12 credits for your fifth semester." << endl;
                cout << "For your 5th semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 5th semester as a GIS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 62 - (10 + 14 + 13 + 13);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksGIS3years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else {
            cout << "Invalid Input" << endl;
            divider();
        }
    }

    else {
        cout << "Invalid Input" << endl;
        divider();
    }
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
void advisement::degreeWorksCIS2years() {
    ifstream fin("advisement/CIS/degreeworks_cis_2years.txt");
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
}

void advisement::degreeWorksGIS2years() {
    ifstream fin("advisement/GIS/degreeworks_gis_2years.txt");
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

void advisement::degreeWorksGIS3years() {
    ifstream fin("advisement/GIS/degreeworks_gis_3years.txt");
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


string advisement::makeLower(string text) {
    for (int i = 0; i < text.length(); i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

int advisement::questionCheck(string input) {
    input = makeLower(input);

    if (input == "1" || input == "credits" || input == "credit" || input == "how many credits" || input == "semester credits") {
        return 1;
    }
    else if (input == "2" || input == "classes" || input == "class" || input == "courses" || input == "what classes") {
        return 2;
    }
    else if (input == "3" || input == "remaining credits" || input == "credits left" || input == "still need" || input == "how many credits do i still need") {
        return 3;
    }
    else if (input == "4" || input == "degreeworks" || input == "degree works" || input == "degree work") {
        return 4;
    }

    return -1;
}

int advisement::majorCheck(string input) {
    input = makeLower(input);

    if (input == "1" || input == "cnt" || input == "computer network technology") {
        return 1;
    }
    else if (input == "2" || input == "gis" || input == "geographic information science") {
        return 2;
    }
    else if (input == "3" || input == "cis" || input == "computer information systems") {
        return 3;
    }

    return -1;
}

int advisement::planCheck(string input) {
    input = makeLower(input);

    if (input == "1" || input == "2 year" || input == "2 years" || input == "2 year plan" || input == "two year" || input == "two year plan") {
        return 1;
    }
    else if (input == "2" || input == "3 year" || input == "3 years" || input == "3 year plan" || input == "three year" || input == "three year plan") {
        return 2;
    }

    return -1;
}

int advisement::semesterCheck(string input) {
    input = makeLower(input);

    if (input == "1" || input == "semester 1" || input == "first semester" || input == "sem 1") {
        return 1;
    }
    else if (input == "2" || input == "semester 2" || input == "second semester" || input == "sem 2") {
        return 2;
    }
    else if (input == "3" || input == "semester 3" || input == "third semester" || input == "sem 3") {
        return 3;
    }
    else if (input == "4" || input == "semester 4" || input == "fourth semester" || input == "sem 4") {
        return 4;
    }
    else if (input == "5" || input == "semester 5" || input == "fifth semester" || input == "sem 5") {
        return 5;
    }

    return -1;
}