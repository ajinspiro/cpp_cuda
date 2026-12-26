#include <iostream>
#include <sqlite3.h>
#include <string>
#include <expected>
#include "ContactLibError.hpp"

class ContactLibConnection
{

private:
    sqlite3 *db = nullptr;
    static inline std::string dbpath = "./contactlib.sqlite3";

    explicit ContactLibConnection(sqlite3 *ppDb)
    {
        db = ppDb;
    }
    void close()
    {
        int rc = sqlite3_close_v2(db);
        if (rc != SQLITE_OK)
            std::cerr << "Warning: " << sqlite3_errstr(rc) << std::endl;
    }

public:
    ContactLibConnection(ContactLibConnection &&other) noexcept
    {
        db = other.db;
        other.db = nullptr;
    }
    static std::expected<ContactLibConnection, ContactLibError> create()
    {
        sqlite3 *db_lcl = nullptr;
        int rc = sqlite3_open_v2(dbpath.c_str(), &db_lcl, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, nullptr);
        if (rc != SQLITE_OK)
        {
            ContactLibError err = {1, db_lcl ? sqlite3_errmsg(db_lcl) : sqlite3_errstr(rc)};
            if (db_lcl)
            {
                sqlite3_close_v2(db_lcl);
            }
            return std::unexpected(err);
        }
        ContactLibConnection cnn(db_lcl);
        char *errmsg = nullptr;
        int exec_rc = sqlite3_exec(db_lcl, "PRAGMA foreign_keys = ON;", nullptr, nullptr, &errmsg);
        if (exec_rc != SQLITE_OK)
        {
            std::string errmsg_str = errmsg ? errmsg : sqlite3_errstr(exec_rc);
            ContactLibError err = {2, errmsg_str};
            sqlite3_free(errmsg);
            return std::unexpected(err);
        }
        return cnn;
    }
    sqlite3 *Get()
    {
        return db;
    }
    ContactLibConnection &operator=(ContactLibConnection &&rhs) noexcept
    {
        if (this == &rhs)
            return *this;
        close();
        this->db = rhs.db;
        rhs.db = nullptr;
        return *this;
    }
    ~ContactLibConnection()
    {
        close();
    }
};