#include "plugin.h"


ENDSTONE_PLUGIN("plugin", "1.0.0", MyPlugin) {
    description = "My first C++ Endstone plugin";
}

void MyPlugin::onLoad() {
    getLogger().info("onLoad is called");
}

void MyPlugin::onEnable() {
    getLogger().info("onEnable is called");
    registerEvent(&MyPlugin::onPlayerJoin, *this);
}

void MyPlugin::onDisable() {
    getLogger().info("onDisable is called");
}

void MyPlugin::onPlayerJoin(endstone::PlayerJoinEvent& event) {
    getServer().broadcastMessage("{} has joined the server", event.getPlayer().getName());

    //player.sendTip("welcome");
}