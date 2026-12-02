#ifndef LOGGER_H
#define LOGGER_H
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

enum e_fds{
    CONSOLE,
    KMSG,
    NULL_FD,

    NO_FD = -1
};

enum e_fds_errors{
    NO_ERROR = 0,
    CONSOLE_COULD_NOT_BE_OPEN = 1 << 0,
    KMSG_COULD_NOT_BE_OPEN = 1 << 1,
    NULL_IS_NOT_NULL = 1 << 2
};

enum e_fds_errors open_fds();

#endif