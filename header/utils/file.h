#ifndef DEF_H
#define DEF_H

#include <stdio.h>

typedef struct
infoFile {
    char path[64];

    FILE* pFile;
} infoFile;

extern infoFile* infoFile_construct (const char _path[]);
extern void      infoFile_destruct (infoFile* const _pStruct);

#endif
