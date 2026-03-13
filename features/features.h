using namespace std;
#include <iostream>
#pragma once


class features{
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

    
    
    void clubInfo(){    //Can be used in reading from user output
        cout<< "What would you like to know more about clubs?"<<endl;
        ClubMenu();
    }
    void finAid(){      //Can be used in reading from user output
        cout<< "What would you like to know more about financial aids"<<endl;
        FinaidMenu();
    }
    void location(){    //Can be used in reading from user output
        cout<< "What location are you looking for?"<<endl;
        LocationMenu();
    }




    
    void transfer(){    //Otputs transfer information
        cout<< "BMCC has articulation agreements with several four year colleges to";
        cout<<" allow you to seamlessly continue your education there."<<endl;
    }



    void ClubMenu(){               //Outputs clubs options
        cout<<"1.Club hours and dates"<<endl;
        cout<<"2.How to contact OSA"<<endl;
        cout<<"3.List of clubs"<<endl;
        cout<<"4.How to create a club"<<endl;
        cout<<"5.How to register for a club"<<endl;
        cout<<"6.Return to main menu"<<endl;
    }

    void FinaidMenu(){          //Outputs Finaid options
        cout<<"1.Types of financial aid"<<endl;
        cout<<"2.Financial Aid office hours"<<endl;
        cout<<"3.How to contact the Financial Aid office"<<endl;
        cout<<"4.Return to main menu"<<endl;
    }

    void LocationMenu(){        //Outputs Location options
        cout<<"1.Fiterman hall"<<endl; 
        cout<<"2.Murray"<<endl;
        cout<<"3.Main campus"<<endl;
        cout<<"4.Return to main menu"<<endl;
    }


    void ClbHours(){
        cout<<"Club hours are on Wednesdays from 2:00 p.m. - 3:50 p.m"<<endl;

    }
};
