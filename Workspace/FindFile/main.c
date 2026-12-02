// author: Julian Rieger
// date: 1.12.26

#define _DEFAULT_SOURCE
#include <stdio.h>
#include <errno.h>
#include <sys/stat.h>
#include "findfile.h"

// note: build with "make", run tests with "make test" (output -> testoutput.txt)
// the test driver creates its own directory tree "testtree" at the start
// and deletes it again at the end -> runs the same on every system

// test directories (parents before children)
static const char* const testDirs[] = {
    "testtree",
    "testtree/workspace",
    "testtree/workspace/CodeLite",
    "testtree/workspace/CodeLite/FindEntry",
    "testtree/workspace/CodeLite/State",
    "testtree/workspace/gcc",
    "testtree/workspace/gcc/c_test_prog",
    "testtree/workspace/gcc/c_test_prog/Uebung2",
    "testtree/workspace/gcc/TestMake",
    "testtree/workspace/gcc/TestMake/TestHeader",
    "testtree/workspace/gcc/main.c",          // directory named like the file!
    "testtree/workspace/.hidden",             // hidden directory
    "testtree/a",
    "testtree/b",
    "testtree/c",
};

// test files
static const char* const testFiles[] = {
    "testtree/workspace/CodeLite/FindEntry/main.c",
    "testtree/workspace/CodeLite/State/main.c",
    "testtree/workspace/CodeLite/State/state.c",
    "testtree/workspace/gcc/c_test_prog/main.c",
    "testtree/workspace/gcc/c_test_prog/Uebung2/main.c",
    "testtree/workspace/gcc/TestMake/main.c",
    "testtree/workspace/gcc/TestMake/main.h",
    "testtree/workspace/gcc/TestMake/TestHeader/main.c",
    "testtree/workspace/.hidden/main.c",
    "testtree/a/x.txt",
    "testtree/b/x.txt",
    "testtree/c/x.txt",
};

#define NUM_DIRS  (sizeof(testDirs) / sizeof(testDirs[0]))
#define NUM_FILES (sizeof(testFiles) / sizeof(testFiles[0]))

// prints a test header
static void Header(const char* title);

// creates test tree, returns 0 on success, -1 on error
static int CreateTestTree(void);

// deletes test tree (files first, then dirs in reverse order)
static void DeleteTestTree(void);

int main(void)
{
    if(CreateTestTree() != 0)
    {
        fprintf(stderr, "Could not create test tree!\n");
        DeleteTestTree();
        return 1;
    }

    // --- example of the specification ---
    Header("Test 1: Beispiel aus der Angabe");
    AddDirectory("testtree/workspace");
    AddDirectory("testtree/workspace/gcc");
    FindFile("main.c");

    Header("Test 2: Andere Datei");
    FindFile("state.c");

    Header("Test 3: Datei existiert nicht");
    FindFile("linus.c");
    RemoveAll();

    // --- remove ---
    Header("Test 4: RemoveDirectory, Reihenfolge bleibt erhalten");
    AddDirectory("testtree/"
                 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
    AddDirectory("testtree/b");
    AddDirectory("testtree/c");
    RemoveDirectory("testtree/b");
    FindFile("x.txt");

    Header("Test 5: RemoveDirectory mit nicht vorhandenem Verzeichnis");
    RemoveDirectory("testtree/gibtsnicht");

    Header("Test 6: RemoveAll");
    RemoveAll();
    FindFile("x.txt");

    // --- duplicates ---
    Header("Test 7: Verzeichnis doppelt hinzufuegen");
    AddDirectory("testtree/workspace/gcc/TestMake");
    AddDirectory("testtree/workspace/gcc/TestMake");
    FindFile("main.c");

    Header("Test 8: RemoveDirectory entfernt nur ein Vorkommen");
    RemoveDirectory("testtree/workspace/gcc/TestMake");
    FindFile("main.c");
    RemoveAll();

    // --- error cases ---
    Header("Test 9: Mehr als 10 Verzeichnisse");
    for(int i = 0; i < 11; i++)
    {
        AddDirectory("testtree/a");
    }
    RemoveAll();

    Header("Test 10: Nicht existierendes Verzeichnis");
    AddDirectory("testtree/gibtsnicht");
    FindFile("main.c");
    RemoveAll();

    Header("Test 11: Leere Liste");
    FindFile("main.c");
    RemoveDirectory("testtree/a");

    Header("Test 12: Ungueltige Parameter");
    AddDirectory(0);
    AddDirectory("testtree/a");
    RemoveDirectory(0);
    FindFile(0);
    FindFile("");
    RemoveAll();

    Header("Test 13: Pfad zu lang");
    AddDirectory("testtree/"
                 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");

    DeleteTestTree();

    fflush(stderr);
    return 0;
}

static void Header(const char* title)
{
    fflush(stderr);
    printf("========== %s ==========\n", title);
    fflush(stdout);
}

static int CreateTestTree(void)
{
    for(size_t i = 0; i < NUM_DIRS; ++i)
    {
        if(mkdir(testDirs[i], 0755) != 0 && errno != EEXIST) // EEXIST: from aborted run
        {
            perror(testDirs[i]);
            return -1;
        }
    }
    for(size_t i = 0; i < NUM_FILES; ++i)
    {
        FILE* f = fopen(testFiles[i], "w");
        if(f == 0)
        {
            perror(testFiles[i]);
            return -1;
        }
        fclose(f);
    }
    return 0;
}

static void DeleteTestTree(void)
{
    for(size_t i = 0; i < NUM_FILES; ++i)
    {
        if(remove(testFiles[i]) != 0)
        {
            perror(testFiles[i]);
        }
    }
    for(size_t i = NUM_DIRS; i > 0; --i)
    {
        if(remove(testDirs[i - 1]) != 0)
        {
            perror(testDirs[i - 1]);
        }
    }
}
