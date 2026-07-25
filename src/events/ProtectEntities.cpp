//
// Created by lenovo on 7/24/26.
//
#include "plugin.h"
#include "utils/CheckLand.h"

namespace stonelocker::events {
    void ProtectEntities(StoneLocker &plugin, endstone::ActorDamageEvent &event) {
        auto &entity = event.getActor();
        auto *player = event.getDamageSource().getActor()->asPlayer();
        //plugin.getLogger().info("{}", entity.getLocation().get);
        const int locationX = std::floor(entity.getLocation().getX());
        const int locationZ = std::floor(entity.getLocation().getZ());
        const bool isInLand = stonelocker::utils::checkland(std::vector<int>({locationX, locationZ}));

        // Still on experimental mode;
        if (isInLand) {
            if (player != nullptr) {
                player->sendMessage("You can't attach this cute entity.");
            }
            event.cancel();
        }
    };
}