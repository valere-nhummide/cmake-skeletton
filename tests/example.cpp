#include <doctest/doctest.h>

#include <myproject.hpp>

TEST_CASE("Saying hello does not throw")
{
	CHECK_NOTHROW(myproject::say("Hello, World!"));
}
