//
// Created by lenovo on 8/1/26.
//
#include "plugin.h"
#include "commands/Handler.h"

namespace stonelocker::commands {
    static bool callback(StoneLocker &plugin, endstone::CommandSender &sender, const std::vector<std::string> &params) {
        const auto &player = sender.asPlayer();
        const auto land = plugin.landsDB->check(std::floor(player->getLocation().getX()), std::floor(player->getLocation().getZ()));
        plugin.landsDB->permissions(3, sender.asPlayer()->getXuid(), {land.first, std::nullopt});

        sender.sendMessage("player is now permission trust");
        return true;
    }

    REGISTER(permissiontrust,
        "test",
        "/permissiontrust <player:player>",
        "stonelocker.command.permissiontrust",
        endstone::PermissionDefault::True,
        callback);
}