#include <stdint.h>
#include <stdio.h>

struct cli_args {
    uint16_t port_num;
};

void usage() {
	printf("\nport defaults to 8765 or specify with\n\t"
        "./server -p PORT_NUM\n\n");
}