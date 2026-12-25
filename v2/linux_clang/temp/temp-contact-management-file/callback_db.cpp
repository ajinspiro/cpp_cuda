#include <filesystem>
#include <iostream>
#include <sqlite3.h>

const char *dbname = "./contactlib.sqlite3";

void callback_db(const bool flagval_db_init, const bool flagval_db_destroy) {
  if (flagval_db_init) {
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
    if (sqlite3_open(dbname, &db) == SQLITE_OK) {
      std::cout << "Database initialization started." << std::endl;
    } else {
      std::cerr << "Falied to initialize database." << std::endl;
      sqlite3_close(db);
      return;
    }
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    // creating groups table
    std::cout << "Creating 'groups' table... ";
    const char *sql_creategroupstable = R"(
        CREATE TABLE groups (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE
        )
      )";
    char *err_msg = nullptr;
    if (sqlite3_exec(db, sql_creategroupstable, nullptr, nullptr, &err_msg) ==
        SQLITE_OK) {
      std::cout << "created." << std::endl;
    } else {
      std::cerr << "failed. " << err_msg << std::endl;
      sqlite3_close(db);
      return;
    }
    // creating contacts table
    std::cout << "Creating 'contacts' table... ";
    const char *sql_createcontactstable = R"(
        CREATE TABLE contacts (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            group_id INTEGER,
            FOREIGN KEY (group_id) REFERENCES groups(id) ON DELETE CASCADE
        )
      )";
    if (sqlite3_exec(db, sql_createcontactstable, nullptr, nullptr, &err_msg) ==
        SQLITE_OK) {
      std::cout << "created." << std::endl;
    } else {
      std::cerr << "failed. " << err_msg << std::endl;
    }
    sqlite3_close(db);
    db = nullptr;
    return;
  } else if (flagval_db_destroy) {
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
    return;
  }
}