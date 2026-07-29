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
    private:
        void createTables();
    };
}