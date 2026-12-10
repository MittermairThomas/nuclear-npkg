#include "../../main.h"

char sLocalPacDir[1024] = "/home/thomas/projects/npkg/npkg.packages";
char sSourceRoot[1024] = "http://localhost:8000/";

//Get package from Host-server
uint8_t
fetch(char _sPacName[]) {
    char sSource[2048] = {'\0'};
    char sRepoPac[1024] = {'\0'};
    char sLocalPac[2048] = {'\0'};

    long httpCode = 0;

    CURLcode returnCode;
    
    //Combining string and printing package and source
    sprintf(sRepoPac, "%s.d.tar", _sPacName);
    sprintf(sSource, "%s%s", sSourceRoot, sRepoPac);
    printf("Installing: %s\nfrom: %s\n", _sPacName, sSource);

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
    
    sprintf(sLocalPac, "%s/%s", sLocalPacDir, _sPacName);

    addLocalPackageFile(sLocalPac);

    return 0;
}

void
addLocalPackageFile(char _sPacFile[]) {
    FILE* packageFile = fopen(_sPacFile, "wb");
    fclose(packageFile);
}
