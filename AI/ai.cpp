#include "ai.h"






void ai::advChecker(){            //checks if users output matches with dictionary
    for (string i: advDictionary){
        if(usInput == i){
            adv.advisementOPT();
        }
    }
}


void ai::clbChecker(){  //checks if users output matches with dictionary
    for (string i: clbDictionary){
        if(usInput == i){
            clb.ClubMenu();
        }
    }
}