#include "../main.h"

/*
Main function
Parameter: Inputs from terminal
Return:
    0: Succsess
    1: Error
*/
int
main (int argc, char* argv[]) {
    decideAction(argc, argv);
    decidePac(argc, argv);

    perform();
    
    return 0;
}

