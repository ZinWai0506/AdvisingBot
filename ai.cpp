#include "ai.h"
#include "features/features.h"
#include "advisement/advisement.h"
#include "utils/utils.h"
#include <vector>
#include <string>


//from user input (if there is space between them, then it's separete words).
//Then I check each word separetely in my functions advChecke(), clbChecker() etc...

void ai::wordsIsolation(){      //Isolates each word and put them into vector isoWords
    isoWords.clear();
    string current = "";
    for(char i: usInput){
        if(!isspace(i)){
            current += i;
        }
        
        else if(!current.empty()){
                isoWords.push_back(current);
                current = "";
            
        }
    }
    if(!current.empty()){
        isoWords.push_back(current);
    }
}



//if Checker find mathces it should assign choice from main to corresponding value
// void ai::advChecker(int &choice){            //checks if users output matches with dictionary 

//     wordsIsolation(); //puts each word into vector isoWords
    

//     for (string keyword: advDictionary){

//         for (string word: isoWords){
//             if(allLowerCase(word) == allLowerCase(keyword)){
//                 choice = 1;
//             }
//         }
        
//     }
//     isoWords.clear();
// }



// void ai::clbChecker(int &choice){  //checks if users output matches with dictionary
//     wordsIsolation(); //puts each word into vector isoWords
    
//     for (string keyword: clbDictionary){
//         for (string word: isoWords){
//             if(allLowerCase(word) == allLowerCase(keyword)){
//                 choice = 2;
//             }
//         }
//     }
//     isoWords.clear();
// }


//TODO make functions for each part in first menu, then make functions for each part in inner menu






//It's a single checker function for where you should choose Dictionary as an argument
//for example Checker(choice, clbDictionary, number such as choice = number)
// is gonna compare each word with only words from clbDictionary
      
/*void ai::universalCheck(int &choice,const vector <string> &dictionary, int numOfChoice){ 
    //int &choice is your actual choice as string or number
    //vector <string> dictionary it's a dictionary that you want to use
    //int numOfChoice is actual number that you want to assign choise for

    wordsIsolation(); //puts each word into vector isoWords
    for (string word: isoWords){
        for (string keyword: dictionary){
            if(allLowerCase(word) == allLowerCase(keyword)){
                choice = numOfChoice;
            }
        }
    }
    for (const string& word : isoWords) {
        string lowerWord = allLowerCase(word);
        for (const string& keyword : dictionary) {
            if (lowerWord == allLowerCase(keyword)) {
                choice = numOfChoice;
                return; // Stop searching immediately
            }
        }
    }

    //isoWords.clear();

}*/
void ai::universalCheck(int &choice, const vector<string> &dictionary, int numOfChoice) 
    //int &choice is your actual choice as string or number
    //vector <string> dictionary it's a dictionary that you want to use
    //int numOfChoice is actual number that you want to assign choise for
{
    string lowerInput = allLowerCase(usInput);// Convert the entire user input to lowercase for case-insensitive comparison

    // Full input or phrase match
    for (const string& keyword : dictionary) {
        string lowerKeyword = allLowerCase(keyword); // Convert the current keyword to lowercase

        if (lowerInput == lowerKeyword || lowerInput.find(lowerKeyword) != string::npos) 
        // Check TWO conditions:
        // 1. Exact match (user typed exactly the keyword)
        // 2. Keyword exists somewhere inside the user sentence
        {
            choice = numOfChoice;   // If match found, assign the corresponding menu number
            return;// Stop checking further (we already found a match)
        }
    }

    // Single word match
    wordsIsolation();// Loop through each isolated word from user input

    for (const string& word : isoWords) // Loop through each isolated word from user input

    {
        for (const string& keyword : dictionary) {// Loop through each keyword again
            if (allLowerCase(word) == allLowerCase(keyword)) {  // Compare single word with keyword (case-insensitive)
                choice = numOfChoice;
                return;
            }
        }
    }
}