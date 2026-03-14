#include "utils.h"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <limits>
using namespace std;

// not in use for now
// void welcomePrinter() {
//     cout << "          _____                    _____                    _____                    _____          " << endl;
//     cout << "         /\\    \\                  /\\    \\                  /\\    \\                  /\\    \\         " << endl;
//     cout << "        /::\\    \\                /::\\____\\                /::\\    \\                /::\\    \\        " << endl;
//     cout << "       /::::\\    \\              /::::|   |               /::::\\    \\              /::::\\    \\       " << endl;
//     cout << "      /::::::\\    \\            /:::::|   |              /::::::\\    \\            /::::::\\    \\      " << endl;
//     cout << "     /:::/\\:::\\    \\          /::::::|   |             /:::/\\:::\\    \\          /:::/\\:::\\    \\     " << endl;
//     cout << "    /:::/__\\:::\\    \\        /:::/|::|   |            /:::/  \\:::\\    \\        /:::/  \\:::\\    \\    " << endl;
//     cout << "   /::::\\   \\:::\\    \\      /:::/ |::|   |           /:::/    \\:::\\    \\      /:::/    \\:::\\    \\   " << endl;
//     cout << "  /::::::\\   \\:::\\    \\    /:::/  |::|___|______    /:::/    / \\:::\\    \\    /:::/    / \\:::\\    \\  " << endl;
//     cout << " /:::/\\:::\\   \\:::\\ ___\\  /:::/   |::::::::\\    \\  /:::/    /   \\:::\\    \\  /:::/    /   \\:::\\    \\ " << endl;
//     cout << "/:::/__\\:::\\   \\:::|    |/:::/    |:::::::::\\____\\/:::/____/     \\:::\\____\\/:::/____/     \\:::\\____\\" << endl;
//     cout << "\\:::\\   \\:::\\  /:::|____|\\::/    / ~~~~~/:::/    /\\:::\\    \\      \\::/    /\\:::\\    \\      \\::/    /" << endl;
//     cout << " \\:::\\   \\:::\\/:::/    /  \\/____/      /:::/    /  \\:::\\    \\      \\/____/  \\:::\\    \\      \\/____/ " << endl;
//     cout << "  \\:::\\   \\::::::/    /               /:::/    /    \\:::\\    \\               \\:::\\    \\             " << endl;
//     cout << "   \\:::\\   \\::::/    /               /:::/    /      \\:::\\    \\               \\:::\\    \\            " << endl;
//     cout << "    \\:::\\  /:::/    /               /:::/    /        \\:::\\    \\               \\:::\\    \\           " << endl;
//     cout << "     \\:::\\/:::/    /               /:::/    /          \\:::\\    \\               \\:::\\    \\          " << endl;
//     cout << "      \\::::::/    /               /:::/    /            \\:::\\    \\               \\:::\\    \\         " << endl;
//     cout << "       \\::::/    /               /:::/    /              \\:::\\____\\               \\:::\\____\\        " << endl;
//     cout << "        \\::/____/                \\::/    /                \\::/    /                \\::/    /        " << endl;
//     cout << "         ~~                       \\/____/                  \\/____/                  \\/____/         " << endl;
// }


void bmccLogo() {
    cout << " /$$$$$$$  /$$      /$$  /$$$$$$   /$$$$$$ " << endl;
    cout << "| $$__  $$| $$$    /$$$ /$$__  $$ /$$__  $$" << endl;
    cout << "| $$  \\ $$| $$$$  /$$$$| $$  \\__/| $$  \\__/" << endl;
    cout << "| $$$$$$$ | $$ $$/$$ $$| $$      | $$      " << endl;
    cout << "| $$__  $$| $$  $$$| $$| $$      | $$      " << endl;
    cout << "| $$  \\ $$| $$\\  $ | $$| $$    $$| $$    $$" << endl;
    cout << "| $$$$$$$/| $$ \\/  | $$|  $$$$$$/|  $$$$$$/" << endl;
    cout << "|_______/ |__/     |__/ \\______/  \\______/ " << endl;
}

// broken due to windows not displaying ASCII correctly DO NOT USE:
// void bmccLogo() {                                                                                                                                   
//     cout << " ███████████  ██████   ██████   █████████    █████████ " << endl;                                                               
//     cout << "░░███░░░░░███░░██████ ██████   ███░░░░░███  ███░░░░░███" << endl;                                                               
//     cout << " ░███    ░███ ░███░█████░███  ███     ░░░  ███     ░░░ " << endl;                                                               
//     cout << " ░██████████  ░███░░███ ░███ ░███         ░███         " << endl;                                                               
//     cout << " ░███░░░░░███ ░███ ░░░  ░███ ░███         ░███         " << endl;                                                               
//     cout << " ░███    ░███ ░███      ░███ ░░███     ███░░███     ███" << endl;                                                               
//     cout << " ███████████  █████     █████ ░░█████████  ░░█████████ " << endl;                                                               
//     cout << "░░░░░░░░░░░  ░░░░░     ░░░░░   ░░░░░░░░░    ░░░░░░░░░  " << endl;                                                               
// } 


