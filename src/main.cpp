//
// Created by lenovo on 7/23/26.
//

#include "plugin.h"
#include "utils/database/Lands.h"
#include "commands/Handler.h"

#include <filesystem>
#include <fstream>


using namespace stonelocker;
ENDSTONE_PLUGIN("stonelocker", "1.0.0", StoneLocker) {
    prefix="StoneLocker";
    description="This plugin is still underdevelopment.";
    authors={"IndeedItzGab"};

    for (const auto &[name, cmd] : commands::Handler::instance().commandsw()) {
        command(cmd.information.name)
            .description(cmd.information.description)
            .usages(cmd.information.usages)
            .permissions(cmd.information.permissions);
    }
}

void StoneLocker::onLoad() {
    getLogger().info("StoneLocker was loaded!");

    // Initialize the main folder for configuration and storing/fetching data(s) as database
    std::filesystem::path folder = "./plugins/StoneLocker";
    std::filesystem::create_directory(folder);

    // Create the database(s) folder and file
    std::filesystem::path databaseFolder = "./plugins/StoneLocker/db";
    std::filesystem::create_directory(databaseFolder);

    landsDB = std::make_unique<database::Lands>("./plugins/StoneLocker/db/lands.db");

    // Create the configuration file for this plugin. ( Currently not used cuz I have not done anything special yet :P )
    std::ofstream config(folder / "config.json");
    config.close();
}

void StoneLocker::onEnable() {
    getLogger().info("StoneLocker was Enabled!");

    listener_ = std::make_unique<EventListener>(*this);
    registerEvent(&EventListener::onActorDamage, *listener_);
    registerEvent(&EventListener::onBlockPlace, *listener_);
    registerEvent(&EventListener::onBlockBreak, *listener_);
    registerEvent(&EventListener::onPlayerInteractBlock, *listener_);
    registerEvent(&EventListener::onPlayerInteractActor, *listener_);
    registerEvent(&EventListener::onBlockExplosion, *listener_);
    registerEvent(&EventListener::onActorExplosion, *listener_);
    // registerEvent(&EventListener::onPacketReceive, *listener_);
    // 21: Handles update block event - This also allow to make false block (visualization for StoneLocker like GriefPrevention)
    // 58: Handles level chunk event
    // registerEvent(&EventListener::onPacketSend, *listener_);

}

void StoneLocker::onDisable() {
    getLogger().info("StoneLocker was Disabled!");
}

void EventListener::onActorDamage(endstone::ActorDamageEvent &event) {
    events::ProtectEntities(plugin_,event);
}

void EventListener::onBlockBreak(endstone::BlockBreakEvent &event) {
    events::PreventBreakBlock(plugin_, event);
}

void EventListener::onPlayerInteractBlock(endstone::PlayerInteractEvent &event) {
    events::PreventBlockInteraction(plugin_, event);
}

void EventListener::onBlockPlace(endstone::BlockPlaceEvent &event) {
    events::PreventPlaceBlock(plugin_, event);
}

void EventListener::onPlayerInteractActor(endstone::PlayerInteractActorEvent &event) {
    events::PreventEntityInteraction(plugin_, event);
}

void EventListener::onBlockExplosion(endstone::BlockExplodeEvent &event) {
    events::PreventExplosion(plugin_, event);
}

void EventListener::onActorExplosion(endstone::ActorExplodeEvent &event) {
    events::PreventExplosion(plugin_, event);
}


bool StoneLocker::onCommand(endstone::CommandSender &sender, const endstone::Command &command, const std::vector<std::string> &args) {
    auto &registry = commands::Handler::instance();
    auto commands = registry.commandsw();
    auto res = commands.find(command.getName());

    if (res != registry.commandsw().end()) {
        return res->second.handler(*this, sender, args);
    }
    return false;
}
