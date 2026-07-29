//
// Created by lenovo on 7/29/26.
//

#include "utils/database/Lands.h"
#include <string>
namespace stonelocker::database {
    Lands::Lands(const std::string &path) : Manager(path) {
        createTables();
    }

    void Lands::createTables() {
        createTable("lands", "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                              "xuid TEXT,"
                              "bounderyLeftX INTEGER NOT NULL,"
                              "bounderyRightX INTEGER NOT NULL,"
                              "bounderyLeftZ INTEGER NOT NULL,"
                              "bounderyRightZ INTEGER NOT NULL");
    }
}