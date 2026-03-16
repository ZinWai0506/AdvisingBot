#include <iostream>
#include <string>
#include "advisement.h"
#include "utils.h"

using namespace std;

void advisement:: CNT(){
    int questionChoice;   // which question the user asks
    int planChoice;       // 2-year or 3-year plan
    int semesterChoice;   // semester number

    printHeader("Welcome to Chatbot Advising!");//using function from utils.h

    cout << "First let's start off by asking some important questions" << endl;
    cout << "so I can more fully understand what information you need!" << endl;
    cout << "First off: what question did you have?" << endl << endl;

    cout << "1. How many credits do I need to take this semester?" << endl;
    cout << "2. What classes do I have to take?" << endl;
    cout << "3. How many credits do I still need to take?" << endl;
    cout << "4. DegreeWorks." << endl;

    // Read user input for question choice
    getUserInput(questionChoice);
    cout << endl;
    cout << "Do you want to graduate on a 2 year plan or a 3 year plan? (Required):" << endl;
    cout << "[1] 2 year plan" << endl;
    cout << "[2] 3 year plan" << endl;
        // Read plan choice
    getUserInput(planChoice);
    if (planChoice == 1){
        printHeader("2 Years Plan");
        cout << endl;
        cout << "You will be at BMCC for 4 semester." << endl;;
        cout << "What semester are you inquiring about?" << endl;
        cout << "[1] Semester (1)" << endl;
        cout << "[2] Semester (2)" << endl;
        cout << "[3] Semester (3)" << endl;
        cout << "[4] Semester (4)" << endl;
        getUserInput(semesterChoice);

        if (semesterChoice == 1)
        {
            // Array storing all classes for semester 1
            string courses[] = {
                "ENG 101 English Composition",
                "MAT 150 Introduction to Statistics",
                "CSC 101 Principles in Information Technology and Computation",
                "ACC 122 Accounting Principles I",
                "BUS 104 Introduction to Business"
            };
            int credits = 16;
            if (questionChoice == 1){
                cout << "Following a 2 year plan for CNT, you should take "<< credits << " credits for your first semester.";
                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl << endl;
                for (int i = 0; i < 5; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
                
            }
            else if (questionChoice == 2){

                cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
                cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl << endl;
                for (int i = 0; i < 5; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
                
            }
            else if (questionChoice == 3 ){
                int remaindingCredits = 60 - credits;
                cout << "You still need to take " << remaindingCredits << " to graduate." << endl;
            }
            else if (questionChoice == 4){
                degreeWorks2Years();
            }
            else {
                cout << "Invalid Input" << endl;
            }
        }
        else if (semesterChoice == 2)
        {
        // Array storing all classes for semester 2
            string courses[] = {
                "ENG 201 Introduction to Literature",
                "CIS 165 Introduction to Operating Systems",
                "CSC 110 Computer Programming I",
                "SPE 100 Fundamentals of Public Speaking",
                "Program Elective-- choose from:   GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science"
            };
            int credits = 16;

            if (questionChoice == 1){
                cout << "Following a 2 year plan for CNT, you should take " << credits << " credits for your second semester." << endl;
                cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;
                
                for (int i = 0; i < 5; i++)
                {
                     cout << "- " << courses[i] << endl;
                }
            }
            else if (questionChoice == 2){

                cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;
                
                for (int i = 0; i < 5; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
            }
            else if (questionChoice == 3 ){
                int remaindingCredits = 60 - (16 + credits);
                cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
            }
            else if (questionChoice == 4){
                degreeWorks2Years();
            }
            else {
                cout << "Invalid Input" << endl;
            }
        }  
        else if (semesterChoice == 3)
        {
        // Array storing all classes for semester 3
            string courses[] = {
                "AST 110 General Astronomy",
                "CIS 255 Computer Software",
                "CIS 345 Telecommunication Network I",
                "Program Elective - GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science",
                 "World Cultures and Global Issues Elective"
            };
            int credits = 16;

            if (questionChoice == 1){
                cout << "Following a 2 year plan for CNT, you should take " << credits << " credits for your third semester." << endl;
                cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;
                
                for (int i = 0; i < 5; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
            }
            else if (questionChoice == 2){

                cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;
                
                for (int i = 0; i < 5; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
            }
            else if (questionChoice == 3 ){
                int remaindingCredits = 60 - (16 + 16 + credits);
                cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
            }
            else if (questionChoice == 4){
                degreeWorks2Years();
            }
            else {
                cout << "Invalid Input" << endl;
            }
        }
        else if (semesterChoice == 4)
        {
            // Array storing all classes for semester 4
            string courses[] = {
                "CIS 445 Telecommunication Network II",
                "CIS 455 Network Security",
                "CIS 440 Unix",
                "U.S. Experience in Its Diversity Elective"
            };
            int credits = 12;

            if (questionChoice == 1){
                cout << "Following a 2 year plan for CNT, you should take " << credits << " credits for your fourth semester." << endl;
                cout << "For your 4th semester as a CNT student you should plan to take:" << endl;
                
                for (int i = 0; i < 4; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
            }
            else if (questionChoice == 2){

                cout << "For your 4th semester as a CNT student you should plan to take:" << endl;
            
                for (int i = 0; i < 4; i++)
                {
                    cout << "- " << courses[i] << endl;
                }
            }
            else if (questionChoice == 3 ){
                int remaindingCredits = 60 - (16 + 16 + 16 + credits);
                cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
            }
            else if (questionChoice == 4){
                degreeWorks2Years();
            }
            else {
                cout << "Invalid Input" << endl;
            
            }
        }
        else 
        {
            cout << "Invalid Input" << endl;
        }

    }
    else if (planChoice == 2){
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

    if (semesterChoice == 1)
    {
        // Array storing all classes for semester 1
        string courses[] = {
            "ENG 100.5 Intensive English Composition",
            "MAT 150.5 Statistics with Algebra",
            "CSC 101 Principles in Information Technology and Computation"
        };
        int credits = 10;

        if (questionChoice == 1){
            cout << "Following a 3 year plan for CNT, you should take " << credits << " credits for your first semester." << endl;
            cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
            cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl << endl;
            for (int i = 0; i < 3; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 2){

            cout << "For your 1st semester as a CNT student you should plan to take:" << endl;
            cout << "**During your program you MUST take at least ONE Writing Intensive (WI) course" << endl << endl;
            for (int i = 0; i < 3; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 3 ){
            int remaindingCredits = 60 - credits;
            cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
        }
        else if (questionChoice == 4){
            degreeWorks3Years();
        }
        else {
            cout << "Invalid Input" << endl;
        }
    }
    else if (semesterChoice == 2)
    {
        // Array storing all classes for semester 2
        string courses[] = {
            "CIS 165 Introduction to Operating Systems",
            "CSC 110 Computer Programming I",
            "ACC 122 Accounting Principles I",
            "ENG 201 Introduction to Literature"
        };
        int credits = 13;

        if (questionChoice == 1){
            cout << "Following a 3 year plan for CNT, you should take " << credits << " credits for your second semester." << endl;
            cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 2){

            cout << "For your 2nd semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 3 ){
            int remaindingCredits = 60 - (10 + credits);
            cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
        }
        else if (questionChoice == 4){
            degreeWorks3Years();
        }
        else {
            cout << "Invalid Input" << endl;
        }
    }
    else if (semesterChoice == 3)
    {
        // Array storing all classes for semester 3
        string courses[] = {
            "BUS 104 Introduction to Business",
            "CIS 255 Computer Software",
            "CIS 345 Telecommunication Network I",
            "Program Elective - GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science"
        };
        int credits = 12;

        if (questionChoice == 1){
            cout << "Following a 3 year plan for CNT, you should take " << credits << " credits for your third semester." << endl;
            cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 2){

            cout << "For your 3rd semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 3 ){
            int remaindingCredits = 60 - (10 + 13 + credits);
            cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
        }
        else if (questionChoice == 4){
            degreeWorks3Years();
        }
        else {
            cout << "Invalid Input" << endl;
        }
    }
    else if (semesterChoice == 4)
    {
        // Array storing all classes for semester 4
        string courses[] = {
            "CIS 445 Telecommunication Network II",
            "CIS 455 Network Security",
            "AST 110 General Astronomy",
            "Program Elective - GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science"
        };
        int credits = 13;

        if (questionChoice == 1){
            cout << "Following a 3 year plan for CNT, you should take " << credits << " credits for your fourth semester." << endl;
            cout << "For your 4th semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 2){

            cout << "For your 4th semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 3 ){
            int remaindingCredits = 60 - (10 + 13 + 12 + credits);
            cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
        }
        else if (questionChoice == 4){
            degreeWorks3Years();
        }
        else {
            cout << "Invalid Input" << endl;
        }
    }
    else if (semesterChoice == 5)
    {
        // Array storing all classes for semester 5
        string courses[] = {
            "CIS 440 Unix",
            "World Cultures and Global Issues Elective",
            "U.S. Experience in Its Diversity Elective",
            "SPE 100 Fundamentals of Public Speaking"
        };
        int credits = 12;

        if (questionChoice == 1){
            cout << "Following a 3 year plan for CNT, you should take " << credits << " credits for your fifth semester." << endl;
            cout << "For your 5th semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 2){

            cout << "For your 5th semester as a CNT student you should plan to take:" << endl;
            for (int i = 0; i < 4; i++)
            {
                cout << "- " << courses[i] << endl;
            }
        }
        else if (questionChoice == 3 ){
            int remaindingCredits = 60 - (10 + 13 + 12 + 13 + credits);
            cout << "You still need to take " << remaindingCredits << " credits to graduate." << endl;
        }
        else if (questionChoice == 4){
            degreeWorks3Years();
        }
        else {
            cout << "Invalid Input" << endl;
        }
    }
    else 
    {
        cout << "Invalid Input" << endl;
    }
}

}
void advisement:: degreeWorks2Years(){
    printHeader("2 Years Plan Degreeworks");
    cout << "____Semester[1] (16 credits)____" << endl << endl;
    cout << "_ENG 101 English Composition" << endl;
    cout << "_MAT 150 Introduction to Statistics" << endl;
    cout << "_CSC 101 Principles in Information Technology and Computation" << endl;
    cout << "_ACC 122 Accounting Principles I" << endl;
    cout << "_BUS 104 Introduction to Business" << endl;
    printDivider();

    cout << "____Semester[2] (16 credits)____" << endl << endl;
    cout << "_ENG 201 Introduction to Literature" << endl;
    cout << "_CIS 165 Introduction to Operating Systems" << endl;
    cout << "_CSC 110 Computer Programming I" << endl;
    cout << "_SPE 100 Fundamentals of Public Speaking" << endl;
    cout << "_Program Elective - GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science" << endl;
    printDivider();

    cout << "____Semester[3] (16 credits)____" << endl << endl;
    cout << "_AST 110 General Astronomy" << endl;
    cout << "_CIS 255 Computer Software" << endl;
    cout << "_CIS 345 Telecommunication Network I" << endl;
    cout << "_U.S. Experience in Its Diversity Elective" << endl;
    cout << "_ Program Elective - GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science" << endl;
    printDivider();

    cout << "____Semester[4] (12 credits)____" << endl << endl;
    cout << "_CIS 445 Telecommunication Network II" << endl;
    cout << "_CIS 455 Network Security" << endl;
    cout << "_CIS 440 Unix" << endl;
    cout << "_World Cultures and Global Issues Elective " << endl;
    printDivider();
}
void advisement:: degreeWorks3Years(){
    printHeader("3 Years Plan Degreeworks");
    
    cout << "____Semester[1] (10 credits)____" << endl << endl;
    cout << "_ENG 100.5 Intensive English Composition" << endl;
    cout << "_MAT 150.5 Statistics with Algebra" << endl;
    cout << "_CSC 101 Principles in Information Technology and Computation" << endl;
    printDivider();

    cout << "____Semester[2] (13 credits)____" << endl << endl;
    cout << "_CIS 165 Introduction to Operating Systems" << endl;
    cout << "_CSC 110 Computer Programming I" << endl;
    cout << "_ACC 122 Accounting Principles I" << endl;
    cout << "_ENG 201 Introduction to Literature" << endl;
    printDivider();

    cout << "____Semester[3] (12 credits)____" << endl << endl;
    cout << "_BUS 104 Introduction to Business" << endl;
    cout << "_CIS 255 Computer Software" << endl;
    cout << "_CIS 345 Telecommunication Network I" << endl;
    cout << "_Program Elective _ - GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science" << endl;
    printDivider();

    cout << "____Semester[4] (13 credits)____" << endl << endl;
    cout << "_CIS 445 Telecommunication Network II" << endl;
    cout << "_CIS 455 Network Security" << endl;
    cout << "_AST 110 General Astronomy" << endl;
    cout << "_Program Elective- GIS 101 - Digital Earth   GIS 201 - Introduction to Geographic Methods   CIS 359 - Information Assurance   CIS 362 - Cloud Computing   CIS 364 - Mobile Device Programming   CIS 459 - Ethical Hacking and System Defense   CIS 490 - Introduction to Data Science" << endl;
    printDivider();

    cout << "____Semester[5] (12 credits)____" << endl << endl;
    cout << "_CIS 440 Unix" << endl;
    cout << "_World Cultures and Global IssuesElective" << endl;
    cout << "_U.S. Experience in Its Diversity Elective" << endl;
    cout << "_SPE 100 Fundamentals of Public Speaking" << endl;
    printDivider();
}
