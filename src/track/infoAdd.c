#include "../../main.h"

uint8_t
infoFile_addUserInfo (infoFile* const _pFile, const char _info[]) {
    char nextLine[128] = {'\0'};
    char newFile_name[128] = {'\0'};

    sprintf(newFile_name, "%s.new", _pFile->path);
    infoFile* const newFile = infoFile_construct(newFile_name);

    if (newFile->pFile == NULL) {
        printf("\033[31mError: Filehandler failed\033[0m\n");
        return 1;
    }
    
    rewind(_pFile->pFile);
    while (fgets(nextLine, sizeof(nextLine), _pFile->pFile)) {
        fputs(nextLine, newFile->pFile);

        if(!strcmp(nextLine, "--User-info\n"))
            fputs(_info, newFile->pFile);

    }

    fclose(_pFile->pFile);   
    
    _pFile->pFile = fopen(newFile_name, "a+");
    rename(newFile_name, _pFile->path);
    
    infoFile_destruct(newFile);
    return 0;
}

uint8_t
infoFile_addDependence (infoFile* const _pFile, const char _dependence[]) {
    char nextLine[128] = {'\0'};
    char newFile_name[128] = {'\0'};

    sprintf(newFile_name, "%s.new", _pFile->path);
    infoFile* const newFile = infoFile_construct(newFile_name);

    if (newFile->pFile == NULL) {
        printf("\033[31mError: Filehandler failed\033[0m\n");
        return 1;
    }
    
    rewind(_pFile->pFile);
    while (fgets(nextLine, sizeof(nextLine), _pFile->pFile)) {
        fputs(nextLine, newFile->pFile);

        if(!strcmp(nextLine, "--Dependences\n"))
            fputs(_dependence, newFile->pFile);

    }

    fclose(_pFile->pFile);   
    
    _pFile->pFile = fopen(newFile_name, "a+");
    rename(newFile_name, _pFile->path);
    
    infoFile_destruct(newFile);
    return 0;
}

uint8_t
infoFile_addDependenceOf (infoFile* const _pFile, const char _dependenceOf[]) {
    char nextLine[128] = {'\0'};
    char newFile_name[128] = {'\0'};

    sprintf(newFile_name, "%s.new", _pFile->path);
    infoFile* const newFile = infoFile_construct(newFile_name);

    if (newFile->pFile == NULL) {
        printf("\033[31mError: Filehandler failed\033[0m\n");
        return 1;
    }
    
    rewind(_pFile->pFile);
    while (fgets(nextLine, sizeof(nextLine), _pFile->pFile)) {
        fputs(nextLine, newFile->pFile);

        if(!strcmp(nextLine, "--Dependence-of\n"))
            fputs(_dependenceOf, newFile->pFile);

    }

    fclose(_pFile->pFile);   
    
    _pFile->pFile = fopen(newFile_name, "a+");
    rename(newFile_name, _pFile->path);
    
    infoFile_destruct(newFile);
    return 0;
}

uint8_t
infoFile_addOption (infoFile* const _pFile, const char _option[]) {
    char nextLine[128] = {'\0'};
    char newFile_name[128] = {'\0'};

    sprintf(newFile_name, "%s.new", _pFile->path);
    infoFile* const newFile = infoFile_construct(newFile_name);

    if (newFile->pFile == NULL) {
        printf("\033[31mError: Filehandler failed\033[0m\n");
        return 1;
    }
    
    rewind(_pFile->pFile);
    while (fgets(nextLine, sizeof(nextLine), _pFile->pFile)) {
        fputs(nextLine, newFile->pFile);

        if(!strcmp(nextLine, "--Option-flag\n"))
            fputs(_option, newFile->pFile);

    }

    fclose(_pFile->pFile);   
    
    _pFile->pFile = fopen(newFile_name, "a+");
    rename(newFile_name, _pFile->path);
    
    infoFile_destruct(newFile);
    return 0;
}


uint8_t
infoFile_setVersion (infoFile* const _pFile, const char _version[]) {
    char nextLine[128] = {'\0'};
    char newFile_name[128] = {'\0'};

    sprintf(newFile_name, "%s.new", _pFile->path);
    infoFile* const newFile = infoFile_construct(newFile_name);

    if (newFile->pFile == NULL) {
        printf("\033[31mError: Filehandler failed\033[0m\n");
        return 1;
    }
    
    rewind(_pFile->pFile);
    while (fgets(nextLine, sizeof(nextLine), _pFile->pFile)) {
        if(!strcmp(nextLine, "--Verison\n")) {
            fputs(nextLine, newFile->pFile);
            fputs(_version, newFile->pFile);
            continue;
        }

        fputs(nextLine, newFile->pFile);
    }

    fclose(_pFile->pFile);   
    
    _pFile->pFile = fopen(newFile_name, "a+");
    rename(newFile_name, _pFile->path);
    
    infoFile_destruct(newFile);
    return 0;
}

uint8_t
infoFile_setSource (infoFile* const _pFile, const char _source[]) {
    char nextLine[128] = {'\0'};
    char newFile_name[128] = {'\0'};

    sprintf(newFile_name, "%s.new", _pFile->path);
    infoFile* const newFile = infoFile_construct(newFile_name);

    if (newFile->pFile == NULL) {
        printf("\033[31mError: Filehandler failed\033[0m\n");
        return 1;
    }
    
    rewind(_pFile->pFile);
    while (fgets(nextLine, sizeof(nextLine), _pFile->pFile)) {
        fputs(nextLine, newFile->pFile);

        if(!strcmp(nextLine, "--Source\n")) {
            fputs(nextLine, newFile->pFile);
            fputs(_source, newFile->pFile);
            continue;
        }

        fputs(nextLine, newFile->pFile);
    }

    fclose(_pFile->pFile);   
    
    _pFile->pFile = fopen(newFile_name, "a+");
    rename(newFile_name, _pFile->path);
    
    infoFile_destruct(newFile);
    return 0;
}
