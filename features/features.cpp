#include "features.h"
#include "../utils/utils.h"
#include "../ai.h"
#include <iostream>
#include <fstream>
using namespace std;


//TODO: instead of nested switches, maybe we can have each option be a function that 
//calls the next menu and so on, for example clubInfo() would call ClubMenu() 
//and then depending on user input it would call the corresponding function for that option. 
//This way we can avoid nested switches and make the code easier to read.





//TODO I still can do switches but here for each function, and then from switches I can also call my AI functions and compare words


// void club::clubInfo(){    //Can be used in reading from user output
//     cout<< "What would you like to know more about clubs?"<<endl;
//     club::ClubMenu();
// }
 
  

void club::ClubMenu(){               //Outputs clubs options
    int choice = 0;
    string strChoice;
    string input;
    ai assistant;

    // if (strChoice == "1" || strChoice == "2" || strChoice == "3" || strChoice == "4" || strChoice == "5" || strChoice == "6") {
    //     choice = stoi(strChoice);
    // } 
    // else {
    //     choice = 0;
    //     ai assistant;
    //     assistant.usInput = strChoice;
    //     //assistant.advChecker(choice);
    //     //assistant.clbChecker(choice);
    //     assistant.universalCheck(choice, assistant.advDictionary, 1);  //(choice, dictionary, value to assign if match)
    //     assistant.universalCheck(choice, assistant.clbDictionary, 2);   
    // }
    
    cout<< "What would you like to know more about clubs?"<<endl;
    cout<<"1.Club hours and dates"<<endl;
    cout<<"2.How to contact OSA"<<endl;
    cout<<"3.List of clubs"<<endl;
    cout<<"4.How to create a club"<<endl;
    cout<<"5.How to register for a club"<<endl;
    cout<<"6.Return to main menu"<<endl;
    getUserInput(input);
    assistant.usInput = input;

    vector<string> clubContact = {"2", "contact", "osa", "email", "phone"};
    vector<string> clubList = {"3", "list", "clubs", "all clubs"};
    vector<string> clubCreate = {"4", "create", "start club"};
    vector<string> clubRegister = {"5", "register", "join"};
    vector<string> clubBack = {"6", "back", "return", "menu"};
    // AI keyword checks

    assistant.universalCheck(choice, assistant.clbHrs, 1);
    if (choice == 0) assistant.universalCheck(choice, clubContact, 2);
    if (choice == 0) assistant.universalCheck(choice, clubList, 3);
    if (choice == 0) assistant.universalCheck(choice, clubCreate, 4);
    if (choice == 0) assistant.universalCheck(choice, clubRegister, 5);
    if (choice == 0) assistant.universalCheck(choice, clubBack, 6);

    switch (choice){
        case 1:
        ClbHours();
        break;
        case 2:
        OSA();
        break;
        case 3:
        ClbList();
        break;
        case 4:
        crtClub();
        break;
        case 5:
        rgstrClub();
        break;
        case 6:
        break;
        default:
        break;

    
    }
    
}



void club::ClbHours(){  //outputs club hours
    cout<<"Club hours are on Wednesdays from 2:00 p.m. - 3:50 p.m"<<endl;
}

void club::ClbList(){
    /*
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
    */
    ifstream file;
    file.open("features/Spring 2021 Club & SGA Information - Sheet1.csv");
    string line;

    

    //getline(file,line);             //getline reads one line of strings (without getline it would read word until the first space)
    //char coma = line.find(',');     //find() function is looking for specific character in string        

    //string names = line.substr(0,coma);     //substring() creates a specific string from some value to some value, in my case from beginning until coma

    //cout<< names <<endl;

    int lineCounter = 1;
   
    //vector <string> nameStore = {""};
    //int vecIndex = 0;

    while(getline(file,line)){      //getline reads line by line
        char coma = line.find(','); //line.find() searching for specific character
        string names = line.substr(0,coma); //creates subline between 0 (beginning) and character that you're looking for
        
        cout<< lineCounter << ".";          //just numeric value at the beginnig of each club
        cout << names <<endl;               
        lineCounter++;
    }
    file.close();


    file.open("features/Spring 2021 Club & SGA Information - Sheet1.csv");

    int choice;

    cout<< endl;
    cout<<"What club are you looking for?: ";
    getUserInput(choice);
    

    int curLine = 0;
    while (!file.eof()){        //eof() - is checking if file reached the end
        curLine++;              //counts lines so if users choice is same as counter it outputs the info and breaks
        getline(file,line);
        if (curLine == choice){
            cout<<line<<endl;       
        }
    }
    
    file.close();

} //TODO add more functions for each club

