#pragma once
#include <endstone/endstone.hpp>
#include <endstone/event/player/player_join_event.h>

class MyPlugin : public endstone::Plugin {
public:
    void onLoad() override;
    void onEnable() override;
    void onDisable() override;
    void onPlayerJoin(endstone::PlayerJoinEvent &event);

};