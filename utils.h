#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <direct.h>
#define make_dir(name) _mkdir(name)
#else
#include <sys/stat.h>
#define make_dir(name) mkdir(name, 0777)
#endif

void create_file(char *path, char *content)
{
    FILE *file = fopen(path, "w");
    if (file)
    {
        if (content)
            fprintf(file, "%s", content);
        fclose(file);
        printf("  [FILE] %s\n", path);
    }
}

void append_to_file(char *path, char *content)
{
    char line[1024];
    int exists_in_file = 0;

    FILE *file_read = fopen(path, "r");

    if (file_read == NULL)
    {
        create_file(path, content);
        return;
    }

    while (fgets(line, sizeof(line), file_read))
    {
        if (strstr(line, content))
        {
            exists_in_file = 1;
            break;
        }
    }
    fclose(file_read);

    if (!exists_in_file)
    {
        FILE *file_append = fopen(path, "a");
        if (file_append)
        {
            fprintf(file_append, "%s", content);
            fclose(file_append);
            printf("  [MODIFIED] %s\n", path);
        }
    }
}

int ask_confirmation(char *question)
{
    char response;
    printf("%s (y/n): ", question);
    scanf(" %c", &response);
    return (tolower(response) == 'y');
}

int is_flutter_project()
{
    FILE *file = fopen("pubspec.yaml", "r");
    if (file)
    {
        fclose(file);
        return 1;
    }
    return 0;
}

#endif