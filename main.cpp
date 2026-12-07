#include "UserManager.h"

using namespace std;

int main() {
    UserManager manager("users.csv");
    manager.run();
    return 0;
}