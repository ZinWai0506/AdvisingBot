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
    vector <string> advDictionary = {"Advice","Advicer","Advisement","Advisor","Advise","Classes","Credits","Semester","Schedule","Courses","Degree"};//main advisment menu
    vector <string> advMajors = {"CNT","Major","Computer Network Technology"};//major options
    vector <string> advGrad = {"Graduate","Graduation","Grad"}; //year plan menu
    vector <string> clbDictionary = {"Club","Clubs","Organizations","Activities","Extracurricular","Join"}; //main club menu
    vector <string> clbHrs = {"Hours and dates","Hours","Dates"}; //club hours and dates
    vector <string> locDict = {"Fiterman","Campus","Location","Murray","Address","Building","Directions","Where"};
    vector <string> finDict = {"Finaid","Financial","Aid","Money","Cost","FAFSA","TAP","Tuition","Scholarship","Grant","Loan","Payment"};
    vector <string> trnDict = {"Transfer","Transferring","Bachelor","University","Four-year"}; //transfer menu
     
    
    void universalCheck(int&,const vector <string> &,int);
    
    void wordsIsolation();

    //void advChecker(int&);
   
    //void clbChecker(int&);

};