#pragma once

#include <string>

namespace ors::app {

/// Tells the player why the game cannot go on: a system dialog, or a message on the web page.
void show_fatal_error(const std::string& text);

}  // namespace ors::app
