//
// Created by lenovo on 7/24/26.
//

#include <endstone/endstone.hpp>
#include <vector>
#include <string>
#include <functional>
#include <map>

namespace stonelocker {
    class StoneLocker;
}

namespace stonelocker::commands {
    using CommandHandler = std::function<bool(stonelocker::StoneLocker &, endstone::CommandSender &, const std::vector<std::string> &)>;

    struct CommandInformation {
        std::string name;
        std::string description;
        std::string usages;
        std::string permissions;
        endstone::PermissionDefault defaultPermission;
    };

    struct CommandCallback {
        CommandInformation information;
        CommandHandler handler;
    };

    class Handler {
    public:
        static Handler &instance();

        void registerCommand(const CommandInformation &info, CommandHandler handler);
        const std::map<std::string, CommandCallback> commandsw() const;
    private:
        Handler() = default;
        std::map<std::string, CommandCallback> commands_;
    };

#define REGISTER(cmd_name, desc, usage, permission, defPerms, handler) \
    static bool cmd_name##_registered = []() { \
        CommandInformation info; \
        info.name = #cmd_name; \
        info.description = desc; \
        info.usages = usage; \
        info.permissions = permission; \
        info.defaultPermission = defPerms; \
        Handler::instance().registerCommand(info, handler); \
        return true; \
    }();
}