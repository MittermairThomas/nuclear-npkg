#ifndef UTILS_H
#define UTILS_H

/*
List directory
Parameter: Path to directory
Return:
    0: Sucsess
    1: Error
*/
uint8_t listDir(const char _sPath[]);

/*
Concatonate a file
Parameter: Path to file
Return:
    0: Sucsess
    1: Error
*/
uint8_t catFile(const char _sPath[]);

#endif
