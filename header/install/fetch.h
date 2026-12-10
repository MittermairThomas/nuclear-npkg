#ifndef FETCH_H
#define FETCH_H

#include <stdint.h>

extern uint8_t prepInstall(char _sPacName[]);
extern uint8_t fetch(void);
extern void addLocalPackageFile(char _sPacFile[]);

#endif
