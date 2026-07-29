//
// Created by lenovo on 7/25/26.
//
#include "plugin.h"
#include "utils/CheckLand.h"

namespace stonelocker::events {
    void PreventBreakBlock (StoneLocker &plugin, endstone::BlockBreakEvent &event) {
        auto &block = event.getBlock();
        auto &player = event.getPlayer();
        const int locationX = block.getX();
        const int locationZ = block.getZ();
        const bool &isInLand = stonelocker::utils::checkland(std::vector<int>({locationX, locationZ}));

        if (isInLand) {
            player.sendMessage("You can't break block here.");
            event.cancel();
        }
    }
}