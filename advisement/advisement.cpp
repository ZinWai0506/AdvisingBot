#include <iostream>
#include <string>
#include <fstream>
#include "advisement.h"
#include "../utils/utils.h"
#include "../ai.h"
using namespace std;

void advisement::divider() {
    printDivider();
}

void advisement::majors() {
    int questionChoice = 0;
    int majorChoice = 0;    //User should choose major
    int planChoice = 0;
    int semesterChoice = 0;
    string input;
    ai assistant;
    printHeader("Welcome to Chatbot Advising!");

    cout << "First let's start off by asking some important questions" << endl;
    cout << "so I can more fully understand what information you need!" << endl;
    cout << "First off: what question did you have?" << endl << endl;

    cout << "1. How many credits do I need to take this semester?" << endl;
    cout << "2. What classes do I have to take?" << endl;
    cout << "3. How many credits do I still need to take?" << endl;
    cout << "4. DegreeWorks." << endl;
    getUserInput(input);
    assistant.usInput = input;
    assistant.universalCheck(questionChoice, assistant.advQuestionCredits, 1);
    if (questionChoice == 0) assistant.universalCheck(questionChoice, assistant.advQuestionClasses, 2);
    if (questionChoice == 0) assistant.universalCheck(questionChoice, assistant.advQuestionRemaining, 3);
    if (questionChoice == 0) assistant.universalCheck(questionChoice, assistant.advQuestionDegreeWorks, 4);
    cout << endl;

    if (questionChoice != 1 && questionChoice != 2 && questionChoice != 3 && questionChoice != 4) {
        cout << "Invalid question selection. Returning to main menu." << endl;
        return;
    }

    cout << "Your major is:" << endl;
    cout << "1. CNT" << endl;
    cout << "2. GIS" << endl;
    cout << "3. CIS" << endl;
    cout << "4. CS" << endl;
    getUserInput(input);
    assistant.usInput = input;
    assistant.universalCheck(majorChoice, assistant.advMajorCNT, 1);
    if (majorChoice == 0) assistant.universalCheck(majorChoice, assistant.advMajorGIS, 2);
    if (majorChoice == 0) assistant.universalCheck(majorChoice, assistant.advMajorCIS, 3);
    if (majorChoice == 0) assistant.universalCheck(majorChoice, assistant.advMajorCS, 4);
    cout << endl;

    if (majorChoice != 1 && majorChoice != 2 && majorChoice != 3 && majorChoice != 4) {
        cout << "Invalid major selection. Returning to main menu." << endl;
        return;
    }

    cout << "Do you want to graduate on a 2 year plan or a 3 year plan? (Required):" << endl;
    cout << "[1] 2 year plan" << endl;
    cout << "[2] 3 year plan" << endl;

    getUserInput(input);
    assistant.usInput = input;
    assistant.universalCheck(planChoice, assistant.advPlan2Year, 1);
    if (planChoice == 0) assistant.universalCheck(planChoice, assistant.advPlan3Year, 2);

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
        else if (planChoice == 1 && majorChoice == 4) {
            degreeWorksCS2Years();
            return;
        }
        else if (planChoice == 2 && majorChoice == 4) {
            degreeWorksCS3Years();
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
        assistant.usInput = input;
        assistant.universalCheck(semesterChoice, assistant.advSemester1, 1);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester2, 2);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester3, 3);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester4, 4);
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

        else if (semesterChoice == 1 && majorChoice == 4) {
            ifstream fin("advisement/CS/2year_sem1CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CS, you should take 16 credits for your first semester." << endl;
                cout << "For your 1st semester as a CS student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;
                cout << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a CS student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;
                cout << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS2Years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 4) {
            ifstream fin("advisement/CS/2year_sem2CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CS, you should take 14 credits for your second semester." << endl;
                cout << "For your 2nd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - 16;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS2Years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 4) {
            ifstream fin("advisement/CS/2year_sem3CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CS, you should take 18 credits for your third semester." << endl;
                cout << "For your 3rd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - (16 + 14);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS2Years();
                divider();
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 4) {
            ifstream fin("advisement/CS/2year_sem4CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 2 year plan for CS, you should take 15 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - (16 + 14 + 18);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS2Years();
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
        return;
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
        assistant.usInput = input;
        assistant.universalCheck(semesterChoice, assistant.advSemester1, 1);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester2, 2);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester3, 3);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester4, 4);
        if (semesterChoice == 0) assistant.universalCheck(semesterChoice, assistant.advSemester5, 5);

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

        else if (semesterChoice == 1 && majorChoice == 4) {
            ifstream fin("advisement/CS/3year_sem1CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CS, you should take 10 credits for your first semester." << endl;
                cout << "For your 1st semester as a CS student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 1st semester as a CS student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 2 && majorChoice == 4) {
            ifstream fin("advisement/CS/3year_sem2CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CS, you should take 14 credits for your second semester." << endl;
                cout << "For your 2nd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 2nd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - 10;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 3 && majorChoice == 4) {
            ifstream fin("advisement/CS/3year_sem3CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CS, you should take 14 credits for your third semester." << endl;
                cout << "For your 3rd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 3rd semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - (10 + 14);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 4 && majorChoice == 4) {
            ifstream fin("advisement/CS/3year_sem4CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CS, you should take 13 credits for your fourth semester." << endl;
                cout << "For your 4th semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 4th semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - (10 + 14 + 14);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS3Years();
                return;
            }
            else {
                cout << "Invalid Input" << endl;
                divider();
            }
        }

        else if (semesterChoice == 5 && majorChoice == 4) {
            ifstream fin("advisement/CS/3year_sem5CS.txt");
            string line;
            getline(fin, line);
            int credits = stoi(line);

            if (questionChoice == 1) {
                cout << "Following a 3 year plan for CS, you should take 12 credits for your fifth semester." << endl;
                cout << "For your 5th semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 2) {
                cout << "For your 5th semester as a CS student you should plan to take:" << endl;

                while (getline(fin, line)) {
                    cout << "- " << line << endl;
                }

                divider();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 63 - (10 + 14 + 14 + 13);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                divider();
            }
            else if (questionChoice == 4) {
                degreeWorksCS3Years();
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
    fin.close();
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

void advisement::degreeWorksCS2Years() {
    ifstream fin("advisement/CS/degreeworks_cs_2years.txt");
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

void advisement::degreeWorksCS3Years() {
    ifstream fin("advisement/CS/degreeworks_cs_3years.txt");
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
