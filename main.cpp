/*

 ---------- code to run program ----------
macOS/windows terminal:
g++ -I features -I advisement -I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp -o main && ./main

Windows PowerShell:
g++ -I features -I advisement -I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp -o main.exe; if ($?) { ./main.exe }
 -----------------------------------------

prof said need to use:
classes
files 
array 
vector 
pointer

*/

#include <iostream>
#include "utils/utils.h"
#include "features/features.h"
#include "advisement/advisement.h"
#include "ai.h"
using namespace std;


int main () {
    
    int choice;
    string strChoice;
    bool currentlyRunning = true;

    while (currentlyRunning) {
        clearScreen();
        bmccLogo();
        printHeader("BMCC ADVISOR BOT - MAIN MENU");
        cout << "1. Advisement" << endl;
        cout << "2. Club Information" << endl;
        cout << "3. Financial Aid" << endl;
        cout << "4. Campus Locations" << endl;
        cout << "5. Transfer Information" << endl;
        cout << "6. Exit" << endl;
        cout << endl;
        
        getUserInput(strChoice);

        if (strChoice == "1" || strChoice == "2" || strChoice == "3" ||
            strChoice == "4" || strChoice == "5" || strChoice == "6") {
            choice = stoi(strChoice);
        } else {
            choice = 0;
            ai assistant;
            assistant.usInput = strChoice;
            assistant.advChecker(choice);
            assistant.clbChecker(choice);
        }

        switch (choice) {
            // ---------- Advisement ----------
            case 1: {
                advisement adv;
                adv.advisementOPT();
                tempPause(); // placeholder
                break;
            }
            // ------------- Clubs ------------
            case 2: {
                club clb;
                clb.clubInfo();
                getUserInput(choice);
                switch (choice) {
                    case 1: {
                        clb.ClbHours();
                        tempPause();
                        break;
                    }
                    case 2: {
                        clb.OSA();
                        tempPause();
                        break;
                    }
                    case 3: {
                        clb.ClbList();
                        tempPause();
                        break;
                    }
                    case 4: {
                        clb.crtClub();
                        tempPause();
                        break;
                    }
                    case 5: {
                        //not ready
                        tempPause();
                        break;
                    }
                    case 6: {
                        //TODO make return to main menu
                        tempPause();
                        break;
                    }

                }
                //tempPause(); // placeholder
                break;
            }
            // -------------- Fincial Aid ---------------
            case 3: {//tpsOfFinaid()
                Finaid fin;
                fin.finAid();
                getUserInput(choice);
                switch (choice) {
                        //----------------types of financial aid-----------
                    case 1: {
                        fin.tpsOfFinaid();
                        getUserInput(choice);
                        switch (choice) {
                            case 1: {
                                fin.finGrants();
                                tempPause();
                                break;
                            }
                            case 2: {
                                fin.finLoans();
                                tempPause();
                                break;
                            }
                            case 3: {
                                fin.finScholarships();
                                tempPause();
                                break;
                            }
                            case 4: {
                                //TODO return to finAid menu
                                tempPause();
                                break;
                            }
                            case 5: {
                                //TODO return to main menu
                                tempPause();
                                break;
                            }
                       
                        }
                        break;

                        //-------------------------------------------------            
                    }
                    case 2: {
                        fin.finAidOfficeHours();
                        tempPause();
                        break;
                    }
                    case 3: {
                        fin.finAidContact();
                        tempPause();
                        break;
                    }
                    case 4: {
                        //TODO return to finAid menu
                        tempPause();
                        break;
                    }
                }   
                break;
                
            }
            // ------------ Campus Locations ------------
            case 4: {
                locationInf loc;
                loc.location();
                tempPause(); // placeholder
                break;
            }
            // ---------- Transfer Information ----------
            case 5: {
                Transfer trn;
                trn.transfer();
                tempPause(); // placeholder
                break;
            }
            // -------------- Exit Program --------------
            case 6: {
                currentlyRunning = false;
                break;
            }
        }
    }

    return 0;

}