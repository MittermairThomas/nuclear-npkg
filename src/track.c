#include "../main.h"

uint8_t
addEntry(const char _sPacFile[]) {
    FILE* pFileHandler = fopen(_sPacFile, "wb");
    if (pFileHandler == NULL) {
        printf("\033[31mError: Filehandler faild\033[0m\n");
        return 1;
    }

    fclose(pFileHandler);

    return 0;
}
