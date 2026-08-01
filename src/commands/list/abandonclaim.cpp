
#include "plugin.h"
#include "commands/Handler.h"

namespace stonelocker::commands {
    static bool callback(StoneLocker &plugin, endstone::CommandSender &sender, const std::vector<std::string> &params) {
        const auto land = plugin.landsDB->check(sender.asActor()->getLocation().getX(), sender.asActor()->getLocation().getZ());

        if (land.first > -1) {
            plugin.landsDB->deleteLand(land.first);
            sender.sendMessage("Land abandoned");
        } else {
            sender.sendMessage("You have no land in this location lol bruh noob idk kys!");
        }
        return true;
    }

    REGISTER(abandonclaim,
            "test",
            "/abandonclaim",
            "stonelocker.command.abandonclaim",
            endstone::PermissionDefault::True,
            callback);
}