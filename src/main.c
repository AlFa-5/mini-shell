#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "commande.h"

//fonction spécifique après signal
volatile sig_atomic_t interrupted = 0;
void handler_sigint(int sig){
    interrupted = 1;
    write(STDOUT_FILENO, "\n", 1);
}

int main(int argc, char *argv[]){
    printf("(Utiliser l' option -h pour voir de l' aide)\n");
    char *list_options = "p:h";
    int opt;
    int check = 0;
    char *nom;
    opterr = 0;
    while((opt = getopt(argc,argv, list_options)) != -1){
        switch(opt){
            case 'p' :
                if(optarg == NULL){
                    printf("Usage option -p : arg [NOM]");
                    break;
                }else{
                    check = 1;
                    nom = optarg;
                }
                continue;
            case 'h' : 
                printf("Usage : [%s] [option] [argument](optionnel)\n", argv[0]);
                printf("-p : modifier le nom du prompt\n");
                printf("-h : afficher l'aide\n");
                printf("sans option : accès directe au prompt\n");
                return 0;
            case '?' : 
                fprintf(stderr, "Usage : %s [-p] [argument]\n", argv[0]);
                exit(EXIT_FAILURE);
        }
    }
    //Demander quelque commande à l'utilisateur
    struct sigaction action;
    action.sa_handler = handler_sigint;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    sigaction(SIGINT, &action, NULL);
    char *cmd = NULL;
    size_t l = 0;
    printf("Tapez votre commande ('exit' pour quitter)\n");
    while(1){
        if(check){
            printf("%s:%s$>", nom, getenv("PWD"));
        }else{
            printf("alex:%s$>", getenv("PWD"));
        }
        fflush(stdout);
        ssize_t lu = getline(&cmd, &l, stdin);
        if (lu == -1) {
            if(feof(stdin)){
                printf("\n");
                break;
            }
            if (errno == EINTR) {
                clearerr(stdin);
                continue;
            }
            break;
        }else{
            //supprimer le \n
            cmd[strcspn(cmd, "\n")] = '\0';
        }
        
        //exit
        if(strcmp(cmd, "exit") == 0){
            break;
        }

        if(strcmp(cmd, "") == 0){
            continue;
        }
        char *pipe_char = strchr(cmd, '|');
        //commande avec pipe
        if(pipe_char != NULL){
            commande_pipe(cmd, pipe_char);
        }else{
            //simple commande
            commande(cmd);
        }
    }
    free(cmd);
    return 0;
}
