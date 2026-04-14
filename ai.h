#pragma once
#include <vector>
#include <iostream>
#include <string>
#include "advisement/advisement.h"
#include "features/features.h"

using namespace std;

class ai{
    public:
    advisement adv;   //advisement object 
    club clb;     //club object
    
    string usInput;        //Actual user input 

    vector <string> isoWords ;  //vector if isolated words from user input

    //dictionaries of keywords
    vector <string> advDictionary = {"Advice","Advicer","Advisement","Advisor","Advise","Classes","Credits","Semester","Schedule","Courses","Degree",};//main advisment menu
    vector <string> advMajors = {"CNT","Major","Computer Network Technology"};//major options
    vector <string> advGrad = {"Graduate","Graduation","Grad"}; //year plan menu
    vector <string> clbDictionary = {"Club","Clubs","Organizations","Activities","Extracurricular","Join"}; //main club menu
    vector <string> clbHrs = {"1","Hours and dates","Hours","Dates"}; //club hours and dates
    vector <string> locDict = {"Fiterman","Campus","Location","Murray","Address","Building","Directions","Where"};
    vector <string> finDict = {"Finaid","Financial","Aid","Money","Cost","FAFSA","TAP","Tuition","Scholarship","Grant","Loan","Payment"};
    vector <string> trnDict = {"Transfer","Transferring","Bachelor","University","Four-year"}; //transfer menu
    vector<string> advQuestionCredits = {"1", "credits", "credit", "how many credits", "semester credits"};
    vector<string> advQuestionClasses = {"2", "classes", "class", "courses", "what classes"};
    vector<string> advQuestionRemaining = {"3", "remaining credits", "credits left", "still need", "how many credits do i still need"};
    vector<string> advQuestionDegreeWorks = {"4", "degreeworks", "degree works", "degree work"};

    vector<string> advMajorCNT = {"1", "cnt", "computer network technology"};
    vector<string> advMajorGIS = {"2", "gis", "geographic information science"};
    vector<string> advMajorCIS = {"3", "cis", "computer information systems"};
    vector<string> advMajorCS = {"4", "comp sci", "computer science","cs"};

    vector<string> advPlan2Year = {"1", "2 year", "2 years", "2 year plan", "two year", "two year plan"};
    vector<string> advPlan3Year = {"2", "3 year", "3 years", "3 year plan", "three year", "three year plan"};

    vector<string> advSemester1 = {"1", "semester 1", "first semester", "sem 1"};
    vector<string> advSemester2 = {"2", "semester 2", "second semester", "sem 2"};
    vector<string> advSemester3 = {"3", "semester 3", "third semester", "sem 3"};
    vector<string> advSemester4 = {"4", "semester 4", "fourth semester", "sem 4"};
    vector<string> advSemester5 = {"5", "semester 5", "fifth semester", "sem 5"};


     
    
    void universalCheck(int&,const vector <string> &,int);
    
    void wordsIsolation();

    //void advChecker(int&);
   
    //void clbChecker(int&);

};