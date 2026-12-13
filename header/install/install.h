#ifndef INSTALL_H
#define INSTALL_H

#include <stdint.h>

/*
Creates local file to signal that package ist installed
Parameter: Path to local file
Return: None
*/ 
extern void addLocalPackageFile (const char _sPacFile[]);

#endif
