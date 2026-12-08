
#include "UserManager.h"
using namespace std;


int main() {
    // constructor  to load users.csv.
    UserManager manager("users.csv");
    // Starts the menu loop and waits until the user saves and exits.
    manager.run();
    // Reports successful termination; the manager destructor runs as main exits.
    return 0;
}
