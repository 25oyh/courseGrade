#include <print>
using std::print;
#include <vector>
using std::vector;
#include <string>
using std::string;
struct Grade
{
    string name;
    double midterm;
    double final;
    vector<double> homework;
    double total;
};
using CourseGrade = vector<Grade>;

void printCoureseGrade(CourseGrade &cg)
{
    print("Course:{}\n Credit:{}\n", "software construction and implementation", 5);
    print("name   total\n");
    for (auto g : cg) {
        print("{:<10}    {:<.1f}\n", g.name, g.total);
    }
}