//
// Created by lenovo on 7/23/26.
//

#pragma once
#include <endstone/endstone.hpp>
#include <string>
#include <vector>
#include <memory>

#include "./utils/database/Lands.h"

#include "./events/PreventExplosion.h"
#include "./events/PreventBlockInteraction.h"
#include "./events/PreventBreakBlock.h"
#include "./events/PreventEntityInteraction.h"
#include "./events/PreventPlaceBlock.h"
#include "./events/ProtectEntities.h"

namespace stonelocker {
    class EventListener;
    class StoneLocker : public endstone::Plugin {
    public:
        void onLoad() override;
        void onEnable() override;
        void onDisable() override;
        bool onCommand(endstone::CommandSender &sender, const endstone::Command &command, const std::vector<std::string> &args) override;

        std::unique_ptr<database::Lands> landsDB;
    private:
        std::unique_ptr<EventListener> listener_;
    };


    class EventListener {
    public:
        explicit EventListener(StoneLocker &plugin) : plugin_(plugin) {}
        void onActorDamage(endstone::ActorDamageEvent &event);
        void onBlockPlace(endstone::BlockPlaceEvent &event);
        void onBlockBreak(endstone::BlockBreakEvent &event);
        void onPlayerInteractBlock(endstone::PlayerInteractEvent &event);
        void onPlayerInteractActor(endstone::PlayerInteractActorEvent &event);
        void onBlockExplosion(endstone::BlockExplodeEvent &event);
        void onActorExplosion(endstone::ActorExplodeEvent &event);
    private:
        StoneLocker &plugin_;
    };
}

