#ifndef CMD_H
#define CMD_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <unistd.h>

//PROTOTYPE
void commande(char *cmd);
void commande_pipe(char *cmd, char *pipe_char);
void commande_exec(char *cmd);

#endif