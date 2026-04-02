#include "commande.h"

void commande_pipe(char *cmd, char *pipe_char){
    *pipe_char = '\0';
    char *cmd1 = cmd;
    char *cmd2 = pipe_char + 1;
    int tube[2];
    if(pipe(tube) == -1){
        perror("pipe");
        exit(EXIT_FAILURE);
    }
    pid_t pid1 = fork();
    if(pid1 == 0){
        close(tube[0]);
        if(dup2(tube[1], STDOUT_FILENO) == -1){
            perror("dup2");
            exit(EXIT_FAILURE);
        }
        close(tube[1]);
        commande_exec(cmd1);
    }else if(pid1 < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    pid_t pid2 = fork();
    if(pid2 == 0){
        close(tube[1]);
        if(dup2(tube[0], STDIN_FILENO) == -1){
            perror("dup2");
            exit(EXIT_FAILURE);
        };
        close(tube[0]);
        commande_exec(cmd2);
    }else if(pid2 < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    close(tube[0]);
    close(tube[1]);

    int status;
    if (waitpid(pid1, &status, 0) != -1) {
        if (WIFSIGNALED(status))
            printf("cmd1 terminé par signal %d\n", WTERMSIG(status));
        else
            printf("cmd1 code : %d\n", WEXITSTATUS(status));
    }

    if (waitpid(pid2, &status, 0) != -1) {
        if (WIFSIGNALED(status))
            printf("cmd2 terminé par signal %d\n", WTERMSIG(status));
        else
            printf("cmd2 code : %d\n", WEXITSTATUS(status));
    }
}
void commande_exec(char *cmd){
    char *args[528];
    int i = 0;
    char *liberation[528];
    int c = 0;
    //Récupération de commande et option
    char *token = strtok(cmd, " ");
    while(token != NULL && i < 528){
        args[i++] = token;
        if(args[i-1][0] == '$'){
            char *chaine = args[i-1] + 1;               //toute les chaines après $
            char *slash = strchr(chaine, '/');          //chaine après le premier /
            char temp[256];
            if(slash != NULL){
                int len = slash - chaine;               
                strncpy(temp, chaine, len);             //copie le nombre de caractère nécéssaire
                temp[len] = '\0';
            }else{
                strcpy(temp, chaine);
            }
                        
            char *env = getenv(temp);
            if(env != NULL){
                if(slash != NULL){
                    size_t len = strlen(env) + strlen(slash) + 1;
                    char *finalChaine = malloc(len);
                    if(finalChaine == NULL){
                        perror("malloc");
                        exit(EXIT_FAILURE);
                    }
                    snprintf(finalChaine, len,"%s%s", env, slash);
                    args[i-1] = finalChaine;
                    liberation[c++] = finalChaine;
                    }else{
                        args[i-1] = env;
                    }
            }
        }
        token = strtok(NULL, " ");
    }        
    args[i] = NULL;
    //exécuter la commande
    execvp(args[0], args);
    perror("commande introuvable");
    for(int j = 0; j < c; j++){
        free(liberation[j]);
    }
    exit(EXIT_FAILURE);
}

void commande(char *cmd){
    //processus
    pid_t pid = fork();
    if(pid == 0){
        signal(SIGINT, SIG_DFL);
        commande_exec(cmd);
    }else if(pid > 0){
        int status;
        pid_t w;
            
        while ((w = waitpid(pid, &status, 0)) == -1) {
            if (errno != EINTR) {
                perror("waitpid");
                return;
            }
        }
    
        if (WIFSIGNALED(status)) {
            printf("Terminé par signal %d\n", WTERMSIG(status));
        }
        else if (WIFEXITED(status)) {
            printf("code : %d\n", WEXITSTATUS(status));
        }
    }else{
        perror("Erreur fork()");
    }
}
