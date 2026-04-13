#pragma once
#include <iostream>
#include "../utils/utils.h" // top put this here so my utils work in features.cpp
using namespace std;




class club{    //All information about clubs
    public:
    /*
    void mainChoice(){  //CAN BE USEFUL IN MAIN                      //checks what option does user choose
        enum menuChoice{CLUB, FINAID, LOCATION, TRANSFER};   
        menuChoice userChoice;

        switch(userChoice){
            case 0:
            clubInfo();
            break;

            case 1:
            finAid();
            break;

            case 2:
            location();
            break;

            case 3:
            transfer();
            break;

            default:
            cout<<"Error features menuChoice";
            break;
        }

    }


    void clubChoice(){
        enum clubMenu{HOURS, OSA, LIST, CREATE, REGISTER};


    }
    */
    // void clubInfo();    //Can be used in reading from user output
    void ClubMenu();               //Outputs clubs options
    void ClbHours();  //outputs club hours
    void ClbList();
    void crtClub();
    void rgstrClub();
    void OSA();       //outputs OSA contact information

};




class Finaid{   //All information about Finaid
public:
    void FinaidMenu();          //Outputs Finaid options
    void finAid();     //Can be used in reading from user output 
    void tpsOfFinaid(); 
    void finAidOfficeHours();
    void finAidContact();
    void finGrants();
    void finLoans();
    void finScholarships();
};





class locationInf{ //All information about locations
    public:
    void location();    //Can be used in reading from user output
    void LocationMenu();        //Outputs Location options
    void locFiterman();
    void locMurray();
    void locMain();
};


class Transfer{  //All information about transfer
    public:
    void transfer();    //Otputs transfer information
};