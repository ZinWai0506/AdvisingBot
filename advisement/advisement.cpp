#include <iostream>
#include <string>
#include <fstream>
#include "advisement.h"
#include "utils.h"

using namespace std;

void saveCommand(int questionChoice, int planChoice, int semesterChoice) {
    ofstream fout("commands.txt", ios::app);

    if (fout.is_open()) {
        fout << "Question Choice: " << questionChoice << endl;
        fout << "Plan Choice: " << planChoice << endl;
        fout << "Semester Choice: " << semesterChoice << endl;
        fout << "--------------------------" << endl;
        fout.close();
    }
}

void printAndSave(string text) {
    cout << text << endl;

    ofstream fout("output.txt", ios::app);
    if (fout.is_open()) {
        fout << text << endl;
        fout.close();
    }
}

void printDividerAndSave() {
    printDivider();

    ofstream fout("output.txt", ios::app);
    if (fout.is_open()) {
        fout << "----------------------------------------" << endl;
        fout.close();
    }
}

void showPastCommands() {
    ifstream fin("commands.txt");
    string line;

    cout << "\nPast Commands:" << endl;
    if (fin.is_open()) {
        while (getline(fin, line)) {
            cout << line << endl;
        }
        fin.close();
    }
    else {
        cout << "No previous commands found." << endl;
    }
}

void showPastOutputs() {
    ifstream fin("output.txt");
    string line;

    cout << "\nPast Outputs:" << endl;
    if (fin.is_open()) {
        while (getline(fin, line)) {
            cout << line << endl;
        }
        fin.close();
    }
    else {
        cout << "No previous outputs found." << endl;
    }
}

