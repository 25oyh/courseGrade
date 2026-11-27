// Grade and CourseGrade module intetface.
//Created by OuYuhang 2026/11/24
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