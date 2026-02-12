#include "pch.h"
#include "MySQLDatabase.h"
#include <errmsg.h>

CMySQLDatabase::CMySQLDatabase()
    : m_pMySQL(nullptr), m_bConnected(false)
{
}

CMySQLDatabase::~CMySQLDatabase()
{
    Close();
}

bool CMySQLDatabase::Init()
{
    // 初始化MySQL连接
    if (m_pMySQL)
    {
        mysql_close(m_pMySQL);
        m_pMySQL = nullptr;
    }

    m_pMySQL = mysql_init(nullptr);
    if (!m_pMySQL)
    {
        return false;
    }

    // 设置字符集为gb2312
    if (mysql_set_character_set(m_pMySQL, "gb2312") != 0)
    {
        mysql_close(m_pMySQL);
        m_pMySQL = nullptr;
        return false;
    }

    return true;
}

bool CMySQLDatabase::Open(const char* host, const char* user, const char* passwd,
    const char* dbname, unsigned int port)
{
    if (!m_pMySQL && !Init())
    {
        return false;
    }

    // 连接数据库
    if (!mysql_real_connect(m_pMySQL, host, user, passwd, dbname, port, NULL, 0))
    {
        return false;
    }

    m_bConnected = true;
    return true;
}

void CMySQLDatabase::Close()
{
    if (m_pMySQL)
    {
        mysql_close(m_pMySQL);
        m_pMySQL = nullptr;
    }
    m_bConnected = false;
}

bool CMySQLDatabase::ExecuteSQL(const char* sql, std::string& errorMsg)
{
    if (!m_bConnected || !m_pMySQL)
    {
        errorMsg = "数据库未连接";
        return false;
    }

    if (mysql_query(m_pMySQL, sql) != 0)
    {
        errorMsg = mysql_error(m_pMySQL);
        return false;
    }

    return true;
}

bool CMySQLDatabase::Query(const char* sql, std::vector<std::vector<std::string>>& results,
    std::vector<std::string>& columns, std::string& errorMsg)
{
    results.clear();
    columns.clear();

    if (!m_bConnected || !m_pMySQL)
    {
        errorMsg = "数据库未连接";
        return false;
    }

    if (mysql_query(m_pMySQL, sql) != 0)
    {
        errorMsg = mysql_error(m_pMySQL);
        return false;
    }

    MYSQL_RES* pResult = mysql_store_result(m_pMySQL);
    if (!pResult)
    {
        // 如果不是查询语句，可能没有结果集
        if (mysql_field_count(m_pMySQL) == 0)
        {
            return true;
        }

        errorMsg = mysql_error(m_pMySQL);
        return false;
    }

    // 获取列信息
    MYSQL_FIELD* pField;
    while ((pField = mysql_fetch_field(pResult)))
    {
        columns.push_back(pField->name);
    }

    // 获取行数据
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(pResult)))
    {
        unsigned int numFields = mysql_num_fields(pResult);
        std::vector<std::string> rowData;

        for (unsigned int i = 0; i < numFields; i++)
        {
            rowData.push_back(row[i] ? row[i] : "");
        }

        results.push_back(rowData);
    }

    mysql_free_result(pResult);
    return true;
}

my_ulonglong CMySQLDatabase::GetLastInsertID()
{
    if (m_pMySQL)
    {
        return mysql_insert_id(m_pMySQL);
    }
    return 0;
}

bool CMySQLDatabase::IsConnected() const
{
    return m_bConnected;
}
