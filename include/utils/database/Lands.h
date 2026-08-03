//
// Created by lenovo on 7/29/26.
//

#pragma once
#include <utils/database/DatabaseManager.h>
#include <string>

namespace stonelocker {
    class StoneLocker;
}

namespace stonelocker::database {
    class Lands : public Manager {
    public:
        explicit Lands(const std::string &path);
        void createLand(const std::string &xuid, std::vector<int> &locations);
        void resizeLand(const std::string &xuid, const int &landId,int &ox, int &sx, int &oz, int &sz);
        void deleteLand(const int landId);

        std::tuple<int, std::string, bool, bool> check(const std::pair<int, int> &location, const std::pair<std::string, int> &player = {});
        bool checkOverlap(const std::vector<int> &locations, const int &landId = -1);
        std::string permissions(StoneLocker &plugin, const int &type, const std::string &playerName, const std::pair<int, bool> &lands, const std::vector<std::string> &permissions = {});
    private:
        bool isAllowed(const int &landId, const bool &isLand, const std::pair<std::string, int> &player = {});
        void createTables();
    };
}