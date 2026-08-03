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
        float x = senderLocation.getX();
        float z = senderLocation.getZ();
        std::vector<int> locations = {
            static_cast<int>(std::floor(x - radius)),
            static_cast<int>(std::floor(x + radius)),
            static_cast<int>(std::floor(z - radius)),
            static_cast<int>(std::floor(z + radius)),
        };
        const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({senderLocation.getX(), senderLocation.getZ()});
        const bool isOverlapping = plugin.landsDB->checkOverlap(locations);

        if (landId > -1) {
            // Detect if you are claiming inside a claim
            sender.sendMessage("You can;t claim here cuz tgere is another claim bruhr");
            return false;
        } else if (isOverlapping) {
            // Detect overlapping claims
            sender.sendMessage("You can't claim here cuz there is another land that will be overlapped, kys!!!!!!!!");
            return  false;
        } else if (radius < 2) {
            // Detect whether the radius is unacceptable lmfao kys
            sender.sendMessage("You can't claim a land with that small radius, please kys!11111111");
            return false;
        }
        
        plugin.landsDB->createLand(xuid, locations);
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