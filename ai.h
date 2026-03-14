#pragma once
#include <vector>
#include <iostream>
#include "advisement/advisement.h"
#include "features/features.h"

using namespace std;

class ai{
    public:
    advisement adv;   //advisement object 
    club clb;     //club object
    
     

    string usInput;        //Actual user input 



    //dictionaries of keywords
    vector <string> advDictionary = {"Advice","Advicer","Advicement"};//main advisment menu
    vector <string> advMajors = {"CNT","Major","Computer Network Technology"};//major options
    vector <string> advGrad = {"Graduate","Graduation","Grad"}; //year plan menu
    vector <string> clbDictionary = {"Club","Clubs",}; //main club menu
    vector <string> clbHrs = {"Hours and dates","Hours","Dates"};
    
    


   void advChecker(int&);
   
   void clbChecker(int&);

};