// Clears the ENTIRE terminal completly, blank slate for a new menu
// Automatically detects Windows vs macOS and runs the right command
// TO USE CALL: clearScreen();
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// devider printer, call it when you need a devider
void printDivider() {
    cout << "========================================" << endl;
}


/*

devider printer, give it a string title for example "Pokemon"
and it will print this:

 ========================================
                  Pokemon
 ========================================

*/
void printHeader(string title) {
    int sizeOfDevider = 40;
    int spacings = (sizeOfDevider - title.length()) / 2;
    cout << endl;
    printDivider();
    for (int i = 0; i < spacings; i++) {
        cout << " ";
    }
    cout << title << endl;
    printDivider();
    cout << endl;
}


// just a temp function we dont have shit setup yet so im just having user press enter instead of actual inputs
void tempPause() {
    cout << endl;
    cout << "Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

/*

Gets a valid number from the user with input validation
Pass in the lowest and highest valid option numbers. It keeps asking until the
user enters a valid number.

TO USE CALL: int choice = getUserInput(1, 6);

*/
int getUserInput(int min, int max) {
    int choice;
    while (true) {
        cout << "Enter your choice (" << min << "-" << max << "): ";
        cin >> choice;

        if (choice < min || choice > max) {
            cin.ignore(1000, '\n');
            cout << "Please enter a number between " << min << " and " << max << "." << endl;
        }
        else {
            cin.ignore(1000, '\n');
            return choice;
        }
    }
}


/*

Reads a full line of text from the user and returns it as a string.
Uses getline so it grabs the whole line including spaces, not just one word.

TO USE CALL: string userResponse = getInput();

*/
string getLine() {
    string input;
    cout << ">> ";
    getline(cin, input);
    return input;
}


/*

Converts a string to all lowercase so comparisons work no matter how user types it.
"CLUBS", "Clubs", "clubs" all become "clubs".

TO USE CALL: string lower = toLowerStr("Hello World");

*/
string allLowerCase(string str) {
    for (int i = 0; i < str.length(); i++) {
        str[i] = tolower(str[i]);
    }
    return str;
}


// ---------------------- FILE INPUT AND OUTPUT UTILS ----------------------


/*

Reads an entire text file and gives you back everything in it as one big string.

for example if clubs.txt has:

  Chess Club                                                                                                                                                                       
  Art Club
  Music Club                                                                                                                                                                       
                                                                                                                                                                                 
Then readFile("clubs.txt") returns: "Chess Club\nArt Club\nMusic Club\n"

TO USE CALL: string data = readFile("nameOfFile.txt");

*/
string readFile(string filename) {
    ifstream file(filename);
    string content = "";
    string line;

    while (getline(file, line)) {
        content += line + "\n";
    }

    file.close();
    return content;
}


/*

Same as readFile but instead of one big string it gives you a vector where
each element is one line from the file. Good for looping through lists.

vectors are dynamic arrays btw if yall forgot

 For the same clubs.txt:

  Chess Club                                                                                                                                                                       
  Art Club
  Music Club                                                                                                                                                                       
                                                                                                                                                                                 
  readFileLines("clubs.txt") returns a vector with 3 elements:

  [0] = "Chess Club"
  [1] = "Art Club"
  [2] = "Music Club"

  So you can loop through it:

  vector<string> clubs = readFileLines("clubs.txt");
  for (int i = 0; i < clubs.size(); i++) {
      cout << clubs[i] << endl;
  }

  Or access a specific line: clubs[1] gives you "Art Club".

TO USE CALL: vector<string> clubs = readFileLines("features/club_information.txt");

*/
vector<string> readFileLines(string filename) {
    ifstream file(filename);
    vector<string> lines;
    string line;

    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return lines;
    }

    while (getline(file, line)) {
        lines.push_back(line);
    }

    file.close();
    return lines;
}


/*

Writes a string to a file. WARNING: this OVERWRITES everything in the file.
If you want to add to a file without erasing it use appendFile() instead.

for example if clubs.txt already has:

  Chess Club
  Art Club
  Music Club

and you call writeFile("clubs.txt", "Pokemon Club\n")

clubs.txt now ONLY has:

  Pokemon Club

everything else is gone

TO USE CALL: writeFile("features/club_information.txt", "Chess Club\nArt Club\n");

*/
void writeFile(string filename, string content) {
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return;
    }

    file << content;
    file.close();
}


/*

Adds text to the END of a file without erasing whats already there.
Use this when you want to add new stuff to a file without deleting old stuff.

for example if clubs.txt has:

  Chess Club
  Art Club
  Music Club

and you call appendFile("clubs.txt", "Pokemon Club\n")

clubs.txt now has:

  Chess Club
  Art Club
  Music Club
  Pokemon Club

nothing got deleted, it just added to the bottom

TO USE CALL: appendFile("features/club_information.txt", "New Club Name\n");

*/
void appendFile(string filename, string content) {
    ofstream file(filename, ios::app);

    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << endl;
        return;
    }

    file << content;
    file.close();
}


int choice; //Checks user choice