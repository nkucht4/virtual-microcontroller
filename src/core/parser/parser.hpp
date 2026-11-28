#pragma once

#include "command.hpp"

#include <expected>
#include <string>
#include <string_view>

namespace Commands {

std::expected<Command, std::string> parse(std::string_view input);

} 
