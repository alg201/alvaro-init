#ifndef LOGGER_H
#define LOGGER_H
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include "../utils.h"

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

const struct dev_tuple CONSOLE_DEV_T = {0x5, 0x1};
const struct dev_tuple KMSG_DEV_T = {0x1, 0xb};
const struct dev_tuple NULL_DEV_T = {0x5, 0x3};

#endif