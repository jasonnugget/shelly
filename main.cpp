#include <cstdlib>
#include <iostream>

void lsh_loop() {
    char* line;
    char** args;
    int status;

    do {
        std::cout << ">";
        line = lsh_read_line();
        args = lsh_split_line(line);
        status = lsh_lsh_execute(args);
    }
}


int main(int argc, char** argv) {

    lsh_loop();

    return EXIT_SUCCESS;
}