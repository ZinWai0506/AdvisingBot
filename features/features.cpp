#include "features.h"
#include <iostream>
using namespace std;




void club::clubInfo(){    //Can be used in reading from user output
    cout<< "What would you like to know more about clubs?"<<endl;
    club::ClubMenu();
}
 
  

void club::ClubMenu(){               //Outputs clubs options
    cout<<"1.Club hours and dates"<<endl;
    cout<<"2.How to contact OSA"<<endl;
    cout<<"3.List of clubs"<<endl;
    cout<<"4.How to create a club"<<endl;
    cout<<"5.How to register for a club"<<endl;
    cout<<"6.Return to main menu"<<endl;
}



void club::ClbHours(){  //outputs club hours
    cout<<"Club hours are on Wednesdays from 2:00 p.m. - 3:50 p.m"<<endl;
}

void club::ClbList(){
    cout<<"Which club would you like to know about?"<<endl;
    cout<<"1. Accounting Club"<<endl;
    cout<<"2. Badminton Club"<<endl;
    cout<<"3. Building a Brighter African Diaspora"<<endl;
    cout<<"4. Center Stage Club"<<endl;
    cout<<"5. Chess Club"<<endl;
    cout<<"6. Chinese Cultural Association"<<endl;
    cout<<"7. College Discovery Club"<<endl;
    cout<<"8. Communication Studies Club"<<endl;
    cout<<"9. Computer Programming Club"<<endl;
    cout<<"10. Corporate Engagement Club"<<endl;
    cout<<"11. Economics, Equality and Environment Club"<<endl;
    cout<<"12. Finance and Banking Club"<<endl;
    cout<<"13. French Speaking World"<<endl;
    cout<<"14. Guinean Students Association"<<endl;
    cout<<"15. Health & Wellness Club"<<endl;
    cout<<"16. Health Information Technology Club"<<endl;
    cout<<"17. International Student Club"<<endl;
    cout<<"18. Life Drawing Club"<<endl;
    cout<<"19. Music, Fashion, Art; Creativity and..."<<endl;
    cout<<"20. Muslim Students Association"<<endl;
    cout<<"21. General list of Spring 2021 clubs"<<endl;
    cout<<"22. Return to club menu"<<endl;
    cout<<"23. Return to main menu"<<endl;
}

void club::crtClub(){
    cout<<"Any group of students wishing to organize a club at BMCC is required to register ";
    cout<<"with the Office of Student Activities. Students must have at least a 2.0 GPA,";
    cout<<" registered for at least 6 credits, and have completed 12 BMCC credits. ";
    cout<<"For more information on creating a club, https://www.bmcc.cuny.edu/student-affairs/student-activities/clubs/start-a-club/"<<endl;
}

void club::rgstrClub(){

}
void club::OSA(){       //outputs OSA contact information
    cout<<"You can contact OSA by calling 212-220-8000"<<endl;
    cout<<" or by email at: osa@bmcc.cuny.edu"<<endl;
}




//-----------------------------------------financial aid------------------------







void Finaid::FinaidMenu(){          //Outputs Finaid options
    cout<<"1.Types of financial aid"<<endl;
    cout<<"2.Financial Aid office hours"<<endl;
    cout<<"3.How to contact the Financial Aid office"<<endl;
    cout<<"4.Return to main menu"<<endl;
}


void Finaid::finAid(){      //Can be used in reading from user output
    cout<< "What would you like to know more about financial aids"<<endl;
    Finaid::FinaidMenu();
}



//---------------------------Location iformation--------------





void locationInf::location(){    //Can be used in reading from user output
    cout<< "What location are you looking for?"<<endl;
    locationInf::LocationMenu();
}

void locationInf::LocationMenu(){        //Outputs Location options
    cout<<"1.Fiterman hall"<<endl; 
    cout<<"2.Murray"<<endl;
    cout<<"3.Main campus"<<endl;
    cout<<"4.Return to main menu"<<endl;
}



//----------------------Transfer info-------------

void Transfer::transfer(){    //Otputs transfer information
    cout<< "BMCC has articulation agreements with several four year colleges to";
    cout<<" allow you to seamlessly continue your education there."<<endl;
}