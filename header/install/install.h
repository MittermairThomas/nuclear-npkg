#ifndef INSTALL_H
#define INSTALL_H

#include <stdint.h>

/*
Creates local file to signal that package ist installed
Parameter: Path to local file
Return: None
*/ 
extern void addLocalPackageFile (char _sPacFile[]);

/*
Unpacks .tar file
Parameter: Path to tarfile
Return:
    0: Succsess
    1: Error
*/
extern uint8_t unPack(char _sTarFile[]);

#endif
