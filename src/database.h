#ifndef DATABASE_H
#define DATABASE_H
#include <sqlite3.h>
#include <string>
using namespace std;

// 数据库封装类
class Database {
private:
    sqlite3* db; // SQLite数据库句柄
    // 检查数据库是否打开成功
    bool isOpen() const;
public:
    // 构造函数：打开指定路径的数据库文件
    Database(const string& filename);
    // 析构函数：关闭数据库连接
    ~Database();

    // 执行SQL语句（增删改查），返回执行结果（true=成功，false=失败）
    bool execute(const string& sql);
    // 回调函数：用于SELECT查询的结果处理（sqlite3_exec要求C风格函数）
    static int selectCallback(void* data, int argc, char** argv, char** azColName);
};

#endif // DATABASE_H