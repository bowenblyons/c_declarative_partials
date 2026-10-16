/* responsible for command line args */

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "global.c"

int parse_args(struct cli_args * args, int argc, char * argv[]) {
	/* need to validate the command line arguments and put them in the struct return -1 on error */

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-p") == 0) {
			char * end;
			errno = 0;
			long port = strtol(argv[i+1], &end, 10);
			if (errno != 0 || end == argv[i+1] || *end != '\0' || port < 1 || port > 65535) {
				perror("bad port");
				return -1;
			}
			args->port_num = (uint16_t)port;
			if (i + 2 <= argc) {
				i++;
			}
		}
		if (strcmp(argv[i], "-h") == 0) {

			return -2;
		}			
	}
	return 0;
}
