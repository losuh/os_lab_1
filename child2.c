#include <unistd.h>

int main() {
    char buf[256];
    ssize_t n;
    while ((n = read(0, buf, sizeof(buf))) > 0) {
        for (int i = 0; i < n; i++) {
            char c = buf[i];
            if (c == ' ' ){
                buf[i] = '_';
                }
        }
        write(1, buf, n);
    }
    return 0;
}

