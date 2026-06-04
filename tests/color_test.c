#include <criterion/criterion.h>
#include <criterion/internal/assert.h>
#include <criterion/internal/test.h>
#include <iso646.h>
#include <string.h>

#include "../src/color.h"

Test(color_test, white)
{
    const char* white = get_ansi_color("white");
    cr_assert(strcmp(white, "\e[0;37m") == 0, "result should be \e[0;37m, but is %s", white);
}

Test(color_test, red)
{
    const char* red = get_ansi_color("red");
    cr_assert(strcmp(red, "\e[0;31m") == 0, "result should be \e[0;31m, but is %s", red);
}

Test(color_test, bright_red)
{
    const char* bright_red = get_ansi_color("bright_red");
    cr_assert(strcmp(bright_red, "\e[0;91m") == 0, "result should be \e[0;91m, but is %s", bright_red);
}

Test(color_test, green)
{
    const char* green = get_ansi_color("green");
    cr_assert(strcmp(green, "\e[0;32m") == 0, "result should be \e[0;32m, but is %s", green);
}

Test(color_test, bright_green)
{
    const char* bright_green = get_ansi_color("bright_green");
    cr_assert(strcmp(bright_green, "\e[0;92m") == 0, "result should be \e[0;92m, but is %s", bright_green);
}

Test(color_test, blue)
{
    const char* blue = get_ansi_color("blue");
    cr_assert(strcmp(blue, "\e[0;34m") == 0, "result should be \e[0;34m, but is %s", blue);
}

Test(color_test, bright_blue)
{
    const char* bright_blue = get_ansi_color("bright_blue");
    cr_assert(strcmp(bright_blue, "\e[0;94m") == 0, "result should be \e[0;94m, but is %s", bright_blue);
}

Test(color_test, yellow)
{
    const char* yellow = get_ansi_color("yellow");
    cr_assert(strcmp(yellow, "\e[0;33m") == 0, "resutl should be \e[0;33m, but is %s", yellow);
}

Test(color_test, bright_yellow)
{
    const char* bright_yellow = get_ansi_color("bright_yellow");
    cr_assert(strcmp(bright_yellow, "\e[0;93m") == 0, "result should be \e[0;93m, but is %s", bright_yellow);
}

Test(color_test, cyan)
{
    const char* cyan = get_ansi_color("cyan");
    cr_assert(strcmp(cyan, "\e[0;36m") == 0, "result should be \e[0;36m, but is %s", cyan);
}

Test(color_test, bright_cyan)
{
    const char* bright_cyan = get_ansi_color("bright_cyan");
    cr_assert(strcmp(bright_cyan, "\e[0;96m") == 0, "result should be \e[0;96m, but is %s", bright_cyan);
}

Test(color_test, magenta)
{
    const char* magenta = get_ansi_color("magenta");
    cr_assert(strcmp(magenta, "\e[0;35m") == 0, "result should be \e[0;35m, but is %s", magenta);
}

Test(color_test, bright_magenta)
{
    const char* bright_magenta = get_ansi_color("bright_magenta");
    cr_assert(strcmp(bright_magenta, "\e[0;95m") == 0, "resutl should be \e[0;95m, but is %s", bright_magenta);
}

Test(color_test, not_existing)
{
    const char* wrong_color = get_ansi_color("this_is_not_a_valid_color");
    cr_assert(strcmp(wrong_color, "\033[0m") == 0, "result should be \033[0m, but is %s", wrong_color);
}
