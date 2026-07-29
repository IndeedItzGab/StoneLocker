//
// Created by lenovo on 7/25/26.
//

#include "plugin.h"
#include "utils/CheckLand.h"

namespace stonelocker::events {
    void PreventBlockInteraction(StoneLocker &plugin, endstone::PlayerInteractEvent &event) {
        auto *block = event.getBlock();
        auto &player = event.getPlayer();
        if (block == nullptr)
            return;
        const int locationX = block->getX();
        const int locationZ = block->getZ();
        const bool &isInLand = stonelocker::utils::checkland(std::vector<int>({locationX, locationZ}));

        if (isInLand) {
            player.sendMessage("You can't touch this expensive block.");
            event.cancel();
        }
    }
}