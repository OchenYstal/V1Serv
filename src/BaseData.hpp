#pragma once 
#include <sqlite3.h>
#include <string>
#include "ClientService.hpp"

class DataBase
{
    private: 
    sqlite3* db;
    char* errMsg = 0;
    int rc;
    const char* create_sql = 
        "CREATE TABLE IF NOT EXISTS users ("
        "    id INTEGER PRIMARY KEY AUTOINCREMENT,"  
        "    uuid TEXT NOT NULL UNIQUE,"         
        "    user_limit INTEGER NOT NULL,"                                            
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"  
        ");";
    

    public:
    DataBase();
    using StatCallback = int(*)(void*, int, char**, char**);
    bool userExists(std::string uuid);
    bool addUser(std::string uuid, int user_limit);    
    bool delUser(std::string uuid, int user_limit);
    bool statUser(void* ctx, StatCallback cb);
};

