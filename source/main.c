#include "shell.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>

void free_cmd(char** cmd) {
    for (int i = 0; cmd[i] != NULL; i++) {
        free(cmd[i]);
    }
}

// The main function where the shell's execution begins
int main(void)
{
    // Define an array to hold the command and its arguments
    char *cmd[MAX_ARGS];
    int child_status;
    pid_t pid;
    
    while (true) {
        type_prompt();     // Display the prompt
        read_command(cmd); // Read a command from the user

        if (cmd[0] == NULL) continue;

        // If the command is "exit", break out of the loop to terminate the shell
        if (strcmp(cmd[0], "exit") == 0) {
            free_cmd(cmd);
            break;
        }

        // Formulate the full path of the command to be executed
        char full_path[PATH_MAX];
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != NULL)
        {
            snprintf(full_path, sizeof(full_path), "%s/bin/%s", cwd, cmd[0]);
        }
        else
        {
            printf("Failed to get current working directory.");
            free_cmd(cmd);
            exit(1);
        }

        pid = fork();
        if (pid == 0) {
            execv(full_path, cmd);
            // If execv returns, command execution has failed
            printf("Command %s not found\n", cmd[0]);
            exit(1);
        }
        else if (pid < 0) {
            fprintf(stderr, "Cannot spawn task\n");
        }
        else {
            waitpid(pid, &child_status, WUNTRACED);
            if (WIFEXITED(child_status)) {
                int exit_status = WEXITSTATUS(child_status);
                if (exit_status != 0) {
                    printf("Child process exit with status %d\n", exit_status);
                }
            }
            else {
                printf("Child status terminated abnormally\n");
            }
        }
        free_cmd(cmd);
    }

}