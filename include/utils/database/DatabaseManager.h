//
// Created by lenovo on 7/25/26.
//

#pragma once
#include <filesystem>
#include <vector>
#include <map>
#include <string>
#include <sqlite3.h>
#include <mutex>


// We must have these features the database manager
// execute
// bindparams
// createtable

namespace stonelocker::database {
    using SQLParam = std::optional<std::string>;
    class Manager {
    public:
        explicit Manager(const std::string &path);
        virtual ~Manager();

        Manager(const Manager &) = delete;
        Manager &operator=(const Manager &) = delete;

        void close();

        void execute(const std::string &sql, const std::vector<SQLParam> &params= {});
        std::vector<std::map<std::string, std::string>> query(const std::string &sql, const std::vector<std::string> &params = {});
        void createTable(const std::string &table, const std::string &column);

    protected:
        std::string path_;
        sqlite3 *db_ = nullptr;
        mutable std::mutex _mutex;
    private:
       // void bindParams(sqlite3_stmt *stmt, const std::vector<std::string> &params);
    };
}
