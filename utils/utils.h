#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
using namespace std;

void bmccLogo();
void welcomePrinter();
void clearScreen();
void printDivider();
void printHeader(string title);
void tempPause();

int getUserInput(int min, int max);
string getLine();
string allLowerCase(string str);

// file I/O
string readFile(string filename);
vector<string> readFileLines(string filename);
void writeFile(string filename, string content);
void appendFile(string filename, string content);

//int choice;//Checks user choice;