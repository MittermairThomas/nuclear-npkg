#ifndef FETCH_H
#define FETCH_H

#define STD_REPO "http://localhost:8000/"

#include <stdint.h>

//Path to lacal file
extern char sLocalPac[2048];

//Package witch .d.tar extension
extern char sPacArchive[1024];

//Online source server
extern char sSourceRoot[1024];

/*
Prepares for install
Prameter: Name of package
Return:
    0: Package has not been installed, continue
    1: Package already installed, stop
*/
extern uint8_t prepInstall(const char _sPacName[]);

/*
Installes file from server using lincurl
Parameter: None
Return:
    0: Installed succsessfully
    1: Error while installing
*/
extern uint8_t fetch(void);

/*
Install indexfile from source server
Parameter: None
Return:
    0: Succsess
    1: Error
*/
uint8_t getIndex(void);

#endif
