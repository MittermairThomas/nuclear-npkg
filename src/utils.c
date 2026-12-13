#include "../main.h"

/*
list directory
Parameter: Path to directory
Return:
    0: Sucsess
    1: Error
*/
uint8_t
listDir(const char _sPath[]) {
    DIR *pDir = opendir(_sPath);
    if(pDir == NULL) {
        printf("\033[31mError: Dirhanler faild\033[0m\n");
        return 1;
    }

    struct dirent* pEntry;
    while((pEntry = readdir(pDir))) {
        if(!strcmp(pEntry->d_name, "."))
            continue;

        if(!strcmp(pEntry->d_name, ".."))
            continue;

        printf("%s\n", pEntry->d_name);
    }

    closedir(pDir);

    return 0;
}

/*
Concatonate a file
Parameter: Path to file
Return:
    0: Sucsess
    1: Error
*/
uint8_t
catFile(const char _sPath[]) {
    FILE* pFileHandler = fopen(_sPath, "rb");
    if (pFileHandler == NULL) {
        printf("\033[31mError: Filehanler faild\033[0m\n");
        return 1;
    }

    char buffer[4096] = {'\0'};
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), pFileHandler)) > 0)
        fwrite(buffer, 1, n, stdout);

    fclose(pFileHandler);

    return 0;
}
