#ifndef STUDENT_H
#define STUDENT_H
#include <string>
using namespace std;

// 学生类
class Student {
private:
    int id;         // 自增主键，无需手动赋值
    string name;    // 姓名
    int age;        // 年龄
    float score;    // 分数
public:
    // 无参构造函数（初始化默认值）
    Student();
    // 有参构造函数（不含id，id由数据库自增）
    Student(string name, int age, float score);
    // 析构函数
    ~Student();

    // 友元函数：方便后续数据库操作访问私有成员
    friend class Database;
    // 成员函数：展示学生信息
    void showInfo() const;

    // Setter/Getter（按需实现）
    void setId(int id) { this->id = id; }
    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    float getScore() const { return score; }
};

#endif // STUDENT_H