#pragma once
#include <string>
using namespace std;

class advisement{
public:
    void printAndSave(ofstream &fout, string text);
    void saveInputOnly(int);
    void divider(ofstream &fout);
    void saveCommand(int,int,int);
    void degreeWorks2Years();
    void CNT();
    void degreeWorks3Years();
    
};