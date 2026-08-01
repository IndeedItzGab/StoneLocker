//
// Created by lenovo on 7/29/26.
//

#pragma once
#include <utils/database/DatabaseManager.h>
#include <string>

namespace stonelocker::database {
    class Lands : public Manager {
    public:
        explicit Lands(const std::string &path);
        void createLand(const std::string &xuid, int ox, int sx, int oz, int sz);
        void resizeLand(const std::string &xuid, const int &landId,int &ox, int &sx, int &oz, int &sz);
        void deleteLand(const int landId);
        std::pair<int, std::string> check(const int &x, const int &z);

        void permissions(const int type, const std::string &xuid, const std::pair<int, std::optional<int>> &lands);
    private:
        void createTables();
    };
}