//
// Created by lenovo on 7/31/26.
//

#pragma once
#include "endstone/endstone.hpp"
#include <map>

namespace stonelocker {
    class StoneLocker;
}

namespace stonelocker::events {

    void PreventBlockInteraction(StoneLocker &plugin, endstone::PlayerInteractEvent &event);
}
