//
// Created by lenovo on 8/1/26.
//
#include "commands/Handler.h"

namespace stonelocker::commands {
    Handler &Handler::instance() {
        static Handler inst;
        return inst;
    }

    void Handler::registerCommand(const CommandInformation &info, CommandHandler handler) {
        CommandCallback reg{info, std::move(handler)};
        commands_[info.name] = std::move(reg);

        // Also register aliases
        // for (auto &alias : info.aliases) {
        //     commands_[alias] = commands_[info.name];
        // }
    }

    const std::map<std::string, CommandCallback> Handler::commandsw() const {
        return commands_;
    }
}
