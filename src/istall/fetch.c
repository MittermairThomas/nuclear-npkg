#include "../../main.h"

//Local directory for install
static char sLocalPacDir[1024] = "/home/thomas/projects/npkg/npkg.packages";

//Online source server
static char sSourceRoot[1024] = "http://localhost:8000/";

static char sRepoPac[1024] = {'\0'}; //Package witch .d.tar extension
static char sSource[2048] = {'\0'}; //Link to package
static char sLocalPac[2048] = {'\0'}; //Local path to package

/*
Prepares for install
Prameter: Name of package
Return:
    0: Package has not been installed, continue
    1: Package already installed, stop
*/
uint8_t
prepInstall (char _sPacName[]) {
    //Combinding stings
    sprintf(sRepoPac, "%s.d.tar", _sPacName);
    sprintf(sSource, "%s%s", sSourceRoot, sRepoPac);    
    sprintf(sLocalPac, "%s/%s", sLocalPacDir, _sPacName);

    //Check if package is already installed
    FILE* pacExists = fopen(sLocalPac, "r");
    if (pacExists != NULL) {
        printf("\033[31mError: Package %s already exists\033[0m\n", _sPacName);
        return 1;
    }

    return 0;
}

/*
Installes file from server using lincurl
Parameter: None
Return:
    0: Installed succsessfully
    1: Error while installing
*/
uint8_t
fetch (void) {
    long httpCode = 0;

    CURLcode returnCode;
    
    printf("Installing from: %s\n", sSource);

    CURL* pCurlHandler = curl_easy_init();
    if (pCurlHandler == NULL) {
        printf("\033[31mError: Curlhanler faild\033[0m\n");
        return 1;
    }
    
    //Set source and just get code
    curl_easy_setopt(pCurlHandler, CURLOPT_URL, sSource);
    curl_easy_setopt(pCurlHandler, CURLOPT_NOBODY, 1L);

    returnCode = curl_easy_perform(pCurlHandler);
    if (returnCode != CURLE_OK) {
        printf("\033[31mError: %s\033[0m\n", curl_easy_strerror(returnCode));
        return 1;
    }

    curl_easy_getinfo(pCurlHandler, CURLINFO_RESPONSE_CODE, &httpCode);
    //Stop when package does not exist
    if (httpCode != 200) {
        printf("\033[31mError: No package found\033[0m\n");
        return 1;
    }

    FILE* pFileHandler = fopen(sRepoPac, "wb");
    if(pFileHandler == NULL) {
        printf("\033[31mError: Filehandler faild\033[0m\n");
        return 1;
    }

    //Set up for installation
    //curl_easy_setopt(pCurlHandler, CURLOPT_NOBODY, 0L);
    curl_easy_reset(pCurlHandler);
    curl_easy_setopt(pCurlHandler, CURLOPT_URL, sSource);
    curl_easy_setopt(pCurlHandler, CURLOPT_WRITEDATA, pFileHandler);

    //Install and stop if faild
    returnCode = curl_easy_perform(pCurlHandler);
    if (returnCode != CURLE_OK) {
        //printf("Error: Curl perform failed");
        printf("\033[31mError: %s\033[0m\n", curl_easy_strerror(returnCode));
        return 1;
    }

    //Cleanup
    fclose(pFileHandler);
    curl_easy_cleanup(pCurlHandler);

    return 0;
}

/*
Creates local file to signal that package ist installed
Parameter: Path to local file
Return: None
*/ 
void
addLocalPackageFile (char _sPacFile[]) {
    FILE* packageFile = fopen(_sPacFile, "wb");
    fclose(packageFile);
}
