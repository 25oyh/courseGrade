//This program that calculate the grade of students and output.
//Created by OuYuhang 2026/11/21
#include <string>
using std::string;

#include <vector>
using std::vector;

#include <fstream>
using std::ifstream;
using std::istream;

#include <print>
using std::print;
using std::println;
#include <sstream>

#include <algorithm>
using std::ranges::stable_sort;

#include <ranges>
#include <numeric>
#include <exception>
using std::exception;
using std::runtime_error;
using std::domain_error;
using std::invalid_argument;

struct Grade
{
    string name;
    double midterm;
    double final;
    vector<double> homework;
    double total;
};

using CourseGrade = vector<Grade>;

void read(CourseGrade &cg);
void computeSort(CourseGrade &cg);
extern void printCoureseGrade(CourseGrade &cg);

double median(Grade &g);
double score(Grade &g);
//第一次 添加错误处理
int main()
{
    CourseGrade courseGrade;
    try{
    read(courseGrade);
    computeSort(courseGrade);
    printCoureseGrade(courseGrade);
    } catch (const exception &e) {
        print("Error:{}", e.what());
    } catch (...) {
        print("Other error.");
    }

    return 0;
}
//第二次添加错误检测
istream &operator>>(istream &is, Grade &g);
void read(CourseGrade &cg)
{
    println("Reading all the grade of students (name final midterm homework) from a file.");

    std::ifstream ifs("../../coursegrade.dat");
    if (!ifs) {
        throw runtime_error("File open fail.");
    }

        string line;
        std::istringstream iss;
        while (std::getline(ifs, line)) {
            iss.str(line);
            Grade g;
            if (iss >> g) {
                cg.push_back(g);
            } else {
                iss.clear();
            }

    }
    if (ifs.eof()) print("Reading done! ");
}

void computeSort(CourseGrade &cg)
{
    println("Sort the grade...");
    for (auto &g : cg) {
        g.total = score(g);
    }
    stable_sort(cg, [](auto &g1, auto &g2) { return g1.total <= g2.total; });
    println("Processing done!");
}
//打印学生姓名，成绩
void printCoureseGrade(CourseGrade &cg)
{
    print("Course:{}\n Credit:{}\n", "software construction and implementation", 5);
    print("name   total\n");
    for (auto g : cg) {
        print("{:<10}    {:<.1f}\n", g.name, g.total);
    }
}
//第三层分解，添加错误检测
istream &operator>>(istream &is, Grade &g)
{
    println("Read a stuent grade...");

    if (is) is >> g.name >> g.midterm >> g.final;
    if (!is.eof() && is.fail()) throw invalid_argument("Incorrect name, midterm and final grade.");
    if (is) {
        for (double h; is >> h;) {
            g.homework.push_back(h);
        }
        if (!is.eof() && is.fail()) throw invalid_argument("Incorrect homework grade.");

        if(is.eof() && g.homework.size() != 0) {
            is.clear();
            print("Done!  {}\n", g.name);
        }
    }

    if (!is) print("Error!");
    return is;
}


template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template<std::ranges::forward_range R>
    requires Numeric<std::ranges::range_value_t<R>>
double median(R &&data);

double score(Grade &g)
{ return g.midterm * 0.4 + g.final * 0.4 + median(g.homework) * 0.2;
}
//第四层分解
template<std::ranges::forward_range R>
    requires Numeric<std::ranges::range_value_t<R>>
double median(R &&data)
{
    auto temp = std::ranges::to<vector<double>>(data); //创建temp临时数组
    if (temp.empty()) { throw std::domain_error("The temp data is empty."); }
    auto size = std::ssize(temp);
    auto mid = temp.begin() + size / 2;
    std::ranges::nth_element(temp, mid);
    //无序排序

    if (size % 2 != 0) { return *mid; }
    //提取左部分最大值
    auto left_max = std::ranges::max_element(temp.begin(), mid);
    return std::midpoint(*left_max, *mid);
}

