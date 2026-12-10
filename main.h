#ifndef MAIN_H
#define MAIN_H

extern char sSourceRoot[1024];
extern char sInstallDir[1024];
extern char sLocalPacDir[1024];

//Actions
#define ACT_ERROR         0
#define ACT_LIST          1
#define ACT_INSTALL_BIN   2
#define ACT_UPDATE        3
#define ACT_REMOVE        4
#define ACT_PURGE         5
#define ACT_PRINT_VERSION 6

//Includes
#include "header/install/fetch.h"

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>

#include <curl/curl.h>

#endif
