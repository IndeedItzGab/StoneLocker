//
// Created by lenovo on 7/25/26.
//
#include "plugin.h"
#include "./events/PreventEntityInteraction.h"

namespace stonelocker::events {
    void PreventEntityInteraction(StoneLocker &plugin, endstone::PlayerInteractActorEvent &event) {
        auto &entity = event.getActor();
        auto &player = event.getPlayer();
        //plugin.getLogger().info("{}", entity.getLocation().get);
        const int locationX = std::floor(entity.getLocation().getX());
        const int locationZ = std::floor(entity.getLocation().getZ());
        const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({locationX, locationZ}, {player.getXuid(), 1});

        // Still on experimental mode;
        if (landId > -1 && owner != player.getXuid() && isAllowed) {
            player.sendMessage("You can't touch this cute entity.");
            event.cancel();
        }
    }
}