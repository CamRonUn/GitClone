#include <iostream>

#include "src/helper_lib/Sha256/sha256.h"

int main() {
    std::string test = "test";
    std::println("{}", sha256::hash(test));
    return 1;
}
