#include <iostream>
#include <cstdlib>
#include <string>
#include "student.h"
#include "database.h"
using namespace std;

// 数据库文件路径（相对工程根目录）
const string DB_PATH = "data/student.db";
// 全局数据库对象（仅实例化一次）
Database db(DB_PATH);

// 展示主菜单
void showMenu() {
    cout << "\n===== Student DB =====" << endl;
    cout << "1. Add student" << endl;
    cout << "2. Delete student" << endl;
    cout << "3. Update student" << endl;
    cout << "4. List students" << endl;
    cout << "0. Exit" << endl;
    cout << "Please enter your choice: ";
}

// 1. 添加学生
void addStudent() {
    string name;
    int age;
    float score;
    cout << "===== Add Student =====" << endl;
    cout << "Enter student name: ";
    cin >> name;
    cout << "Enter student age: ";
    cin >> age;
    cout << "Enter student score: ";
    cin >> score;
    // 组装INSERT SQL命令
    string sql = "INSERT INTO student (name, age, score) VALUES ('" 
                 + name + "', " + to_string(age) + ", " + to_string(score) + ");";
    if (db.execute(sql)) {
        cout << "Add student successfully!" << endl;
    } else {
        cout << "Add student failed!" << endl;
    }
}

// 2. 删除学生（按ID删除）
void deleteStudent() {
    int id;
    cout << "===== Delete Student =====" << endl;
    cout << "Enter student ID to delete: ";
    cin >> id;
    // 组装DELETE SQL命令
    string sql = "DELETE FROM student WHERE id = " + to_string(id) + ";";
    if (db.execute(sql)) {
        cout << "Delete student successfully!" << endl;
    } else {
        cout << "Delete student failed!" << endl;
    }
}

// 3. 更新学生信息（按ID更新，可更新姓名/年龄/分数）
void updateStudent() {
    int id;
    string name;
    int age;
    float score;
    cout << "===== Update Student =====" << endl;
    cout << "Enter student ID to update: ";
    cin >> id;
    cout << "Enter new name: ";
    cin >> name;
    cout << "Enter new age: ";
    cin >> age;
    cout << "Enter new score: ";
    cin >> score;
    // 组装UPDATE SQL命令
    string sql = "UPDATE student SET name = '" + name + "', age = " + to_string(age) 
                 + ", score = " + to_string(score) + " WHERE id = " + to_string(id) + ";";
    if (db.execute(sql)) {
        cout << "Update student successfully!" << endl;
    } else {
        cout << "Update student failed!" << endl;
    }
}

// 4. 列出所有学生
void listStudents() {
    cout << "===== All Students =====" << endl;
    // 组装SELECT SQL命令
    string sql = "SELECT * FROM student;";
    db.execute(sql);
}

int main() {
    int choice;
    // 检查数据库是否打开成功，失败则退出
    if (!db.execute("SELECT 1;")) {
        cout << "Database init failed! Exit..." << endl;
        return -1;
    }
    // 主循环
    while (true) {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 0:
                cout << "Exit the system..." << endl;
                return 0;
            case 1:
                addStudent();
                break;
            case 2:
                deleteStudent();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                listStudents();
                break;
            default:
                cout << "Invalid choice! Please enter again." << endl;
                break;
        }
        cout << "-------------------------" << endl;
    }
    return 0;
}