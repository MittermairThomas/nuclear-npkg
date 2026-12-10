#include "../main.h"

char sSourceRoot[1024] = "http://localhost:8000/";

/*
//These flags determan the action taken
uint8_t fList = 0;       //List local packages ore repo ->command: npkg -l local/repo
uint8_t fInstallBin = 0; //Install binary package ->command: npkg -b <pacName>
uint8_t fUpdate = 0;     //Update packages ->command npkg -u
uint8_t fRemove = 0;     //Remove package ->command: npkg -r <pacName>
uint8_t fPurge = 0;      //Remove package and all files (for example configs) ->command: npkg -p <pacName>
uint8_t fVersion = 0;    //Print version of npkg ->command: npkg -v
*/
uint8_t action = 0;

//This funktion desides what acion to perform based on input arguments
void decideAction(char* arg);

int
main (int argc, char* argv[]) {
    if (argc == 1)
        printf("\033[31mError: No argument\033[0m\n");
    
    decideAction(argv[1]);

    //Perform action
    switch (action) {
        case ACT_ERROR:
            printf("\033[31mError: Argument %s does not exist", argv[1]);
            return 1;
            break;

        case ACT_LIST:
            break;

        case ACT_INSTALL_BIN:
            fetch(argv[2]);
            break;

        case ACT_UPDATE:
            break;

        case ACT_REMOVE:
            break;

        case ACT_PURGE:
            break;

        case ACT_PRINT_VERSION:
            break;
    }
    
    return 0;
}

void
decideAction (char* arg) {
    if      (!strcmp("-l", arg)) action = ACT_LIST;
    else if (!strcmp("-b", arg)) action = ACT_INSTALL_BIN;
    else if (!strcmp("-u", arg)) action = ACT_UPDATE;
    else if (!strcmp("-r", arg)) action = ACT_REMOVE;
    else if (!strcmp("-p", arg)) action = ACT_PURGE;
    else if (!strcmp("-v", arg)) action = ACT_PRINT_VERSION;
    else                         action = ACT_ERROR;
}
