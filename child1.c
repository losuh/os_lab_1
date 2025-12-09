#include <unistd.h>

int main() {
    char buf[256];
    ssize_t n;
    while ((n = read(0, buf, sizeof(buf))) > 0) {
        for (int i = 0; i < n; i++) {
            if (buf[i] >= 'A' && buf[i] <= 'Z')
                buf[i] = buf[i] + ('a' - 'A');
        }
        write(1, buf, n);
    }
    return 0;
}

