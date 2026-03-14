#pragma once
#include <vector>
#include <iostream>
#include "features.h"
#include "advisement.h"
using namespace std;

class ai{
    public:
    advisement adv;   //advisement object 
    club clb;     //club object

    string usInput;        //Actual user input 



    //dictionaries of keywords
    vector <string> advDictionary = {"advice","advicer", "advisement"};
    vector <string> clbDictionary = {"club","clubs"}; 

   void advChecker();
   void clbChecker();
};