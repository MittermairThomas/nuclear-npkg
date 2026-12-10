#include "../main.h"

char sSourceRoot[1024] = "http://localhost:8000/";


//These flags determan the action taken
uint8_t act_list = 0; //List local packages ore repo ->command: npkg -l
uint8_t act_install = 0; //Install package ->command: npkg -i <pacName>
uint8_t act_remove = 0; //Remove package ->command: npkg -r <pacName>
uint8_t act_version = 0; //Print version of npkg ->command: npkg -v

uint8_t opt_local = 0; //Used for list flag: -L
uint8_t opt_repo = 0; //Used for list flag: -R
uint8_t opt_update = 0; //Used for updating package, combined with -i
uint8_t opt_purge = 0; //Used with -r, remove all configs etc.

//This funktion desides what acion to perform based on input arguments
void decideAction(char* arg);

int
main (int argc, char* argv[]) {
    if (argc == 1)
        printf("\033[31mError: No argument\033[0m\n");
    
    decideAction(argv[1]);
    
    return 0;
}

void
decideAction (char* arg) {
}
