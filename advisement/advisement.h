#pragma once
#include <string>
using namespace std;

class advisement{
public:
    void printAndSave(ofstream &fout, string text);
    void divider(ofstream &fout);
    void degreeWorksCNT2Years();
    void CNT();
    void degreeWorksCNT3Years();
    
};