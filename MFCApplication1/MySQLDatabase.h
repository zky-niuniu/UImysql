#pragma once
#include <mysql.h>
#include <string>
#include <vector>

class CMySQLDatabase
{
public:
    CMySQLDatabase();
    ~CMySQLDatabase();

    // 初始化数据库
    bool Init();

    // 打开数据库连接
    bool Open(const char* host, const char* user, const char* passwd,
        const char* dbname = nullptr, unsigned int port = 3306);

    // 关闭数据库连接
    void Close();

    // 执行SQL语句(用于插入、更新、删除)
    bool ExecuteSQL(const char* sql, std::string& errorMsg);

    // 执行查询语句
    bool Query(const char* sql, std::vector<std::vector<std::string>>& results,
        std::vector<std::string>& columns, std::string& errorMsg);

    // 获取最后插入的ID
    my_ulonglong GetLastInsertID();

    // 判断连接是否有效
    bool IsConnected() const;

private:
    MYSQL* m_pMySQL;
    bool m_bConnected;
};
