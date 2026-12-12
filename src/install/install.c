#include "../../main.h"

/*
Creates local file to signal that package ist installed
Parameter: Path to local file
Return: None
*/ 
void
addLocalPackageFile (char _sPacFile[]) {
    FILE* packageFile = fopen(_sPacFile, "wb");
    //TODO: Write version etc in file
    fclose(packageFile);
}

/*
Unpacks .tar file
Parameter: path to tarfile
Return:
    0: Succsess
    1: Error
*/
uint8_t
unPack(char _sTarFile[]) {
    char sInstallDir[1024] = {'\0'};

    struct archive* pArchiveHandler = archive_read_new();
    struct archive_entry* pArchiveEntry;

    if (pArchiveHandler == NULL) {
        printf("\033[31mError: Could not open tar file\033[0m\n");
        return 1;
    }
    
    //Initialize and open file
    archive_read_support_format_tar(pArchiveHandler);
    archive_read_open_filename(pArchiveHandler, _sTarFile, 10240);

    
    while (archive_read_next_header(pArchiveHandler, &pArchiveEntry) == ARCHIVE_OK) {
        sprintf(sInstallDir, "/var/npkg.install/%s", archive_entry_pathname(pArchiveEntry));
        archive_entry_set_pathname(pArchiveEntry, sInstallDir);
        archive_read_extract(pArchiveHandler, pArchiveEntry, 0);
    }

    archive_read_free(pArchiveHandler);
    remove(sPacArchive);

    return 0;
}

/*
Installs files
Parameter:
Return:
*/
void
install(void) {
    //TODO: Write funktion
}
