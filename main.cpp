/*
github link: https://github.com/tomgcs/CSC211HGroupProjectCNT
 ---------- code to run program ----------
macOS/windows terminal:
g++ -I features -I advisement -I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp -o main && ./main

Windows PowerShell:
g++ -I features -I advisement -I utils main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp ai.cpp -o main.exe; if ($?) { ./main.exe }

code for tom's windows envirement only:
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
    int choice;
    string strChoice;
    bool currentlyRunning = true;

    //loops runs untill currentlyRunning is set to flase
    while (currentlyRunning) {
        choice =0; //resets choice every loop, so if user input is not vilid, it will not run any of the cases and will ask for input again
        strChoice = "";
        clearScreen();

        bmccLogo();
        printHeader("BMCC ADVISOR BOT - MAIN MENU");
        printMainMenu();

        if (cin.eof() || cin.fail()) break;

        getUserInput(strChoice);

        if (strChoice == "1" || strChoice == "2" || strChoice == "3" || strChoice == "4" || strChoice == "5" || strChoice == "6") {
            choice = stoi(strChoice);
        } 
        else {
            //choice = 0;
            ai *assistant = new ai;
            assistant->usInput = strChoice;
            assistant->universalCheck(choice, assistant->advDictionary, 1);  //(choice, dictionary, value to assign if match)
            /*assistant->universalCheck(choice, assistant->clbDictionary, 2);
            assistant->universalCheck(choice, assistant->finDict, 3);
            assistant->universalCheck(choice, assistant->locDict, 4);
            assistant->universalCheck(choice, assistant->trnDict, 5);
            */
            if (choice == 0) assistant->universalCheck(choice, assistant->clbDictionary, 2);
            if (choice == 0) assistant->universalCheck(choice, assistant->finDict, 3);
            if (choice == 0) assistant->universalCheck(choice, assistant->locDict, 4);
            if (choice == 0) assistant->universalCheck(choice, assistant->trnDict, 5);
            delete assistant;
            assistant = nullptr;

        }

        //main switch logic
        switch (choice) {
            // ---------- Advisement ----------
            case 1: {
                advisement *adv = new advisement;
                adv->majors();
                delete adv;
                adv = nullptr;
                tempPause();
                break;
            }
            // ------------- Clubs ------------
            case 2: {
                club *clb = new club;
                clb->ClubMenu();
                delete clb;
                clb = nullptr;
                tempPause();
                break;
            }
            // -------------- Financial Aid ---------------
            case 3: {
                Finaid *fin = new Finaid;
                fin->finAid();
                delete fin;
                fin = nullptr;
                tempPause();
                break;
            }
            // ------------ Campus Locations ------------
            case 4: {
                locationInf *loc = new locationInf;
                loc->location();
                delete loc;
                loc = nullptr;
                tempPause();
                break;
            }
            // ---------- Transfer Information ----------
            case 5: {
                Transfer *trn = new Transfer;
                trn->transfer();
                delete trn;
                trn = nullptr;
                tempPause();
                break;
            }
            // -------------- Exit Program --------------
            case 6: {
                clearScreen();
                bmccLogo();
                printHeader("THANK YOU FOR USING BMCC ADVISOR BOT");
                cout << "Best of luck with your studies!" << endl;
                cout << "Please visit bmcc.cuny.edu for more information." << endl;
                cout << endl;
                currentlyRunning = false;
                break;
            }
            default: {
                InvalidInputChecker();
                break;
            }
        }
    }
    return 0;
}