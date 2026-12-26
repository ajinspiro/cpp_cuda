#include <iostream>
#include <sqlite3.h>
#include <string>

namespace contactlibdb {
const char *dbname = "./contactlib.sqlite3";

bool open(sqlite3 *&ppDb) {
  if (sqlite3_open(dbname, &ppDb) != SQLITE_OK) {
    std::cerr << "Faliure:" << sqlite3_errmsg(ppDb) << std::endl;
    sqlite3_close(ppDb);
    return false;
  }
  sqlite3_exec(ppDb, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
  return true;
}

bool prepare(sqlite3 *&ppDb, const char *sql, sqlite3_stmt *&stmt) {
  if (sqlite3_prepare_v2(ppDb, sql, -1, &stmt, nullptr) == SQLITE_OK)
    return true;
  else {
    std::cerr << "Prepare failed: " << sqlite3_errmsg(ppDb) << '\n';
    return false;
  }
}

bool bind_text(sqlite3 *&ppDb, sqlite3_stmt *&stmt, int pos,
               std::string stringval) {
  if (sqlite3_bind_text(stmt, pos, stringval.c_str(), -1, SQLITE_TRANSIENT) ==
      SQLITE_OK)
    return true;
  else {
    std::cerr << "Bind failed: " << sqlite3_errmsg(ppDb) << '\n';
    sqlite3_finalize(stmt);
    return false;
  }
}
bool bind_int(sqlite3 *&ppDb, sqlite3_stmt *&stmt, int pos, int intval) {
  if (sqlite3_bind_int(stmt, pos, intval) == SQLITE_OK)
    return true;
  else {
    std::cerr << "Bind failed: " << sqlite3_errmsg(ppDb) << '\n';
    sqlite3_finalize(stmt);
    return false;
  }
}
} // namespace contactlibdb