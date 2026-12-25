#ifndef UTILS_H
#define UTILS_H

/*
List directory
Parameter: Path to directory
Return: Pointer to arrays
*/
extern char** listDir(const char _sPath[]);

/*
Concatonate a file
Parameter: Path to file
Return:
    0: Sucsess
    1: Error
*/
extern uint8_t catFile(const char _sPath[]);

/*
Unpacks .tar file
Parameter: Path to tarfile
Return:
    0: Succsess
    1: Error
*/
extern uint8_t unPack(const char _sPath[]);

#endif
