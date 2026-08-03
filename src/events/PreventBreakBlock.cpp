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

        const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({locationX, locationZ}, {player.getXuid(), 0});

        if (landId > -1 && owner != player.getXuid() && !isAllowed) {
            player.sendMessage("You can't break block here.");
            event.cancel();
        }
    }
}