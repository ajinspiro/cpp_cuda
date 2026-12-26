#pragma once
#include <sqlite3.h>
#include <string>

namespace contactlibdb
{
    bool open(sqlite3 *&ppDb);
    bool prepare(sqlite3 *&ppDb, const char *sql, sqlite3_stmt *&stmt);
    bool bind_text(sqlite3 *&ppDb, sqlite3_stmt *&stmt, int pos, std::string stringval);
    bool bind_int(sqlite3 *&ppDb, sqlite3_stmt *&stmt, int pos, int intval);
}