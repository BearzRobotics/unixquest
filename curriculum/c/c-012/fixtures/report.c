#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    /* TODO 1: if argc is not 2, print "usage: report FILE" to stderr and return 2. */

    /* TODO 2: open argv[1] for reading with fopen. If it fails, print
       "report: cannot open NAME" to stderr (NAME is argv[1]) and return 1. */

    /* TODO 3: read the file one line at a time with fgets. For each line use
       sscanf(line, "%31s %d", name, &score). If it does not return 2 the line is
       not a score (a comment, a blank): skip it. Otherwise count it, add the score
       to a total, and remember the name and score of the highest one. */

    /* TODO 4: close the file, then print these four lines to standard output:
         count=4
         total=307
         best=alice 90
         average=76          (the total divided by the count, whole numbers) */

    /* TODO 5: create the file best.txt with fopen(..., "w") and write just the
       best name and a newline into it with fprintf. Close it. Return 0. */
    (void)argc;
    (void)argv;
    return 0;
}
