#include "BaseData.hpp"
#include <cstddef>
#include <cstdio>
#include <iostream>
#include <sqlite3.h>


DataBase::DataBase() 
{
    rc = sqlite3_open("database.db", &db);
    if (rc)
    {
        fprintf(stderr, "Can't open database: %s\n", sqlite3_errmsg(db));
    }
    sqlite3_exec(db, create_sql, NULL,  NULL, &errMsg);
    if(rc != SQLITE_OK)
    {
        printf("Error: %s\n", errMsg);
        sqlite3_free(errMsg);
    }    
    sqlite3_close(db);
}
bool DataBase::userExists(std::string uuid)
{
    sqlite3_open("database.db", &db);
    sqlite3_stmt* stmt;
    sqlite3_prepare(db, "... WHERE uuid = ?", -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, uuid.c_str(), -1, SQLITE_TRANSIENT);

    bool exists = (sqlite3_step(stmt) == SQLITE_ROW);
    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return exists;
}

bool DataBase::addUser(std::string uuid, int user_limit)
{
    sqlite3* db = nullptr;

    if (sqlite3_open("database.db", &db) != SQLITE_OK)
    {
        std::cerr << "Error opening: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    const char* sql =
        "INSERT INTO users (uuid, user_limit) VALUES (?, ?)";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Errror preparation: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_text(stmt, 1, uuid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, user_limit);

    bool success = false;

    if (sqlite3_step(stmt) == SQLITE_DONE)
    {
        success = true;
    }
    else
    {
        std::cerr << "Error execution: " << sqlite3_errmsg(db) << std::endl;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return success;
}

bool DataBase::delUser(std::string uuid, int user_limit)
{
    sqlite3* db = nullptr;

    if (sqlite3_open("database.db", &db) != SQLITE_OK)
    {
        std::cerr << "Error opening BD: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    const char* sql = "DELETE FROM users WHERE uuid = ? AND user_limit = ?";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "Errror preparation: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return false;
    }
    sqlite3_bind_text(stmt, 1, uuid.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 2, user_limit);
    bool success = false;

    if (sqlite3_step(stmt) == SQLITE_DONE)
    {
        success = true;
    }
    else
    {
        std::cerr << "Error execution: " << sqlite3_errmsg(db) << std::endl;
    }
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return success;
}



bool DataBase::statUser(void* ctx, StatCallback cb)
{
if (sqlite3_open("database.db", &db) != SQLITE_OK)
    {
        std::cerr << "Error opening BD: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }   const char* sql = "SELECT uuid, user_limit FROM users";
    char* err = nullptr;

    int rc = sqlite3_exec(db, sql, cb, ctx, &err);
    if (rc != SQLITE_OK) {
        sqlite3_free(err);
        return false;
    }
    sqlite3_close(db);
    return true;
}


