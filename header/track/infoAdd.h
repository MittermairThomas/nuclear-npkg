#ifndef TRACK_H
#define TRACK_H

extern uint8_t infoFile_addUserInfo (infoFile* const _pFile, const char _info[]);
extern uint8_t infoFile_addOption (infoFile* const _pFile, const char _option[]);
extern uint8_t infoFile_addDependence (infoFile* const _pFile, const char _dependence[]);
extern uint8_t infoFile_addDependenceOf (infoFile* const _pFile, const char _dependenceOf[]);


extern uint8_t infoFile_setSource (infoFile* const _pFile, const char _source[]);
extern uint8_t infoFile_setVersion (infoFile* const _pFile, const char _version[]);

#endif
