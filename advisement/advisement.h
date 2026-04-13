#pragma once
#include <string>
using namespace std;

class advisement{
public:
    void divider();
    void degreeWorksCNT2Years();
    void majors();
    void degreeWorksCNT3Years();
    void degreeWorksCIS2years();
    void degreeWorksGIS2years();
    void degreeWorksGIS3years();
    string makeLower(string text);
    int questionCheck(string input);
    int majorCheck(string input);
    int planCheck(string input);
    int semesterCheck(string input);

};