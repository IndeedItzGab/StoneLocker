//
// Created by lenovo on 8/1/26.
//

#pragma once
#include "endstone/endstone.hpp"

namespace stonelocker {
    class StoneLocker;
}

namespace stonelocker::events {
    void PreventExplosion(StoneLocker &plugin, endstone::BlockExplodeEvent &event);
    void PreventExplosion(StoneLocker &plugin, endstone::ActorExplodeEvent &event);
}