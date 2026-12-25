#include "../../main.h"

/*
list directory
Parameter: Path to directory
Return: Pointer to arrays
*/
char**
listDir (const char _sPath[]) {
    char** ppStringArray = NULL;

    size_t i = 0;

    ppStringArray = (char**) malloc(sizeof(char*));

    DIR *pDir = opendir(_sPath);
    if(pDir == NULL) {
        printf("\033[31mError: Dirhanler faild\033[0m\n");
        return NULL;
    }

    struct dirent* pEntry;
    while((pEntry = readdir(pDir))) {
        if(!strcmp(pEntry->d_name, "."))
            continue;

        if(!strcmp(pEntry->d_name, ".."))
            continue;
        
        ppStringArray = (char**) realloc(ppStringArray, (i +1) *sizeof(char*));
        ppStringArray[i++] = pEntry->d_name;
    }
    
    ppStringArray = (char**) realloc(ppStringArray, (i +1) *sizeof(char*));
    ppStringArray[i] = NULL;

    closedir(pDir);

    return ppStringArray;
}

/*
Concatonate a file
Parameter: Path to file
Return:
    0: Sucsess
    1: Error
*/
uint8_t
catFile (const char _sPath[]) {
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

/*
Unpacks .tar file
Parameter: path to tarfile
Return:
    0: Succsess
    1: Error
*/
uint8_t
unPack (const char _sPath[]) {
    char sInstallDir[1024] = {'\0'};

    struct archive* pArchiveHandler = archive_read_new();
    struct archive_entry* pArchiveEntry;

    if (pArchiveHandler == NULL) {
        printf("\033[31mError: Could not open tar file\033[0m\n");
        return 1;
    }
    
    //Initialize and open file
    archive_read_support_format_tar(pArchiveHandler);
    archive_read_open_filename(pArchiveHandler, _sPath, 10240);

    
    while (archive_read_next_header(pArchiveHandler, &pArchiveEntry) == ARCHIVE_OK) {
        sprintf(sInstallDir, "/var/npkg.install/%s", archive_entry_pathname(pArchiveEntry));
        archive_entry_set_pathname(pArchiveEntry, sInstallDir);
        archive_read_extract(pArchiveHandler, pArchiveEntry, 0);
    }

    archive_read_free(pArchiveHandler);
    remove(sPacArchive);

    return 0;
}
