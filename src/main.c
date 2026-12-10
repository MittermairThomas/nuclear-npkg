#include "../main.h"

char sSourceRoot[1024] = "http://localhost:8000/";

int
main(int argc, char* argv[]) {
    if (argc == 1)
        printf("\033[31mError: No argument\033[0m\n");

    uint8_t fList = 0; //List local packages ore repo ->command: npkg -l local/repo
    uint8_t fInstallBin = 0; //Install binary package ->command: npkg -b <pacName>
    uint8_t fUpdate = 0; //Update packages ->command npkg -u
    uint8_t fRemove = 0; //Remove package ->command: npkg -r <pacName>
    uint8_t fPurge = 0; //Remove package and all files (for example configs) ->command: npkg -p <pacName>


    return 0;
}
