#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

extern char* packages[1024]; //Stores packages given by user

//These flags determan the action taken
extern uint8_t act_list; //List local packages ore repo ->flag: -l
extern uint8_t act_install; //Install package           ->flag: -i
extern uint8_t act_remove; //Remove package             ->flag: -r
extern uint8_t act_version; //Print version of npkg     ->flag: -v

//These flags give options for the actions
extern uint8_t opt_local; //Used with -l                                 ->flag: -L
extern uint8_t opt_repo; //Used with -l                                  ->flag: -R
extern uint8_t opt_update; //Used for updating package, combined with -i ->flag: -U
extern uint8_t opt_purge; //Used with -r, remove all configs etc.        ->flag: -P
extern uint8_t opt_force; //Force action                                 ->flag: -F --force

/*
Sets flags for action and options
Parameter: Same inputs as "main"
Return: None
*/
extern void decideAction(int argc, char* argv[]);

/*
Looks at input and finds out package
Parameter: Same as "main"
Return: None
*/
extern void decidePac(int argc, char* argv[]);


/*
Perfors Action based on flags
Parameter: None
Return:
    0: Sucsess
    1: Error
*/
uint8_t perform(void);

#endif
