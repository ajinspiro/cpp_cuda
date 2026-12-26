#include "dbhelpers.hpp"
#include <iostream>
#include <sqlite3.h>
#include <string>

void callback_group_add_name(std::string groupname) {
  sqlite3 *db = nullptr;
  if (!contactlibdb::open(db))
    return;
  const char *sql_creategroup = R"(
                INSERT INTO groups (name) VALUES (?1);
            )";
  sqlite3_stmt *stmt = nullptr;
  if (!contactlibdb::prepare(db, sql_creategroup, stmt)) {
    sqlite3_close(db);
    return;
  }
  if (!contactlibdb::bind_text(db, stmt, 1, groupname.c_str())) {
    sqlite3_close(db);
    return;
  }
  int rc = sqlite3_step(stmt);
  sqlite3_finalize(stmt); // Always finalize to free the statement & avoid leaks

  if (rc != SQLITE_DONE) {
    std::cerr << "Insert failed: " << sqlite3_errmsg(db) << '\n';
  }
  sqlite3_close(db);
}