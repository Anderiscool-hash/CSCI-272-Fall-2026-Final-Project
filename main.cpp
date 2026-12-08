// Includes the manager class so main can create and use it.
#include "UserManager.h"

// Allows standard library names without the std:: prefix.
using namespace std;

// Entry point: execution starts here.
int main() {
    // Creates a manager on the stack; its constructor attempts to load users.csv.
    UserManager manager("users.csv");
    // Starts the menu loop and waits until the user saves and exits.
    manager.run();
    // Reports successful termination; the manager destructor runs as main exits.
    return 0;
}