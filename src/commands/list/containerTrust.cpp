//
// Created by lenovo on 8/1/26.
//
#include "plugin.h"
#include "commands/Handler.h"

namespace stonelocker::commands {
    static bool callback(StoneLocker &plugin, endstone::CommandSender &sender, const std::vector<std::string> &params) {
        const auto &player = sender.asPlayer();
        const auto land = plugin.landsDB->check(std::floor(player->getLocation().getX()), std::floor(player->getLocation().getZ()));
        plugin.landsDB->permissions(2, sender.asPlayer()->getXuid(), {land.first, std::nullopt});

        sender.sendMessage("player is now container trust");
        return true;
    }

    REGISTER(containertrust,
        "test",
        "/containertrust <player:player>",
        "stonelocker.command.containertrust",
        endstone::PermissionDefault::True,
        callback);
}