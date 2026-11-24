#pragma once

#include <string>
using std::string;

#include <vector>
using std::vector;


struct Grade
{
    string name;
    double midterm;
    double final;
    vector<double> homework;
    double total;
};
using Coursegrade = vector<Grade>;