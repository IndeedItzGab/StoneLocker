//
// Created by lenovo on 7/24/26.
//
#include "plugin.h"
#include "events/ProtectEntities.h"



namespace stonelocker::events {
    void ProtectEntities(StoneLocker &plugin, endstone::ActorDamageEvent &event) {
        auto &entity = event.getActor();
        auto *damageActor = event.getDamageSource().getActor();
        if (damageActor == nullptr)
            return;

        auto *player = damageActor->asPlayer();
        if (player == nullptr)
            return;

        //plugin.getLogger().info("{}", entity.getLocation().get);
        const int locationX = std::floor(entity.getLocation().getX());
        const int locationZ = std::floor(entity.getLocation().getZ());
        const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({locationX, locationZ}, {player->getXuid(), 0});

        if (landId > -1 && owner != player->getXuid() && !isAllowed) {
            player->sendMessage("You can't attach this cute entity.");
            event.cancel();
        }
    };
}
