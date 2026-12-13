#include <exception>
#include <iostream>

#include "App.h"

int main() {
    try {
        App app;
        app.run();
    } catch (const std::exception& error) {
        std::cerr << "Blad: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
