#include "read.h"

#include <print>
using std::print;
using std::println;

#include <fstream>
using std::ifstream;

#include <sstream>

#include <stdexcept>
using std::domain_error;
using std::runtime_error;

void read(Coursegrade &cg)
{
    println("Read the grade of students from file...");

    ifstream ifs("../../coursegrade.dat");
    if (!ifs) { throw std::runtime_error("Open file fail."); }
    std::istringstream iss;
    string line;
    while (std::getline(ifs, line)) {
        iss.str(line);
        Grade g;
        if (iss >> g) {
            cg.homework.push_back(g);
        } else {
            iss.clear();
        }
        if (ifs.eof()) println("Reading done.");
    }

    return;
}