void advisement::CNT() {
    int questionChoice;
    int planChoice;
    int semesterChoice;

    printHeader("Welcome to Chatbot Advising!");

    showPastCommands();
    showPastOutputs();

    cout << endl;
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
        cout << endl;
        cout << "You will be at BMCC for 4 semester." << endl;
        cout << "What semester are you inquiring about?" << endl;
        cout << "[1] Semester (1)" << endl;
        cout << "[2] Semester (2)" << endl;
        cout << "[3] Semester (3)" << endl;
        cout << "[4] Semester (4)" << endl;

        getUserInput(semesterChoice);
        saveCommand(questionChoice, planChoice, semesterChoice);

        if (semesterChoice == 1) {
            string courses[] = {
                "ENG 101 English Composition",
                "MAT 150 Introduction to Statistics",
                "CSC 101 Principles in Information Technology and Computation",
                "ACC 122 Accounting Principles I",
                "BUS 104 Introduction to Business"
            };
            int credits = 16;

            if (questionChoice == 1) {
                printAndSave("Following a 2 year plan for CNT, you should take 16 credits for your first semester.");
                printAndSave("For your 1st semester as a CNT student you should plan to take:");
                printAndSave("**During your program you MUST take at least ONE Writing Intensive (WI) course");
                for (int i = 0; i < 5; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 1st semester as a CNT student you should plan to take:");
                printAndSave("**During your program you MUST take at least ONE Writing Intensive (WI) course");
                for (int i = 0; i < 5; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - credits;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks2Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 2) {
            string courses[] = {
                "ENG 201 Introduction to Literature",
                "CIS 165 Introduction to Operating Systems",
                "CSC 110 Computer Programming I",
                "SPE 100 Fundamentals of Public Speaking",
                "Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science"
            };
            int credits = 16;

            if (questionChoice == 1) {
                printAndSave("Following a 2 year plan for CNT, you should take 16 credits for your second semester.");
                printAndSave("For your 2nd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 5; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 2nd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 5; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks2Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 3) {
            string courses[] = {
                "AST 110 General Astronomy",
                "CIS 255 Computer Software",
                "CIS 345 Telecommunication Network I",
                "Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science",
                "World Cultures and Global Issues Elective"
            };
            int credits = 16;

            if (questionChoice == 1) {
                printAndSave("Following a 2 year plan for CNT, you should take 16 credits for your third semester.");
                printAndSave("For your 3rd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 5; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 3rd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 5; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + 16 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks2Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 4) {
            string courses[] = {
                "CIS 445 Telecommunication Network II",
                "CIS 455 Network Security",
                "CIS 440 Unix",
                "U.S. Experience in Its Diversity Elective"
            };
            int credits = 12;

            if (questionChoice == 1) {
                printAndSave("Following a 2 year plan for CNT, you should take 12 credits for your fourth semester.");
                printAndSave("For your 4th semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 4th semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (16 + 16 + 16 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks2Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }
        else {
            printAndSave("Invalid Input");
        }
    }

    else if (planChoice == 2) {
        printHeader("3 Years Plan");
        cout << endl;
        cout << "You will be at BMCC for 5 semester." << endl;
        cout << "What semester are you inquiring about?" << endl;
        cout << "[1] Semester (1)" << endl;
        cout << "[2] Semester (2)" << endl;
        cout << "[3] Semester (3)" << endl;
        cout << "[4] Semester (4)" << endl;
        cout << "[5] Semester (5)" << endl;

        getUserInput(semesterChoice);
        saveCommand(questionChoice, planChoice, semesterChoice);

        if (semesterChoice == 1) {
            string courses[] = {
                "ENG 100.5 Intensive English Composition",
                "MAT 150.5 Statistics with Algebra",
                "CSC 101 Principles in Information Technology and Computation"
            };
            int credits = 10;

            if (questionChoice == 1) {
                printAndSave("Following a 3 year plan for CNT, you should take 10 credits for your first semester.");
                printAndSave("For your 1st semester as a CNT student you should plan to take:");
                printAndSave("**During your program you MUST take at least ONE Writing Intensive (WI) course");
                for (int i = 0; i < 3; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 1st semester as a CNT student you should plan to take:");
                printAndSave("**During your program you MUST take at least ONE Writing Intensive (WI) course");
                for (int i = 0; i < 3; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - credits;
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks3Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 2) {
            string courses[] = {
                "CIS 165 Introduction to Operating Systems",
                "CSC 110 Computer Programming I",
                "ACC 122 Accounting Principles I",
                "ENG 201 Introduction to Literature"
            };
            int credits = 13;

            if (questionChoice == 1) {
                printAndSave("Following a 3 year plan for CNT, you should take 13 credits for your second semester.");
                printAndSave("For your 2nd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 2nd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks3Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 3) {
            string courses[] = {
                "BUS 104 Introduction to Business",
                "CIS 255 Computer Software",
                "CIS 345 Telecommunication Network I",
                "Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science"
            };
            int credits = 12;

            if (questionChoice == 1) {
                printAndSave("Following a 3 year plan for CNT, you should take 12 credits for your third semester.");
                printAndSave("For your 3rd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 3rd semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks3Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 4) {
            string courses[] = {
                "CIS 445 Telecommunication Network II",
                "CIS 455 Network Security",
                "AST 110 General Astronomy",
                "Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science"
            };
            int credits = 13;

            if (questionChoice == 1) {
                printAndSave("Following a 3 year plan for CNT, you should take 13 credits for your fourth semester.");
                printAndSave("For your 4th semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 4th semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + 12 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks3Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }

        else if (semesterChoice == 5) {
            string courses[] = {
                "CIS 440 Unix",
                "World Cultures and Global Issues Elective",
                "U.S. Experience in Its Diversity Elective",
                "SPE 100 Fundamentals of Public Speaking"
            };
            int credits = 12;

            if (questionChoice == 1) {
                printAndSave("Following a 3 year plan for CNT, you should take 12 credits for your fifth semester.");
                printAndSave("For your 5th semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 2) {
                printAndSave("For your 5th semester as a CNT student you should plan to take:");
                for (int i = 0; i < 4; i++) {
                    printAndSave("- " + courses[i]);
                }
                printDividerAndSave();
            }
            else if (questionChoice == 3) {
                int remainingCredits = 60 - (10 + 13 + 12 + 13 + credits);
                cout << "You still need to take " << remainingCredits << " credits to graduate." << endl;

                ofstream fout("output.txt", ios::app);
                if (fout.is_open()) {
                    fout << "You still need to take " << remainingCredits << " credits to graduate." << endl;
                    fout << "----------------------------------------" << endl;
                    fout.close();
                }
            }
            else if (questionChoice == 4) {
                degreeWorks3Years();
            }
            else {
                printAndSave("Invalid Input");
            }
        }
        else {
            printAndSave("Invalid Input");
        }
    }
    else {
        printAndSave("Invalid Input");
    }
}

void advisement::degreeWorks2Years() {
    printHeader("2 Years Plan Degreeworks");

    printAndSave("____Semester[1] (16 credits)____");
    printAndSave("_ENG 101 English Composition");
    printAndSave("_MAT 150 Introduction to Statistics");
    printAndSave("_CSC 101 Principles in Information Technology and Computation");
    printAndSave("_ACC 122 Accounting Principles I");
    printAndSave("_BUS 104 Introduction to Business");
    printDividerAndSave();

    printAndSave("____Semester[2] (16 credits)____");
    printAndSave("_ENG 201 Introduction to Literature");
    printAndSave("_CIS 165 Introduction to Operating Systems");
    printAndSave("_CSC 110 Computer Programming I");
    printAndSave("_SPE 100 Fundamentals of Public Speaking");
    printAndSave("_Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science");
    printDividerAndSave();

    printAndSave("____Semester[3] (16 credits)____");
    printAndSave("_AST 110 General Astronomy");
    printAndSave("_CIS 255 Computer Software");
    printAndSave("_CIS 345 Telecommunication Network I");
    printAndSave("_U.S. Experience in Its Diversity Elective");
    printAndSave("_Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science");
    printDividerAndSave();

    printAndSave("____Semester[4] (12 credits)____");
    printAndSave("_CIS 445 Telecommunication Network II");
    printAndSave("_CIS 455 Network Security");
    printAndSave("_CIS 440 Unix");
    printAndSave("_World Cultures and Global Issues Elective");
    printDividerAndSave();
}

void advisement::degreeWorks3Years() {
    printHeader("3 Years Plan Degreeworks");

    printAndSave("____Semester[1] (10 credits)____");
    printAndSave("_ENG 100.5 Intensive English Composition");
    printAndSave("_MAT 150.5 Statistics with Algebra");
    printAndSave("_CSC 101 Principles in Information Technology and Computation");
    printDividerAndSave();

    printAndSave("____Semester[2] (13 credits)____");
    printAndSave("_CIS 165 Introduction to Operating Systems");
    printAndSave("_CSC 110 Computer Programming I");
    printAndSave("_ACC 122 Accounting Principles I");
    printAndSave("_ENG 201 Introduction to Literature");
    printDividerAndSave();

    printAndSave("____Semester[3] (12 credits)____");
    printAndSave("_BUS 104 Introduction to Business");
    printAndSave("_CIS 255 Computer Software");
    printAndSave("_CIS 345 Telecommunication Network I");
    printAndSave("_Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science");
    printDividerAndSave();

    printAndSave("____Semester[4] (13 credits)____");
    printAndSave("_CIS 445 Telecommunication Network II");
    printAndSave("_CIS 455 Network Security");
    printAndSave("_AST 110 General Astronomy");
    printAndSave("_Program Elective - GIS 101 Digital Earth / GIS 201 Introduction to Geographic Methods / CIS 359 Information Assurance / CIS 362 Cloud Computing / CIS 364 Mobile Device Programming / CIS 459 Ethical Hacking and System Defense / CIS 490 Introduction to Data Science");
    printDividerAndSave();

    printAndSave("____Semester[5] (12 credits)____");
    printAndSave("_CIS 440 Unix");
    printAndSave("_World Cultures and Global Issues Elective");
    printAndSave("_U.S. Experience in Its Diversity Elective");
    printAndSave("_SPE 100 Fundamentals of Public Speaking");
    printDividerAndSave();
}