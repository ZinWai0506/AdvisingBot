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

    vector <string> isoWords = {""};  //vector if isolated words from user input

    //dictionaries of keywords
    vector <string> advDictionary = {"Advice","Advicer","Advisement"};//main advisment menu
    vector <string> advMajors = {"CNT","Major","Computer Network Technology"};//major options
    vector <string> advGrad = {"Graduate","Graduation","Grad"}; //year plan menu
    vector <string> clbDictionary = {"Club","Clubs"}; //main club menu
    vector <string> clbHrs = {"Hours and dates","Hours","Dates"}; //club hours and dates
    vector <string> locDict = {"Fiterman","Main","Campus","Location","Murray"};
    vector <string> finDict = {"Finaid","Financial","Aid","Money","Cost","FAFSA","TAP"};
     
    
    void universalCheck(int&,vector <string>,int);
    
    void wordsIsolation();

    //void advChecker(int&);
   
    //void clbChecker(int&);

};