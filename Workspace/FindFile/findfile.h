// author: Julian Rieger
// date: 1.12.26

#ifndef FIND_FILE_H
#define FIND_FILE_H

// searches a file in all directories
// in parameter fileName determines name of file as C-string
void FindFile(const char* fileName);

// adds a directory to directory list
// in parameter dir passes pointer to C-string containing directory name
void AddDirectory(char const* dir);

// removes a directory
// in parameter dir passes pointer to C-string containing directory name
void RemoveDirectory(char const* dir);

// removes all directories
void RemoveAll();

#endif //FIND_FILE_H