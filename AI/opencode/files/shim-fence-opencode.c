#define _GNU_SOURCE
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>

#if !defined(FENCEBIN) || !defined(OPENCODEBIN)
#error "You need to define FENCEBIN and OPENCODEBIN!"
#endif

static const char *command[] =
{
    "fence", "-m", "--fence-log-file", NULL, // fence options, element 3
                                             // replaced at runtime
    OPENCODEBIN, NULL                        // opencode options
};

static const char *get_home_dir(void)
{
    const char *home = getenv("HOME");
    if (home && *home)
        return home;

    const struct passwd *pw = getpwuid(getuid());
    if (pw && pw->pw_dir && *pw->pw_dir)
        return pw->pw_dir;

    return NULL;
}

static int ensure_dir(const char *path)
{
    if (mkdir(path, 0755) == 0 || errno == EEXIST)
        return 0;
    return -1;
}

int main(int argc, char **argv)
{
    size_t largc = 0, count = 0, path_len = 0;
    int ret;
    const char *user_home;
    char *logpath;
    char **largv;

    user_home = get_home_dir();
    if (!user_home)
    {
        fprintf(stderr, "unable to determine home directory\n");
        _exit(124);
    }

    path_len = strlen(user_home) + sizeof("/.cache/fence.log");
    logpath = malloc(sizeof(char) * path_len);
    if(!logpath)
        _exit(125);

    ret = snprintf(logpath, path_len, "%s/.cache", user_home);
    if (ret < 0 || (size_t)ret >= path_len)
        _exit(126);
    if (ensure_dir(logpath) != 0)
        _exit(126);

    // add path to fence options
    ret = snprintf(logpath, path_len, "%s/.cache/fence.log", user_home);
    if (ret < 0 || (size_t)ret >= path_len)
        _exit(126);

    command[3] = logpath;

    while (command[largc] != NULL)
        largc++;

    largv = malloc(sizeof(char*) * (largc + argc + 1));
    if (!largv)
        _exit(126);

    for (size_t i = 0; i < largc; i++)
        largv[count++] = (char *)command[i];
    for (int j = 1; j < argc; j++)
        largv[count++] = argv[j];
    largv[count] = NULL;

    execv(FENCEBIN, largv);
    _exit(127);
}
