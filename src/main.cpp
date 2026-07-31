//
// Created by lenovo on 7/23/26.
//

#include "plugin.h"

#include "utils/database/Lands.h"

#include <filesystem>
#include <fstream>


using namespace stonelocker;
ENDSTONE_PLUGIN("stonelocker", "1.0.0", StoneLocker) {
    prefix="StoneLocker";
    description="This plugin is still underdevelopment.";
    authors={"IndeedItzGab"};

    command("claim")
        .description("Claim a land")
        .usages("/claim <radius:int>");

    permission("stonelocker.command.claim")
        .description("Allow user to use this command.")
        .default_(endstone::PermissionDefault::True);

    command("abandonclaim")
        .description("abandon a land.")
        .usages("/abandonclaim");

    permission("stonelocker.command.abandonclaim")
        .description("Abandon a land.")
        .default_(endstone::PermissionDefault::True);

    command("trust")
       .description("Fully trust a player lmfao")
       .usages("/trust <player: player>");

    permission("stonelocker.command.trust")
        .description("")
        .default_(endstone::PermissionDefault::True);

    command("accesstrust")
       .description("Access trust a player lmfao")
       .usages("/accesstrust <player: player>");

    permission("stonelocker.command.accesstrust")
        .description("")
        .default_(endstone::PermissionDefault::True);

    command("containertrust")
       .description("container trust a player lmfao")
       .usages("/containertrust <player: player>");

    permission("stonelocker.command.containertrust")
        .description("")
        .default_(endstone::PermissionDefault::True);

    command("permissiontrust")
       .description("permission trust a player lmfao")
       .usages("/permissiontrust <player: player>");

    permission("stonelocker.command.permissiontrust")
        .description("")
        .default_(endstone::PermissionDefault::True);

    command("untrust")
       .description("untrust a player lmfao")
       .usages("/untrust <player: player>");

    permission("stonelocker.command.untrust")
        .description("")
        .default_(endstone::PermissionDefault::True);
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

bool StoneLocker::onCommand(endstone::CommandSender &sender, const endstone::Command &command, const std::vector<std::string> &args) {

    if (command.getName() == "claim") {
        int radius = 4;

        if (!args.empty())
            radius = std::stoi(args[0]);

        std::string xuid = sender.asPlayer()->getXuid();
        auto senderLocation = sender.asActor()->getLocation();
        landsDB->createLand(xuid,
                        std::floor(senderLocation.getX() - static_cast<float>(radius)),
                        std::floor(senderLocation.getX() + static_cast<float>(radius)),
                        std::floor(senderLocation.getZ() - static_cast<float>(radius)),
                        std::floor(senderLocation.getZ() + static_cast<float>(radius)));

        sender.sendMessage("Land created");
    } else if (command.getName() == "abandonclaim") {
        const int land = landsDB->check(sender.asActor()->getLocation().getX(), sender.asActor()->getLocation().getZ());

        if (land) {
            landsDB->deleteLand(land);
            sender.sendMessage("Land abandoned");
        } else {
            sender.sendMessage("You have no land in this location lol bruh noob idk kys!");
        }
    } else if (command.getName() == "trust") {

    } else if (command.getName() == "accesstrust") {

    } else if (command.getName() == "containertrust") {

    } else if (command.getName() == "permissiontrust") {

    } else if (command.getName() == "untrust") {

    }
    return true;
}
