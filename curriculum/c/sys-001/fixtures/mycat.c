#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    /* TODO 1: if argc is not 2, write "usage: mycat FILE\n" to file descriptor 2
       and return 2. */

    /* TODO 2: open argv[1] for reading with open(path, O_RDONLY). If it fails
       (returns -1), write "mycat: cannot open NAME\n" to file descriptor 2
       (NAME is argv[1]) and return 1. */

    /* TODO 3: read the file in pieces of up to 4096 bytes with read(), and
       write each piece to file descriptor 1 with write(), until read()
       returns 0. */

    /* TODO 4: close the file and return 0. */
    (void)argc;
    (void)argv;
    return 0;
}
