//
// Created by lenovo on 7/25/26.
//

#include "plugin.h"
#include "./events/PreventBlockInteraction.h"
#include <map>
#include <vector>

std::map<std::string, std::vector<int>> lastInteraction;
namespace stonelocker::events {
    void PreventBlockInteraction(StoneLocker &plugin, endstone::PlayerInteractEvent &event) {
        auto *block = event.getBlock();
        auto &player = event.getPlayer();
        if (block == nullptr)
            return;
        const int locationX = block->getX();
        const int locationZ = block->getZ();
        const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({locationX, locationZ}, {player.getXuid(), 1});

        if (landId> -1 && !player.isSneaking() && owner != player.getXuid() && !isAllowed) {
            if (lastInteraction[player.getXuid()] == std::vector{locationX, block->getY(), locationZ}) return;
            lastInteraction[player.getXuid()] = {locationX, block->getY(), locationZ};
            player.sendMessage("You can't touch this expensive block.");
            event.cancel();
        }
    }
}