void club::crtClub(){
    cout<<"Any group of students wishing to organize a club at BMCC is required to register ";
    cout<<"with the Office of Student Activities. Students must have at least a 2.0 GPA,";
    cout<<" registered for at least 6 credits, and have completed 12 BMCC credits. ";
    cout<<"For more information on creating a club, https://www.bmcc.cuny.edu/student-affairs/student-activities/clubs/start-a-club/"<<endl;
}

void club::rgstrClub(){
    cout<<"If you wish to register for a club, you can do so by checking out the list of clubs here: https://docs.google.com/spreadsheets/d/1W5W8U1Zpm2G4hv4EiAVlqu0IxXKw0Q6XkY_NO7sVUEU/edit?gid=0#gid=0 and contacting the club by email."<<endl;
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
    int choice = 0;
    string input;
    ai assistant;
    cout<<"1.Types of financial aid"<<endl;
    cout<<"2.Financial Aid office hours"<<endl;
    cout<<"3.How to contact the Financial Aid office"<<endl;
    cout<<"4.Return to main menu"<<endl;
    getUserInput(input);
    assistant.usInput = input;
    assistant.universalCheck(choice, vector<string>{"1","types","aid types","financial aid types"}, 1);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"2","hours","office hours"}, 2);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"3","contact","email","phone"}, 3);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"4","back","return"}, 4);
    switch (choice){
        case 1:
        tpsOfFinaid();
        break;
        case 2:
        finAidOfficeHours();
        break;
        case 3:
        finAidContact();
        break;
        case 4:
        break;
    }
}

void Finaid::tpsOfFinaid(){   //Types of financial aid from 1. FinaidMenu()
    int choice = 0; 
    string input ;
    ai assistant;
    cout<<"1.Grants"<<endl;
    cout<<"2.Loans"<<endl;
    cout<<"3.Scholarships"<<endl;
    cout<<"4.Return to Financial Assistance"<<endl;
    cout<<"5.Return to the Main Menu"<<endl;

    getUserInput(input);
    assistant.usInput = input;

    assistant.universalCheck(choice, vector<string>{"1","grants"}, 1);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"2","loans"}, 2);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"3","scholarships"}, 3);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"4","back"}, 4);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"5","main menu","return"}, 5);
    switch (choice){
        case 1:
        finGrants();
        break;
        case 2:
        finLoans();
        break;
        case 3:
        finScholarships();
        break;
        case 4:
        FinaidMenu();
        break;
        case 5:
        break;
    }   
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
    int choice = 0;
    string input;
    ai assistant;

    cout<<"1.Fiterman hall"<<endl; 
    cout<<"2.Murray"<<endl;
    cout<<"3.Main campus"<<endl;
    cout<<"4.Return to main menu"<<endl;
    getUserInput(input);
    assistant.usInput = input;
    assistant.universalCheck(choice, vector<string>{"1","fiterman"}, 1);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"2","murray"}, 2);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"3","main","campus"}, 3);
    if (choice == 0) assistant.universalCheck(choice, vector<string>{"4","back","return"}, 4);
    switch (choice){
        case 1:
        locFiterman();
        break;
        case 2:
        locMurray();
        break;
        case 3:
        locMain();
        break;
        case 4:
        break;
    }
}

void locationInf::locFiterman(){
    cout<<"Fiterman Hall is located on 245 Greenwich St."<<endl;
}

void locationInf::locMurray(){
    cout<<"The Murray building is located on 70 Murray Street"<<endl;
}

void locationInf::locMain(){
    cout<<"The main campus is located on 199 Chambers st."<<endl;
}




//----------------------Transfer info-------------

void Transfer::transfer(){    //Otputs transfer information
    cout<< "BMCC has articulation agreements with several four year colleges to"<<endl;
    cout<<" allow you to seamlessly continue your education there."<<endl;
    cout<<endl;
    cout<<"As a CNT student, common transfer destinations include:"<<endl;
    cout<<"- NYC College of Technology (City Tech) - Computer Systems Technology"<<endl;
    cout<<"- City College of New York (CCNY) - Computer Science"<<endl;
    cout<<"- Baruch College - Computer Information Systems"<<endl;
    cout<<"- John Jay College of Criminal Justice - Computer Science and Information Security"<<endl;
    cout<<endl;
    cout<<"How to prepare for transfer:"<<endl;
    cout<<"- Maintain a GPA of 2.0 or higher (some schools require 2.5+)"<<endl;
    cout<<"- Complete your Associate's degree before transferring"<<endl;
    cout<<"- Meet with a transfer advisor at the BMCC Transfer Center"<<endl;
    cout<<"- Apply through CUNYfirst for CUNY schools"<<endl;
    cout<<endl;
    cout<<"BMCC Transfer Center: Room S-348, 199 Chambers St."<<endl;
    cout<<"Phone: (212) 220-8195"<<endl;
    cout<<"Website: www.bmcc.cuny.edu/transfer"<<endl;
}