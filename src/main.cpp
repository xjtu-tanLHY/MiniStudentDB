#include <iostream>
#include <cstdlib>
using namespace std;

// 展示主菜单
void showMenu() {
    cout << "===== Student DB =====" << endl;
    cout << "1. Add student" << endl;
    cout << "2. Delete student" << endl;
    cout << "3. Update student" << endl;
    cout << "4. List students" << endl;
    cout << "0. Exit" << endl;
    cout << "Please enter your choice: ";
}

int main() {
    int choice;
    while (true) {
        showMenu();
        cin >> choice;
        // 匹配选项，暂仅做输出提示，后续完善功能
        switch (choice) {
            case 0:
                cout << "Exit the system..." << endl;
                exit(0); // 退出程序
            case 1:
                cout << "To implement: Add student" << endl;
                break;
            case 2:
                cout << "To implement: Delete student" << endl;
                break;
            case 3:
                cout << "To implement: Update student" << endl;
                break;
            case 4:
                cout << "To implement: List students" << endl;
                break;
            default:
                cout << "Invalid choice! Please enter again." << endl;
                break;
        }
        cout << "-------------------------" << endl;
    }
    return 0;
}