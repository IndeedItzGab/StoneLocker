//
// Created by lenovo on 7/31/26.
//
#include "plugin.h"
#include "commands/Handler.h"

namespace stonelocker::commands {
    static bool callback(StoneLocker &plugin, endstone::CommandSender &sender, const std::vector<std::string> &params) {
        int radius = 4;

        if (!params.empty())
            radius = std::stoi(params[0]);

        std::string xuid = sender.asPlayer()->getXuid();
        auto senderLocation = sender.asActor()->getLocation();
        plugin.landsDB->createLand(xuid,
                        std::floor(senderLocation.getX() - static_cast<float>(radius)),
                        std::floor(senderLocation.getX() + static_cast<float>(radius)),
                        std::floor(senderLocation.getZ() - static_cast<float>(radius)),
                        std::floor(senderLocation.getZ() + static_cast<float>(radius)));

        sender.sendMessage("Land created");
        return true;
    }

    REGISTER(claim,
            "test",
            "/claim [radius:int]",
            "stonelocker.command.claim",
            endstone::PermissionDefault::True,
            callback);
}