//
// Created by lenovo on 7/26/26.
//
#include "utils/database/DatabaseManager.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <set>

// Reference: https://www.sqlite.org/c3ref/intro.html

namespace stonelocker::database {
    Manager::Manager(const std::string &path) {
        namespace fs = std::filesystem;
        path_ = path;

        if (path.find(".db") == std::string::npos)
            path_ += ".db";

        fs::create_directory(fs::path(path_).parent_path());

        int rc = sqlite3_open(path_.c_str(), &db_);
        if (rc != SQLITE_OK)
            throw std::runtime_error("Failed to open database: " + std::string(sqlite3_errmsg(db_)));

        // Enable WAL mode concurrency
        execute("PRAGMA journal_mode=WAL;");
        execute("PRAGMA foreign_keys=ON;");
    }

    Manager::~Manager() {
        close();
    }

    void Manager::close() {
        std::lock_guard lock(_mutex);
        if (db_) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
    }

    void Manager::execute(const std::string &sql, const std::vector<std::optional<std::string>> &params) {
        std::lock_guard lock(_mutex);

        sqlite3_stmt *stmt = nullptr;
        int res = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);
        if (res != SQLITE_OK) {
            throw std::runtime_error("SQL prepare error" + std::string(sqlite3_errmsg(db_)) +
                                     " |  Query: " + sql);
        }

        for (int i = 0; i < static_cast<int>(params.size()); ++i) {
            if (params[i].has_value()) {
                sqlite3_bind_text(stmt, i + 1, params[i]->c_str(), -1, SQLITE_TRANSIENT);
            } else {
                sqlite3_bind_null(stmt, i + 1);
            }
        }

        res = sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        if (res != SQLITE_DONE && res != SQLITE_ROW) {
            std::string error = sqlite3_errmsg(db_);
            throw std::runtime_error("SQL step error: " + error + " | QUERY: " + sql);
        }
    }

    std::vector<std::map<std::string, std::string>> Manager::query(const std::string &sql, const std::vector<std::string> &params) {
        std::lock_guard lock(_mutex);
        sqlite3_stmt *stmt = nullptr;
        int res = sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr);
        if (res != SQLITE_OK) {
            throw std::runtime_error("SQL prepare error" + std::string(sqlite3_errmsg(db_)));
        }

        for (int i = 0; i < static_cast<int>(params.size()); ++i) {
            sqlite3_bind_text(stmt, i + 1, params[i].c_str(), -1, SQLITE_TRANSIENT);
        }

        std::vector<std::map<std::string, std::string>> result;

        int co = sqlite3_column_count(stmt);
        while ((res = sqlite3_step(stmt)) == SQLITE_ROW) {
            std::map<std::string, std::string> param;
            for (int i = 0; i < co; ++i) {
                auto cn = sqlite3_column_name(stmt, i);
                auto cv = reinterpret_cast<const char *>(sqlite3_column_text(stmt, i));
                param[cn] = cv ? cv : "";
            }
            result.push_back(std::move(param));
        }
        sqlite3_finalize(stmt);
        return result;
    }

    void Manager::createTable(const std::string &table, const std::string &columns) {
        execute("CREATE TABLE IF NOT EXISTS \"" + table + "\"" + "(" + columns + ")");
    }
}