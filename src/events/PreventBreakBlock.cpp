//
// Created by lenovo on 7/25/26.
//
#include "plugin.h"
#include "./events/PreventBreakBlock.h"

namespace stonelocker::events {
    void PreventBreakBlock (StoneLocker &plugin, endstone::BlockBreakEvent &event) {
        auto &block = event.getBlock();
        auto &player = event.getPlayer();
        const int locationX = block.getX();
        const int locationZ = block.getZ();

        const auto isInLand = plugin.landsDB->check(locationX, locationZ);

        if (isInLand.first > -1 && isInLand.second != player.getXuid()) {
            player.sendMessage("You can't break block here.");
            event.cancel();
        }
    }
}