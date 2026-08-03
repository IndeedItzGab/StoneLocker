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

        plugin.landsDB->permissions(plugin, 0, sender.asPlayer()->getXuid(), {std::get<0>(land), true}, {"1", "0"});
        sender.sendMessage("player is now access trust");
        return true;
    }

    REGISTER(accesstrust,
        "test",
        "/accesstrust <player:player>",
        "stonelocker.command.accesstrust",
        endstone::PermissionDefault::True,
        callback);
}