// author: Julian Rieger
// date: 1.12.26

#define _DEFAULT_SOURCE
#include <stdio.h>
#include <string.h>
#include <ftw.h>

#include "findfile.h"

///////////////////
// MACROS
///////////////////
#define MAX_DIRECTORIES 10  // acc. specification: max. 10 directories for search
#define MAX_PATH_LEN 128 // design decision: max 128 chars for path of directory (incl. \0)
#define MAX_OPEN_FDS 20 // max. directories ftw() may keep open at once

///////////////////
// STATIC VARIABLES
///////////////////
static char directories[MAX_DIRECTORIES][MAX_PATH_LEN]; // 2D array holding paths
static size_t dirCount = 0; // number of stored directories as static variable

// file name searched by FindFile; ftw() has no user-data parameter for
// the callback, so the name is passed via this static variable
static char const* searchName = 0;


// callback for ftw(): called for every entry in the directory tree
// if func returns 0 ftw keeps searching
// parameters of callback func are determined by ftw func
static int CheckEntry(char const* path, struct stat const* sb, int typeflag);

void FindFile(const char* fileName)
{
    if(fileName == 0 || fileName[0] == '\0')
    {
        fprintf(stderr, "Invalid file name!\n");
        return;
    }
    if(dirCount == 0)
    {
        fprintf(stderr, "Directory list is empty!\n");
        return;
    }

    searchName = fileName; // save for callback func

    // walk every stored directory
    for(size_t d = 0; d < dirCount; ++d)
    {
        printf("Suche %s in %s:\n", fileName, directories[d]);
        fflush(stdout); // keep order of stdout and stderr output

        if(ftw(directories[d], CheckEntry, MAX_OPEN_FDS) == -1)
        {
            perror(directories[d]); // e.g. directory does not exist
        }
        printf("\n");
    }

    searchName = 0;
}

void AddDirectory(char const* dir)
{
    if(dirCount >= MAX_DIRECTORIES)
    {
        fprintf(stderr, "Cannot add more than %d directories!\n", MAX_DIRECTORIES);
        return;
    }
    if(dir == 0)
    {
        fprintf(stderr, "Invalid directory!\n");
        return;
    }

    size_t j = 0;
    while(dir[j] != '\0')
    {
        if(j >= MAX_PATH_LEN - 1) // 1 sign for \0
        {
            fprintf(stderr, "File path must not be longer than %d chars!\n", MAX_PATH_LEN - 1);
            return;
        }
        directories[dirCount][j] = dir[j];
        ++j;
    }
    directories[dirCount][j] = '\0';
    ++dirCount;
}

void RemoveDirectory(char const* dir)
{
    if(dirCount == 0) // list empty
    {
        fprintf(stderr, "Directory list is empty!\n");
        return;
    }
    if(dir == 0)
    {
        fprintf(stderr, "Invalid directory!\n");
        return;
    }

    for(size_t j = 0; j < dirCount; ++j)
    {
        if(strcmp(directories[j], dir) == 0)
        {
            // shift following entries to the left -> order is preserved
            for(size_t k = j; k + 1 < dirCount; ++k)
            {
                strcpy(directories[k], directories[k + 1]);
            }
            --dirCount;
            directories[dirCount][0] = '\0';
            return; // only remove first occurrence
        }
    }
    fprintf(stderr, "Directory %s not found!\n", dir);
}

void RemoveAll()
{
    dirCount = 0; // reset static variable count to 0
    memset(directories, 0, sizeof(directories)); // hard reset of memory of array
}


static int CheckEntry(char const* path, struct stat const* sb, int typeflag)
{
    (void)sb; // not needed

    if(typeflag != FTW_F) return 0; // only regular files

    // file name = part after the last '/'
    char const* name = strrchr(path, '/');
    name = (name == 0) ? path : name + 1;

    if(strcmp(name, searchName) == 0)
    {
        printf("%s\n", path);
    }
    return 0;
}