#include <cstdlib>
#include "Menu.h"

// you can give it a file to load right away
int main(int argc, char* argv[]) {
    Menu menu;

    if (argc >= 2) {
        int limit = 0;
        if (argc >= 3)
            limit = atoi(argv[2]);
        menu.loadFile(argv[1], limit);
    }

    menu.run();
    return 0;
}
