//
// Created by lenovo on 8/1/26.
//
#include "plugin.h"
#include "commands/Handler.h"

namespace stonelocker::commands {
    static bool callback(StoneLocker &plugin, endstone::CommandSender &sender, const std::vector<std::string> &params) {
        const auto &player = sender.asPlayer();
        const auto land = plugin.landsDB->check({std::floor(player->getLocation().getX()), std::floor(player->getLocation().getZ())});

        if (std::get<0>(land) == -1 || std::get<1>(land) != player->getXuid()) {
            sender.sendMessage("There is no land here owned by yoU!!!!!!!!!!!");
            return false;
        }

        std::string res = plugin.landsDB->permissions(plugin, 2, params[0], {std::get<0>(land), true});
        sender.sendMessage("player is now untrusted");
        return true;
    }

    REGISTER(untrust,
        "test",
        "/untrust <player:player>",
        "stonelocker.command.untrust",
        endstone::PermissionDefault::True,
        callback);
}