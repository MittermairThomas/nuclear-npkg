#include "../../main.h"

infoFile*
infoFile_construct(const char _path[]) {
    infoFile* pStruct = (infoFile*) malloc(sizeof(infoFile));

    strcpy(pStruct->path, _path);
    
    pStruct->pFile = fopen(_path, "a+");
    

    return pStruct;
}

void
infoFile_destruct(infoFile* const _pStruct) {
    fclose(_pStruct->pFile);
    free((void*) _pStruct);
}
