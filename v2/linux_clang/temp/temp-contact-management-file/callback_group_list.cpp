#include "dbhelpers.hpp"
#include <iostream>
#include <sqlite3.h>

void callback_group_list() {
  sqlite3 *db = nullptr;
  if (!contactlibdb::open(db)) { 
    return;
  }
  sqlite3_stmt *stmt = nullptr;
  const char *sql = "SELECT * FROM groups;";
  if (!contactlibdb::prepare(db, sql, stmt)) {
    sqlite3_close(db);
    return;
  }
  while (sqlite3_step(stmt) == SQLITE_ROW) {
    int id = sqlite3_column_int(stmt, 0);
    const unsigned char *raw_groupname = sqlite3_column_text(stmt, 1);
    std::string groupname = raw_groupname
                                ? reinterpret_cast<const char *>(raw_groupname)
                                : "<NULL>";
    std::cout << "\t" << id << "\t" << groupname << std::endl;
  }
  sqlite3_finalize(stmt);
  sqlite3_close(db);
}