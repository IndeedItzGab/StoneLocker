//
// Created by lenovo on 7/31/26.
//

#pragma once
#include "endstone/endstone.hpp"

namespace stonelocker {
    class StoneLocker;
}

namespace stonelocker::events {
    void PreventEntityInteraction(StoneLocker &plugin, endstone::PlayerInteractActorEvent &event);
}