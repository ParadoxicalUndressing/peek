
#include "color.h"
#include "tomlc17.h"
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROGRAM_NAME "peek"
#define VERSION "0.1.0"

void print_help()
{
    printf("Usage: %s [OPTION]... [CATEGORY]...\n", PROGRAM_NAME);
    printf("Personal command reference tool.\n");
    printf("\n");

    printf("  %-20s %s\n", "--config", "open config file in $EDITOR");
    printf("  %-20s %s\n", "-l, --list", "list all available categories");
    printf("  %-20s %s\n", "--help", "display this help and exit");
    printf("  %-20s %s\n", "--version", "output version information and exit");
    printf("\n");

    printf("Examples:\n");
    printf("  %-20s %s\n", "peek", "show all categories");
    printf("  %-20s %s\n", "peek git", "show only git commands");
    printf("  %-20s %s\n", "peek git network", "show multiple categories");
}

void list_categories(toml_result_t result)
{
    for (int i = 0; i < result.toptab.u.tab.size; i++)
    {
        const char* current_top_tab = result.toptab.u.tab.key[i];
        toml_datum_t d = result.toptab.u.tab.value[i];
        toml_datum_t color = toml_get(d, "color");
        if (color.type == TOML_STRING)
        {
            printf("%s%s\033[0m\n", get_ansi_color(color.u.s), current_top_tab);
        }
        else
        {
            printf("%s\n", current_top_tab);
        }
    }
}

int main(int argc, char* argv[])
{
    if (argc > 1)
    {
        for (int i = 0; i < argc; i++)
        {
            if (strcmp(argv[i], "--help") == 0)
            {
                print_help();
                return 0;
            }
            if (strcmp(argv[i], "--version") == 0)
            {
                printf("Version: %s\n", VERSION);
                return 0;
            }
        }
    }

    char* home = getenv("HOME");
    if (home == NULL)
    {
        fprintf(stderr, "Error: $HOME is not set\n");
        return 1;
    }

    char config_path[PATH_MAX];
    snprintf(config_path, sizeof(config_path), "%s/.config/peek.toml", home);

    toml_result_t result = toml_parse_file_ex(config_path);
    if (!result.ok)
    {
        fprintf(stderr, "Error: %s\n", result.errmsg);
        exit(1);
    }

    if (argc > 1)
    {
        for (int i = 0; i < argc; i++)
        {
            if (strcmp(argv[i], "--config") == 0)
            {
                char* editor = getenv("EDITOR");
                if (editor == NULL)
                {
                    editor = "vi";
                }

                char command[PATH_MAX + 128];
                snprintf(command, sizeof(command), "%s \"%s\"", editor, config_path);
                return system(command);
            }

            if (strcmp(argv[i], "--list") == 0 || strcmp(argv[i], "-l") == 0)
            {
                list_categories(result);
                return 0;
            }
        }
    }

    for (int i = 0; i < result.toptab.u.tab.size; i++)
    {
        const char* current_top_tab = result.toptab.u.tab.key[i];
        if (argc > 1)
        {
            int category_found = 0;
            for (int arg_index = 1; arg_index < argc; arg_index++)
            {
                if (strcmp(current_top_tab, argv[arg_index]) == 0)
                {
                    category_found = 1;
                    break;
                }
            }

            if (category_found == 0)
            {
                continue;
            }
        }

        printf("\n");
        toml_datum_t d = result.toptab.u.tab.value[i];
        toml_datum_t color = toml_get(d, "color");
        if (color.type == TOML_STRING)
        {
            printf("%s%s\033[0m\n", get_ansi_color(color.u.s), current_top_tab);
        }
        else
        {
            printf("%s\n", current_top_tab);
        }
        for (int j = 0; j < d.u.tab.size; j++)
        {
            toml_datum_t v = d.u.tab.value[j];
            if (v.type == TOML_ARRAY)
            {
                for (int k = 0; k < v.u.arr.size; k++)
                {
                    toml_datum_t name = toml_get(v.u.arr.elem[k], "name");
                    toml_datum_t description = toml_get(v.u.arr.elem[k], "description");

                    if (name.type == TOML_STRING && description.type == TOML_STRING)
                    {
                        printf("  %-35s %s\n", name.u.s, description.u.s);
                    }
                    else if (name.type == TOML_STRING)
                    {
                        printf("  %-35s\n", name.u.s);
                    }
                }
            }
        }
    }

    if (argc > 1)
    {
        bool not_existing_category_found = false;
        for (int i = 1; i < argc; i++)
        {
            if (argv[i][0] == '-')
                continue;

            toml_datum_t r = toml_get(result.toptab, argv[i]);
            if (r.type == TOML_UNKNOWN)
            {
                not_existing_category_found = true;
                fprintf(stderr, "Error: category '%s' not found\n", argv[i]);
            }
        }

        if (not_existing_category_found)
        {
            fprintf(stderr, "Use 'peek --config' to edit your config\n");
        }
    }

    toml_free(result);
    printf("\n");
}
