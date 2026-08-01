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
        const auto isInLand = plugin.landsDB->check(locationX, locationZ);

        // Still on experimental mode;
        if (isInLand.first > -1 && isInLand.second != player.getXuid()) {
            player.sendMessage("You can't touch this cute entity.");
            event.cancel();
        }
    }
}