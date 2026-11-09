#include "Machine.h"
#include "Menu.h"

int main() {
    Machine machine;
    Menu menu(machine);
    menu.run();
    return 0;
}