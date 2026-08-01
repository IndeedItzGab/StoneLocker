//
// Created by lenovo on 7/29/26.
//

#include "utils/database/Lands.h"
#include <string>
#include <iostream>


namespace stonelocker::database {
    Lands::Lands(const std::string &path) : Manager(path) {
        createTables();
    }

    void Lands::createTables() {
        std::cout << "Creating tables ..." << std::endl;
        createTable("lands", "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                              "xuid TEXT,"
                              "boundaryLeftX INTEGER NOT NULL,"
                              "boundaryRightX INTEGER NOT NULL,"
                              "boundaryLeftZ INTEGER NOT NULL,"
                              "boundaryRightZ INTEGER NOT NULL");

        createTable("subdivisions", "parentId INTEGER,"
                                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                "boundaryLeftX INTEGER NOT NULL,"
                                "boundaryRightX INTEGER NOT NULL,"
                                "boundaryLeftZ INTEGER NOT NULL,"
                                "boundaryRightZ INTEGER NOT NULL");

        createTable("members", "id INTEGER PRIMARY KEY,"
                                "subdivision INTEGER DEFAULT -1,"
                                "xuid TEXT NOT NULL,"
                                "accessTrust INTEGER DEFAULT 0,"
                                "containerTrust INTEGER DEFAULT 0,"
                                "permissionTrust INTEGER DEFAULT 0");

        createTable("permissions", "id INTEGER NOT NULL,"
                                    "subdivision INTEGER NULL,"
                                    "accessTrust INTEGER DEFAULT 0,"
                                    "containerTrust INTEGER DEFAULT 0,"
                                    "permissionTrust INTEGER DEFAULT 0,"
                                    "FOREIGN KEY (id) REFERENCES lands(id) ON DELETE CASCADE,"
                                    "FOREIGN KEY (subdivision) REFERENCES subdivisions(id) ON DELETE CASCADE");

        execute(
            "CREATE UNIQUE INDEX IF NOT EXISTS permissions_unique "
            "ON permissions(id, IFNULL(subdivision, -1))"
        );
    }

    void Lands::createLand(const std::string &xuid, int ox, int sx, int oz, int sz) {
        // Avoid twisted visualization
        if (ox >= sx) std::swap(ox, sx);
        if (oz >= sz) std::swap(oz, sz);

        execute("INSERT INTO lands (xuid, boundaryLeftX, boundaryRightX, boundaryLeftZ, boundaryRightZ) VALUES (?, ?, ?, ?, ?)",{xuid, std::to_string(ox), std::to_string(sx), std::to_string(oz), std::to_string(sz)});
    }

    void Lands::resizeLand(const std::string &xuid, const int &landId, int &ox, int &sx, int &oz, int &sz) {
        if (ox >= sx) std::swap(ox, sx);
        if (oz >= sz) std::swap(oz, sz);

        execute("UPDATE lands SET "
                "boundaryLeftX = ?, "
                "boundaryRightX = ?, "
                "boundaryLeftZ = ?, "
                "boundaryRightZ = ?"
                "WHERE id = ? AND xuid = ?", {std::to_string(ox), std::to_string(sx), std::to_string(oz), std::to_string(sz), std::to_string(landId), xuid});
    }

    void Lands::deleteLand(const int landId) {
        execute("DELETE FROM lands WHERE id = ?", {std::to_string(landId)});
    }

    std::pair<int, std::string> Lands::check(const int &x, const int &z) {
        auto result = query("SELECT id, xuid FROM lands WHERE boundaryLeftX <= ? AND boundaryRightX >= ? AND boundaryLeftZ <= ? AND boundaryRightZ >= ? LIMIT 1", {std::to_string(x), std::to_string(x), std::to_string(z), std::to_string(z)});
        if (result.empty()) {
            return { -1 , "NULL"};
        }

        return { std::stoi(result[0]["id"]), result[0]["xuid"] };
    }

    // Permissions Handler
    void Lands::permissions(const int type, const std::string &xuid, const std::pair<int, std::optional<int>> &lands) {
        std::vector<SQLParam> params = {
            std::to_string(lands.first),
            lands.second.has_value()
                ? std::optional<std::string>(std::to_string(lands.second.value()))
                : std::nullopt
        };
        switch (type) {
            case 0: { // FULL TRUST
                params.insert(params.end(), {"1", "1"});
                execute("INSERT INTO permissions (id, subdivision, accessTrust, containerTrust) VALUES (?, ?, ?, ?) "
                        "ON CONFLICT "
                        "DO UPDATE SET "
                        "accessTrust = excluded.accessTrust, "
                        "containerTrust = excluded.containerTrust", params);
                break;
            }
            case 1: { // ACCESS TRUST
                params.insert(params.end(), {"1", "0"});
                execute("INSERT INTO permissions (id, subdivision, accessTrust, containerTrust) VALUES (?, ?, ?, ?) "
                        "ON CONFLICT "
                        "DO UPDATE SET "
                        "accessTrust = excluded.accessTrust, "
                        "containerTrust = excluded.containerTrust", params);
                break;
            }
            case 2: { // CONTAINER TRUST
                params.insert(params.end(), {"0", "1"});
                execute("INSERT INTO permissions (id, subdivision, accessTrust, containerTrust) VALUES (?, ?, ?, ?) "
                        "ON CONFLICT "
                        "DO UPDATE SET "
                        "accessTrust = excluded.accessTrust, "
                        "containerTrust = excluded.containerTrust", params);
                break;
            }
            case 3: { // PERMISSIONS TRUST
                params.insert(params.end(), {"1"});
                execute("INSERT INTO permissions (id, subdivision, permissionTrust) VALUES (?, ?, ?) "
                        "ON CONFLICT "
                        "DO UPDATE SET "
                        "permissionTrust = excluded.permissionTrust", params);
                break;
            }
            case 4: { // UNTRUST
                params.insert(params.end(), {"0", "0", "0"});
                execute("INSERT INTO permissions (id, subdivision, accessTrust, containerTrust, permissionTrust) VALUES (?, ?, ?, ?, ?) "
                        "ON CONFLICT "
                        "DO UPDATE SET "
                        "accessTrust = excluded.accessTrust, "
                        "containerTrust = excluded.containerTrust, "
                        "permissionTrust = excluded.permissionTrust", params);
                break;
            }
        }
    }

}