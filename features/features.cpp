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
} //TODO add more functions for each club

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





void Finaid::finAid(){      //Can be used in reading from user output
    cout<< "What would you like to know more about financial aids"<<endl;
    Finaid::FinaidMenu();
}

void Finaid::FinaidMenu(){          //Outputs Finaid options
    cout<<"1.Types of financial aid"<<endl;
    cout<<"2.Financial Aid office hours"<<endl;
    cout<<"3.How to contact the Financial Aid office"<<endl;
    cout<<"4.Return to main menu"<<endl;
}

void Finaid::tpsOfFinaid(){   //Types of financial aid from 1. FinaidMenu()
    cout<<"1.Grants"<<endl;
    cout<<"2.Loans"<<endl;
    cout<<"3.Scholarships"<<endl;
    cout<<"4.Return to Financial Assistance"<<endl;
    cout<<"5.Return to the Main Menu"<<endl;   
}

void Finaid::finGrants(){    //1. Grants from tpsOfFinaid()
    cout<<"A financial aid grant is a grant funding to BMCC that you do not have to pay back. To apply for a financial aid grant, click here.";
    cout<<"At the age of 24, a student can get an independent grant that is based on their taxes.";
    cout<<"Before the age of 24, you are considered a dependent student and your grant will be based on your parent's taxes.";
    cout<<"For more information on grants, you can read about them on the fafsa website."<<endl;
}

void Finaid::finLoans(){   //2. Loans from tpsOfFinaid()
    cout<<"Loans are a grant that you must pay back. There are two types of loans:";
    cout<<"Subsidized loans Do not incur interest.";
    cout<<"Unsubsidized loans incur interest the moment they are taken out.";
    cout<<"Loans are not based off of your income from fafsa,"; 
    cout<<"but you do need to fill out a fafsa form to obtain loans."; 
    cout<<"You can fill out a fasfa form here. You can read more about loans as well here."<<endl;
}

void Finaid::finScholarships(){ //3. Scholarships from tpsOfFinaid()
    cout<<"A scholarship is a type of grant that does not need to be paid back. ";
    cout<<"There are many scholarships available for students for a multitude of occasions as well as essay based scholarships."; 
    cout<<"Students can apply for the moneyworks scholarship through their student portal.";
    cout<<"For more information on scholarships and the different scholarships you can apply for, click here."<<endl;
}

void Finaid::finAidOfficeHours(){ //financial aid office hours
    cout<<"The Panther Station is currently working remotely. Their office hours are: Monday-Friday, 9 a.m.- 5 p.m."<<endl;
}

void Finaid::finAidContact(){   //financial aid contact information
    cout<<"To contact the financial aid office, you can reach them by email at finaid@bmcc.cuny.edu, by phone number at: (212) 220-1430 of by live chat here."<<endl;
}
//---------------------------Location iformation------------------------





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

//TODO add more functions for each location



//----------------------Transfer info-------------

void Transfer::transfer(){    //Otputs transfer information
    cout<< "BMCC has articulation agreements with several four year colleges to";
    cout<<" allow you to seamlessly continue your education there."<<endl;
}