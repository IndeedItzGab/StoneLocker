//
// Created by lenovo on 8/1/26.
//
#include "plugin.h"
#include "./events/PreventExplosion.h"
#include <string>

namespace stonelocker::events {
    template<typename Event>
    void PreventExplosionImp(StoneLocker &plugin, Event  &event) {
        for (const auto &block : event.getBlockList()) {
            const int locationX = block->getX();
            const int locationZ = block->getZ();
            const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({locationX, locationZ});

            if (landId > -1) {
                event.cancel();
            }
        }
    }

    void PreventExplosion(StoneLocker &plugin, endstone::ActorExplodeEvent  &event) {
        PreventExplosionImp(plugin, event);
    };

    void PreventExplosion(StoneLocker &plugin, endstone::BlockExplodeEvent  &event) {
        PreventExplosionImp(plugin, event);
    }
}