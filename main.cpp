//This program that calculate the grade of students and output.
//Created by OuYuhang 2026/11/21

#include"coursegrade.h"//Couregrade 定义


extern void read(Coursegrade &cg);
extern void computeSort(Coursegrade &cg);
extern void printCG(Coursegrade &cg);

//第一层分解
int main()
{
    //修改main函数
    Coursegrade coursegrade;
    read(coursegrade);
    computeSort(coursegrade);
    printCG(coursegrade);

    return 0;
}

