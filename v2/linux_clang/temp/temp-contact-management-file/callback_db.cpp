#include "dbhelpers.hpp"
#include <filesystem>
#include <iostream>
#include <sqlite3.h>

const char *dbname = "./contactlib.sqlite3";

__attribute__((visibility("hidden"))) void init() {
  std::cout << "Checking if a database already exist... ";
  bool db_exists = std::filesystem::exists(dbname);
  std::cout << "done." << std::endl;
  if (db_exists) {
    std::cerr
        << "Error: Database already exists. Aborting to prevent data loss."
        << std::endl;
    return;
  }
  sqlite3 *db = nullptr;
  if (contactlibdb::open(db))
    std::cout << "Database initialization started." << std::endl;
  else {
    std::cerr << "Database initialization failed." << std::endl;
    if(std::filesystem::exists(dbname))
      std::filesystem::remove(dbname);
    return;
  }
  std::cout << "Creating tables... ";
  const char *sql_creategroupstable = R"(
      BEGIN;
      CREATE TABLE groups (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          name TEXT NOT NULL UNIQUE
      );
      CREATE TABLE contacts (
          id INTEGER PRIMARY KEY AUTOINCREMENT,
          name TEXT NOT NULL,
          group_id INTEGER,
          FOREIGN KEY (group_id) REFERENCES groups(id) ON DELETE CASCADE
      );
      COMMIT;
    )";
  char *err_msg = nullptr;
  if (sqlite3_exec(db, sql_creategroupstable, nullptr, nullptr, &err_msg) ==
      SQLITE_OK) {
    std::cout << "created." << std::endl;
  } else {
    std::cerr << "failed. " << std::endl << err_msg << std::endl;
    sqlite3_free(err_msg);
    sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
    if(std::filesystem::exists(dbname))
      std::filesystem::remove(dbname);
  }
  sqlite3_close(db);
}
__attribute__((visibility("hidden"))) void destroy() {
  std::filesystem::path dbpath = dbname;
  std::error_code ec;
  if (std::filesystem::remove(dbpath, ec)) {
    std::cout << "Database destroyed." << std::endl;
  } else if (ec) {
    std::cerr << "Failed to destroy database." << std::endl;
  } else {
    std::cerr << "Failed to destroy database: database doesn't exist."
              << std::endl;
  }
}
void callback_db(const bool flagval_db_init, const bool flagval_db_destroy) {
  if (flagval_db_init)
    init();
  else if (flagval_db_destroy)
    destroy();
}