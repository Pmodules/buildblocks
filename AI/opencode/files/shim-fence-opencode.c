#define _GNU_SOURCE
#include <unistd.h>
#include <stdlib.h>

#if !defined(FENCEBIN) || !defined(OPENCODEBIN)
#error "You need to define FENCEBIN and OPENCODEBIN!"
#endif

static const char *const command[] =
{
    "fence", "-m",     // fence options
    OPENCODEBIN, NULL  // opencode options
};

int main(int argc, char **argv)
{
    size_t largc = 0, c = 0;
    char **largv;

    while (command[largc] != NULL)
        largc++;

    largv = malloc(sizeof(char*) * (largc + argc + 1));
    if (!largv)
        _exit(126);

    for (size_t i = 0; i < largc; i++)
        largv[c++] = (char *)command[i];
    for (int j = 1; j < argc; j++)
        largv[c++] = argv[j];
    largv[c] = NULL;

    execv(FENCEBIN, largv);
    _exit(127);
}
