//
// Created by lenovo on 7/29/26.
//

#include "utils/database/Lands.h"
#include <string>
#include <iostream>
#include <unordered_set>
#include <utility>
#include "plugin.h"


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
                              "boundaryRightZ INTEGER NOT NULL,"
                              "accessTrust INTEGER DEFAULT 0,"
                              "containerTrust INTEGER DEFAULT 0,"
                              "permissionTrust INTEGER DEFAULT 0");

        createTable("subdivisions", "parentId INTEGER,"
                                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                "boundaryLeftX INTEGER NOT NULL,"
                                "boundaryRightX INTEGER NOT NULL,"
                                "boundaryLeftZ INTEGER NOT NULL,"
                                "boundaryRightZ INTEGER NOT NULL,"
                                "accessTrust INTEGER DEFAULT 0,"
                                "containerTrust INTEGER DEFAULT 0,"
                                "permissionTrust INTEGER DEFAULT 0,"
                                "FOREIGN KEY(parentId) REFERENCES lands(id) ON DELETE CASCADE");

        createTable("members_lands", "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                               "parentId INTEGER NOT NULL,"
                               "xuid TEXT NOT NULL,"
                               "accessTrust INTEGER DEFAULT 0,"
                               "containerTrust INTEGER DEFAULT 0,"
                               "permissionTrust INTEGER DEFAULT 0,"
                               "UNIQUE (parentId, xuid),"
                               "FOREIGN KEY(parentId) REFERENCES lands(id) ON DELETE CASCADE");

        createTable("members_subdivisions", "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                                            "parentId INTEGER NOT NULL,"
                                            "xuid TEXT NOT NULL,"
                                            "accessTrust INTEGER DEFAULT 0,"
                                            "containerTrust INTEGER DEFAULT 0,"
                                            "permissionTrust INTEGER DEFAULT 0,"
                                            "UNIQUE (parentId, xuid),"
                                            "FOREIGN KEY(parentId) REFERENCES subdivisions(id) ON DELETE CASCADE");
    }

    void Lands::createLand(const std::string &xuid, std::vector<int> &locations) {
        // Avoid twisted visualization
        if (locations[0] >= locations[1]) std::swap(locations[0], locations[1]);
        if (locations[2] >= locations[3]) std::swap(locations[2], locations[3]);

        execute("INSERT INTO lands (xuid, boundaryLeftX, boundaryRightX, boundaryLeftZ, boundaryRightZ) VALUES (?, ?, ?, ?, ?)",{xuid, std::to_string(locations[0]), std::to_string(locations[1]), std::to_string(locations[2]), std::to_string(locations[3])});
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

    std::tuple<int, std::string, bool, bool> Lands::check(const std::pair<int, int> &location, const std::pair<std::string, int> &player) {
        // This does not support subdivisions claim yet
        auto lands = query("SELECT id, xuid FROM lands "
                           "WHERE ? BETWEEN boundaryLeftX AND boundaryRightX "
                           "AND ? BETWEEN boundaryLeftZ AND boundaryRightZ "
                           "LIMIT 1", {std::to_string(location.first), std::to_string(location.second)});
        auto subdivisions = query("SELECT id FROM subdivisions "
                           "WHERE ? BETWEEN boundaryLeftX AND boundaryRightX "
                           "AND ? BETWEEN boundaryLeftZ AND boundaryRightZ "
                           "LIMIT 1", {std::to_string(location.first), std::to_string(location.second)});

        if (lands.empty())
            return { -1 , "NULL", true, false};

        // Player permission checker
        const int landId = std::stoi(lands[0]["id"]);
        const std::string xuid = lands[0]["xuid"];
        if (!subdivisions.empty()) {
            return {landId, xuid, false, isAllowed(landId, false, player)};
        } else {
            return {landId, xuid, true, isAllowed(landId, true, player)};
        }
    }

    bool Lands::checkOverlap(const std::vector<int> &locations, const int &landId) {
        auto lands = query("SELECT id FROM lands WHERE boundaryLeftX <= ? AND boundaryRightX >= ? AND boundaryLeftZ <= ? AND boundaryRightZ >= ? AND id != ? LIMIT 1",  {
            std::to_string(locations[1]),
            std::to_string(locations[0]),
            std::to_string(locations[3]),
            std::to_string(locations[2]),
            std::to_string(landId),
        });

        if (!lands.empty()) {
            return true;
        }
        return false;
    }

    bool Lands::isAllowed(const int &landId, const bool &isLand, const std::pair<std::string, int> &player) {
        if (player.first.empty()) return true;

        const std::string table = isLand ? "members_lands" : "members_subdivisions";
        const std::string landTable = isLand ? "lands" : "subdivisions";
        std::string permissions;
        switch (player.second) {
            case 0: // Full Trust
                permissions = "AND accessTrust = 1 AND containerTrust = 1";
                break;
            case 1: // Access Trust
                permissions = "AND accessTrust = 1";
                break;
            case 2: // Container Trust
                permissions = "AND containerTrust = 1";
                break;
        }

        auto landPermission = query("SELECT id FROM " + landTable + " WHERE id = ? " + permissions + " LIMIT 1", {std::to_string(landId)});
        auto playerPermission = query("SELECT id FROM " + table + " WHERE parentId = ? AND xuid = ? " + permissions + " LIMIT 1", {std::to_string(landId), player.first});
        if (!playerPermission.empty() || !landPermission.empty())
            return true;

        return false;
    }

    // Permissions Handler
    std::string Lands::permissions(StoneLocker &plugin, const int &type, const std::string &playerName, const std::pair<int, bool> &lands, const std::vector<std::string> &permissions) {
        std::vector<SQLParam> params = {
            std::to_string(lands.first)
        };

        std::string sql, result;
        if (std::unordered_set<std::string>{"@a", "all", "everyone", "public"}.contains(playerName)) {
            // Lands and Subdivisions permission handler
            const std::string table = lands.second ? "lands" :  "subdivisions";
            if (type == 0) { // full trust, access trust, and container trust
                params.insert(params.begin(), permissions.begin(), permissions.end());
                sql = "UPDATE " + table + " SET accessTrust = ?, containerTrust = ? WHERE id = ?";
                result = "Everyone is now trusted";
            } else if (type == 1) {
                params.insert(params.begin(), {"1"});
                sql = "UPDATE " + table + " SET permissionTrust = 1 WHERE id = ?";
                result = "Everyone is now permission trusted";
            } else {
                sql = "UPDATE " + table + " SET accessTrust = 0, containerTrust = 0, permissionTrust = 0 WHERE id = ?";
                result = "You untrusted everyone";
            }
        } else {
            // Player's permission handler in a specific claim.
            auto player = plugin.getServer().getPlayer(playerName);
            const std::string table = lands.second ? "members_lands" : "members_subdivisions";
            if (player) {
                if (type == 0) { // full trust, access trust, and container trust
                    params.insert(params.end(), permissions.begin(), permissions.end());
                    sql = "INSERT INTO " + table + " (parentId, xuid, accessTrust, containerTrust) VALUES (?, " + player->getXuid() + ", ?, ?) "
                          "ON CONFLICT (parentId, xuid) DO UPDATE SET "
                          "accessTrust = excluded.accessTrust,"
                          "containerTrust = excluded.containerTrust";
                    result = "That player is now trusted";
                } else if (type == 1) { // permission trust
                    sql = "INSERT INTO " + table + " (parentId, xuid, permissionTrust) VALUES (?, " + player->getXuid() + ", 1) "
                          "ON CONFLICT (parentId, xuid) DO UPDATE SET "
                          "permissionTrust = excluded.permissionTrust";
                    result = "That player is now permission trusted";
                } else {
                    sql = "DELETE FROM " + table + " WHERE parentId = ? AND xuid = " + player->getXuid() + ";";
                    result = "Everyone is no longer trusted";
                }
            } else {
                return  "That player is not currently online.";
            }
        }
        execute(sql, params);
        return result;
    }



}
