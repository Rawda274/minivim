#include "vim_io.h"

int main(void) {
    int k;
    while ((k = read_key()) != VIM_KEY_EOF) {
        printf("key = %d\r\n", k);
        if (k == 'q') break;
    }
    return 0;
}


