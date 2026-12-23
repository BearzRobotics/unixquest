int total = 0;                /* visible to other files */
static int calls = 0;         /* private to this file */

static int step(void)         /* private helper */
{
    calls++;
    return 1;
}

void bump(void)
{
    total += step();
}

void reset(void)
{
    total = 0;
}
