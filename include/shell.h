#ifndef SHELL_H
#define SHELL_H

#include <string>

enum CommandResult {
    SUCCESS,
    ERROR,
    INVALID_ARGUMENTS,
    NOT_CONNECTED,
    COMMAND_NOT_FOUND
};

typedef CommandResult(*Command)(void);

typedef struct {
    const char *name;
    Command command;
} ShellCommand;

CommandResult execute(std::string input);

#endif