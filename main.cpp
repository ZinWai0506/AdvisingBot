/*

 ---------- code to run program ----------
macOS/windows terminal:
g++ -I features -I advisement -I utils -I AI main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp AI/ai.cpp -o main && ./main

Windows PowerShell:
g++ -I features -I advisement -I utils -I AI main.cpp features/features.cpp advisement/advisement.cpp utils/utils.cpp AI/ai.cpp -o main.exe; if ($?) { ./main.exe }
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
    //Tadii: CHANGES: Choice variable was 
    //transfered into utils.h because I need this variable to be accesible in ai.h
    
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

        choice = getUserInput(1, 6);
        
        //TODO create an object from ai.h and use variable 
        //usInput whenever user input isn't equal to integer(!variable choice)
        switch (choice) {
            case 1: {
                advisement adv;
                adv.advisementOPT();
                tempPause(); // placeholder - remove once advisement handles its own input
                break;
            }
            case 2: {
                club clb;
                clb.clubInfo();
                tempPause(); // placeholder - remove once clubs handles its own input
                break;
            }
            case 3: {
                Finaid fin;
                fin.finAid();
                tempPause(); // placeholder - remove once finaid handles its own input
                break;
            }
            case 4: {
                locationInf loc;
                loc.location();
                tempPause(); // placeholder - remove once location handles its own input
                break;
            }
            case 5: {
                Transfer trn;
                trn.transfer();
                tempPause(); // placeholder - remove once transfer handles its own input
                break;
            }
            case 6: {
                currentlyRunning = false;
                break;
            }
        }
    }

    return 0;

}