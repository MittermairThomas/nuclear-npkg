#include "../main.h"

char* packages[1024] = {'\0'}; //Stores packages given by user

//These flags determan the action taken
uint8_t act_list = 0; //List local packages ore repo ->flag: -l --list
uint8_t act_install = 0; //Install package           ->flag: -i --install
uint8_t act_remove = 0; //Remove package             ->flag: -r --remove
uint8_t act_version = 0; //Print version of npkg     ->flag: -v --version

//These flags give options for the actions
uint8_t opt_local = 0; //Used with -l                                 ->flag: -L --local
uint8_t opt_repo = 0; //Used with -l                                  ->flag: -R --repo
uint8_t opt_update = 0; //Used for updating package, combined with -i ->flag: -U --upate
uint8_t opt_purge = 0; //Used with -r, remove all configs etc.        ->flag: -P --purge
uint8_t opt_force = 0; //Force action                                 ->flag: -F --force

//Other flags
uint8_t nonStdRepo = 0; //Set 1 if a non standert repo is given

/*
Perfors Action based on flags
Parameter: None
Return:
    0: Sucsess
    1: Error
*/
uint8_t
perform(void) {
    char** ppEirEntry;

    uint8_t i = 0;

    if (act_list) {
        if (opt_local) {
            ppEirEntry = listDir("/var/npkg.local");
            
            while (ppEirEntry[i] != NULL)
                printf("%s\n", ppEirEntry[i++]);
        }

        if (opt_repo) {
            getIndex();
            catFile("/var/npkg.index");
        }
    }

    else if (act_install) {
        if (!opt_local) {
            if (getIndex())               return 1;
            if (prepInstall(packages[0])) return 1;
            if (fetch())                  return 1;
            if (unPack(sPacArchive))      return 1;
            addLocalPackageFile(sLocalPac);
        }
    }

    else if (act_remove) {
    }

    else if (act_version) {
    }

    return 0;
}

/*
Looks at input and finds out package
Parameter: Same as "main"
Return: None
*/
void
decidePac(int argc, char* argv[]) {
    int i, j = 0; //Index for packages anc counting for loop

    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-')
            continue;

        packages[j++] = argv[i];
    }

    packages[j] = NULL;
}

/*
Sets flags for action and options
Parameter: Same inputs as "main"
Return: None
*/
void
decideAction (int argc, char* argv[]) {
    if (argc == 1) {
        printf("\033[31mError: No argument\033[0m\n");
        return;
    }

    if (argc >= 1000) {
        printf("\033[31mError: To many argument\033[0m\n");
        return;
    }

    int i, j = 0; //Counting for-loops
    
    //Setting act and opt flag
    for (i = 1; i < argc; i++) {
        if (argv[i][0] != '-')
            continue;
        

        //Argunemts using "--"
        if (argv[i][1] == '-') {
            //Actions
            if (!strncmp(argv[i], "--list", 6))
                act_list = 1;

            if (!strncmp(argv[i], "--install", 9))
                act_install = 1;
            
            if (!strncmp(argv[i], "--remove", 8))
                act_remove = 1;

            if (!strncmp(argv[i], "--version", 9))
                act_version = 1;
            
            //Options
            if (!strncmp(argv[i], "--local", 7))
                opt_local = 1;

            if (!strncmp(argv[i], "--repo", 6))
                opt_repo = 1;
            
            if (!strncmp(argv[i], "--update", 8))
                opt_update = 1;

            if (!strncmp(argv[i], "--purge", 7))
                opt_purge = 1;

            if (!strncmp(argv[i], "--force", 7))
                opt_force = 1;


            //Source & Target
            if (!(strncmp(argv[i], "--src=", 6))) {
                nonStdRepo = 1;
                sprintf(sSourceRoot, "%s", strchr(argv[i], '=') + 1);
            }
                 
            if (!(strncmp(argv[i], "--target=", 9)))
                nonStdRepo = 1;
            
            continue;
        }
        
        //Arguments using "-"
        for (j = 1; argv[i][j] != '\0'; j++) {
            switch (argv[i][j]) {
                case 'l':
                    act_list = 1;
                    break;

                case 'i':
                    act_install = 1;
                    break;

                case 'r':
                    act_remove = 1;
                    break;

                case 'v':
                    act_version = 1;
                    break;

                case 'L':
                    opt_local = 1;
                    break;

                case 'R':
                    opt_local = 0;
                    opt_repo = 1;
                    break;

                case 'U':
                    opt_update = 1;
                    break;

                case 'P':
                    opt_purge = 1;
                    break;

                case 'F':
                    opt_force = 1;
                    break;

                default:
                    break;
            }
        }
    }

    if (!(act_list | act_version | act_remove | act_install))
        printf("\033[31mError: No action given\033[0m\n");

    if (act_install && !(opt_repo | opt_local) && nonStdRepo)
        opt_repo = 1;

}
