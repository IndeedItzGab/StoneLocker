#pragma once
#include <endstone/event/event_handler.hpp>
#include <endstone/event/player/player_join_event.hpp>

class PlayerListener : public endstone::Listener {
  void onPlayerJoin(endstone::PlayerJoinEvent& event);
}