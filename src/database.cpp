#include "database.h"
#include <iostream>
#include <cstring>
using namespace std;

// 检查数据库是否打开
bool Database::isOpen() const {
    return db != nullptr;
}

// 构造函数：打开数据库，若表不存在则创建
Database::Database(const string& filename) {
    // 打开SQLite数据库，SQLITE3_OPEN_READWRITE：读写模式，SQLITE3_OPEN_CREATE：不存在则创建
    int rc = sqlite3_open(filename.c_str(), &db);
    if (rc != SQLITE_OK) {
        cout << "Database open failed: " << sqlite3_errmsg(db) << endl;
        sqlite3_close(db);
        db = nullptr;
        return;
    }
    cout << "Database open successfully!" << endl;

    // 初始化student表（防止数据库文件丢失时表不存在）
    string createSql = "CREATE TABLE IF NOT EXISTS student ("
                       "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                       "name TEXT NOT NULL, "
                       "age INTEGER, "
                       "score REAL);";
    execute(createSql);
}

// 析构函数：关闭数据库
Database::~Database() {
    if (isOpen()) {
        sqlite3_close(db);
        db = nullptr;
        cout << "Database closed successfully!" << endl;
    }
}

// 执行SQL语句
bool Database::execute(const string& sql) {
    if (!isOpen()) {
        cout << "Database not open!" << endl;
        return false;
    }
    char* errMsg;
    // 执行SQL语句，SELECT查询时需传入回调函数
    int rc = sqlite3_exec(db, sql.c_str(), selectCallback, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        cout << "SQL execute failed: " << errMsg << endl;
        sqlite3_free(errMsg); // 释放错误信息内存
        return false;
    }
    return true;
}

// SELECT查询的回调函数：处理查询结果
int Database::selectCallback(void* data, int argc, char** argv, char** azColName) {
    // 遍历每一列，打印列名和值
    for (int i = 0; i < argc; i++) {
        cout << azColName[i] << ": " << (argv[i] ? argv[i] : "NULL") << "\t";
    }
    cout << endl;
    return 0; // 回调函数返回0表示继续处理
}