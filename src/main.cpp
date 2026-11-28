#include <cstdlib>
#include "Menu.h"

// you can give it a file (and how many cities) to load right away
// ex: Main data/usa100k.txt 1000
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
