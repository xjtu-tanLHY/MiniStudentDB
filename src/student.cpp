#include "student.h"
#include <iostream>
using namespace std;

// 无参构造函数
Student::Student() : id(0), name(""), age(0), score(0.0) {}

// 有参构造函数（不含id）
Student::Student(string name, int age, float score) 
    : id(0), name(name), age(age), score(score) {}

// 析构函数
Student::~Student() {}

// 展示学生信息
void Student::showInfo() const {
    cout << "ID: " << id << "\tName: " << name 
         << "\tAge: " << age << "\tScore: " << score << endl;
}