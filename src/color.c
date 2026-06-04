#include "color.h"

#include <string.h>

const char* get_ansi_color(const char* color_name)
{
    if (strcmp(color_name, "white") == 0)
    {
        return "\e[0;37m";
    }
    else if (strcmp(color_name, "red") == 0)
    {
        return "\e[0;31m";
    }
    else if (strcmp(color_name, "bright_red") == 0)
    {
        return "\e[0;91m";
    }
    else if (strcmp(color_name, "green") == 0)
    {
        return "\e[0;32m";
    }
    else if (strcmp(color_name, "bright_green") == 0)
    {
        return "\e[0;92m";
    }
    else if (strcmp(color_name, "blue") == 0)
    {
        return "\e[0;34m";
    }
    else if (strcmp(color_name, "bright_blue") == 0)
    {
        return "\e[0;94m";
    }
    else if (strcmp(color_name, "yellow") == 0)
    {
        return "\e[0;33m";
    }
    else if (strcmp(color_name, "bright_yellow") == 0)
    {
        return "\e[0;93m";
    }
    else if (strcmp(color_name, "cyan") == 0)
    {
        return "\e[0;36m";
    }
    else if (strcmp(color_name, "bright_cyan") == 0)
    {
        return "\e[0;96m";
    }
    else if (strcmp(color_name, "magenta") == 0)
    {
        return "\e[0;35m";
    }
    else if (strcmp(color_name, "bright_magenta") == 0)
    {
        return "\e[0;95m";
    }
    return "\033[0m";
}
