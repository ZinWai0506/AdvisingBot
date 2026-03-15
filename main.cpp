/*

 ---------- code to run program ----------
macOS/windows terminal:
g++ -I features -I advisement -I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp -o main && ./main

Windows PowerShell:
g++ -I features -I advisement -I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp -o main.exe; if ($?) { ./main.exe }

code for tom's stupid MSVC bullshit windows envirement only:
C:\Users\Tom\build.bat /I features /I advisement /I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp; if ($?) { .\main.exe }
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
    //TODO what's the alternative to switches?
    
    int choice;
    string strChoice;
    bool currentlyRunning = true;

    //loops runs untill currentlyRunning is set to flase
    while (currentlyRunning) {
        clearScreen();

        bmccLogo();
        printHeader("BMCC ADVISOR BOT - MAIN MENU");
        printMainMenu();
        
        getUserInput(strChoice);

        if (strChoice == "1" || strChoice == "2" || strChoice == "3" || strChoice == "4" || strChoice == "5" || strChoice == "6") {
            choice = stoi(strChoice);
        } 
        else {
            choice = 0;
            ai assistant;
            assistant.usInput = strChoice;
            //assistant.advChecker(choice);
            //assistant.clbChecker(choice);
            assistant.universalCheck(choice, assistant.advDictionary, 1);  //(choice, dictionary, value to assign if match)
            assistant.universalCheck(choice, assistant.clbDictionary, 2);   
        }

        //main switch logic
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
                clb.ClubMenu();
                //getUserInput(choice);
                /*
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
                    */
                tempPause();
                break;
            }
            // -------------- Fincial Aid ---------------
            case 3: {//tpsOfFinaid()
                Finaid fin;
                fin.finAid();
                getUserInput(choice);
                /*switch (choice) {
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
                }  */
                tempPause();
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
            default: {
                cout << "INVALID INPUT! TRY AGAIN" << endl;
                tempPause();
                break;
            }
        }
    }

    return 0;

}