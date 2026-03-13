#include <iostream>
#include "advisement.h"
using namespace std;
void advisement::advisementOPT()

{
    cout << "Welcome to Chatbot Advising! First let's start off by asking some important questions so I can more fully understand what information you need! First off: what question did you have?\n\n";
    cout << "1.How many credits do I need to take this semester?" << endl;
    cout << "2.What classes do I have to take?" << endl;
    cout << "3.How many credits do I still need to take?" << endl;
}
void advisement:: PrintMajors()
{
    cout << "Cool, what major are you in/planning to be in\n";
    cout << "1.Computer Science\n ";
    cout << "2.Computer Information System\n";
    cout << "3.Computer Network Technology\n";
    cout << "4.Geographic Information Science\n";
}
void advisement:: PrintYearPlan()//printing year plan
{
    cout << "Do you want to graduate on a 2 year plan or a 3 year plan? (Required)\n\n";
    cout << "1. 2 years plan.\n";
    cout << "2. 3 years plan.\n";
}
