
#include "plugin.h"
#include "commands/Handler.h"

namespace stonelocker::commands {
    static bool callback(StoneLocker &plugin, endstone::CommandSender &sender, const std::vector<std::string> &params) {
        const auto [landId, owner, isLand, isAllowed] = plugin.landsDB->check({sender.asActor()->getLocation().getX(), sender.asActor()->getLocation().getZ()});

        if (landId == -1 || owner != sender.asPlayer()->getXuid()) {
            sender.sendMessage("You have no land in this location lol bruh noob idk kys!");
            return false;
        }
        plugin.landsDB->deleteLand(landId);
        sender.sendMessage("Land abandoned");
        return true;
    }

    REGISTER(abandonclaim,
            "test",
            "/abandonclaim",
            "stonelocker.command.abandonclaim",
            endstone::PermissionDefault::True,
            callback);
}