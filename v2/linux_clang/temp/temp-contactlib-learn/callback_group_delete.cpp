#include "dbhelpers.hpp"
#include <iostream>
#include <sqlite3.h>

void callback_group_delete(int groupid) {
  sqlite3 *db = nullptr;
  if (!contactlibdb::open(db))
    return;
  sqlite3_stmt *stmt = nullptr;
  const char *sql = "DELETE FROM groups WHERE id=?1;";
  if (!contactlibdb::prepare(db, sql, stmt)) {
    sqlite3_close(db);
    return;
  }
  if (!contactlibdb::bind_int(db, stmt, 1, groupid)) {
    sqlite3_close(db);
    return;
  }
  if (sqlite3_step(stmt) != SQLITE_DONE) {
    std::cerr << "Failure: " << sqlite3_errmsg(db) << std::endl;
    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return;
  }
  if (sqlite3_changes(db) == 0) // checking how many rows are affected
    std::cout << "Failure: Group doesn't exist." << std::endl;
  sqlite3_finalize(stmt);
  sqlite3_close(db);
}