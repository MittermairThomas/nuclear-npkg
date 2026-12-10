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
Unpacks .tar and installs files
Parameter:
Return:
*/
void
install(void) {
    //TODO: Write funktion
}
