//
// Created by lenovo on 7/25/26.
//
#include "plugin.h"
#include "utils/CheckLand.h"

namespace stonelocker::events {
    void PreventEntityInteraction(StoneLocker &plugin, endstone::PlayerInteractActorEvent &event) {
        auto &entity = event.getActor();
        auto *player = event.getActor().asPlayer();
        //plugin.getLogger().info("{}", entity.getLocation().get);
        const int locationX = std::floor(entity.getLocation().getX());
        const int locationZ = std::floor(entity.getLocation().getZ());
        const bool isInLand = stonelocker::utils::checkland(std::vector<int>({locationX, locationZ}));

        // Still on experimental mode;
        if (isInLand) {
            if (player != nullptr) {
                player->sendMessage("You can't touch this cute entity.");
            }
            event.cancel();
        }
    }
}