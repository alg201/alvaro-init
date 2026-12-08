#include "logger.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/types.h>
#define NOT_INITIALICED -1

static int __fds[3] = {NOT_INITIALICED, NOT_INITIALICED, NOT_INITIALICED};
static enum e_fds_errors __status = NO_ERROR;

/**
    Function that tries to open the file descriptors to diferent
    devices. This function returns a bit-wise or
    of the the errors that ocurred during opening the FD.
    Returns NO_ERROR in case of no errors happened.
    Returns CONSOLE_COULD_NOT_BE_OPEN if /dev/console device
    cannot be oppened. 
    Returns KMSG_COULD_NOT_BE_OPEN if /dev/kmsg device
    cannot be oppened. 
    Returns NULL_IS_NOT_NULL if /dev/null device
    cannot be oppened. 
*/
enum e_fds_errors open_fds(){
    __fds[CONSOLE] = open("/dev/console", O_WRONLY);
    if(__fds[CONSOLE] == -1){
        __status |= CONSOLE_COULD_NOT_BE_OPEN;
    }

    __fds[KMSG] = open("/dev/kmsg", O_WRONLY);
    if(__fds[KMSG] == -1){
        __status |= KMSG_COULD_NOT_BE_OPEN;
    }

    __fds[NULL_FD] = open("/dev/null", O_WRONLY);
    if(__fds[NULL_FD] == -1){
        __status |= NULL_IS_NOT_NULL;
    }

    return __status;
}

/**
    Returns which file descriptor should be use when logging a message.
    This can return NO_FD in case no file descriptor could be used. 
*/
static enum e_fds __fallback_schedule(){
    if(__status & CONSOLE_COULD_NOT_BE_OPEN){
        struct stat st;
        int fd = open("/dev/kmsg", O_WRONLY);
        int ret_val = fstat(fd, &st);
        if(fd != -1 && ret_val != -1 && 
            major(st.st_dev) == CONSOLE_DEV_T.major && 
            minor(st.st_dev) == CONSOLE_DEV_T.minor){
            __status ^= CONSOLE_COULD_NOT_BE_OPEN;
            return CONSOLE;
        }
    } else {
        return CONSOLE;
    }
    
    if(__status & KMSG_COULD_NOT_BE_OPEN){
        struct stat st;
        int fd = open("/dev/kmsg", O_WRONLY);
        int ret_val = fstat(fd, &st);
        if(fd != -1 && ret_val != -1 &&
             major(st.st_dev) == KMSG_DEV_T.major &&
             minor(st.st_dev) == KMSG_DEV_T.minor){
            __status ^= KMSG_COULD_NOT_BE_OPEN;
            return KMSG;
        }
    } else {
        return KMSG;
    }

    return NO_FD;
}

/**
    Tries to log the data to the file decriptor on fds[fd_id].
    Returns if the file descriptor could be or couldn't be used using
    the e_fds_errors.
*/
enum e_fds_errors log_message_to(const char* data, const enum e_fds fd_id){
    //try to send the message to the the fd_id described
    return NO_ERROR;
}

enum e_fds_errors log_message(const char* data){
    if(__fds[CONSOLE] == NOT_INITIALICED){
        open_fds();
    }
    enum e_fds fd_id = __fallback_schedule();
    if(fd_id == NO_FD){
        return __status; //as it failed to assign one FD
    }
    return log_message_to(data, fd_id);
}

