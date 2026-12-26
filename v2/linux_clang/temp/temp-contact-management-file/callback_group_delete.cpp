#include "dbhelpers.hpp"
#include <iostream>
#include <sqlite3.h>

void callback_group_delete(int groupid) {
  sqlite3 *db = nullptr;
  if (!contactlibdb::open(db))
    return;
  sqlite3_stmt *stmt = nullptr;
  const char *sql = "DELETE FROM groups WHERE id=?1;";
  if (!contactlibdb::prepare(db, sql, stmt))
    return;
  if (!contactlibdb::bind_int(db, stmt, 1, groupid))
    return;
  int rc = sqlite3_step(stmt);
  if (rc == SQLITE_ERROR) {
    std::cout << "Failure: Group doesn't exist." << std::endl;
    return;
  }
  sqlite3_finalize(stmt);
  sqlite3_close(db);
}