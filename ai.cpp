#include "ai.h"
#include "features/features.h"
#include "advisement/advisement.h"
#include "utils/utils.h"



//TODO if Checker find mathces it should assign choice from main to corresponding value
void ai::advChecker(int &choice){            //checks if users output matches with dictionary 
    for (string i: advDictionary){
        if(usInput == i || usInput == allLowerCase(i)){
            choice = 1;
        }
    }
    for (string i: advMajors){
        if(usInput == i || usInput == allLowerCase(i)){
            adv.PrintMajors();
        }
    }
     for (string i: advGrad){
        if(usInput == i|| usInput == allLowerCase(i)){
            adv.PrintYearPlan();
        }
    }
}



void ai::clbChecker(int &choice){  //checks if users output matches with dictionary
    for (string i: clbDictionary){
        if(usInput == i|| usInput == allLowerCase(i)){
            choice = 2;
        }
    }
}

