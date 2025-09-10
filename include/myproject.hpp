#pragma once

#include <iostream>
#include <string_view>

namespace myproject
{
inline void say(std::string_view message)
{
	std::cout << message << std::endl;
}
} // namespace myproject