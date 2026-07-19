#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 
#include <sys/wait.h>
#include <fcntl.h>
#include <ctype.h>

char *trim(char *str){
    char *end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return str;
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return str;
}

    int exec(char **args){
    if(args[0] == NULL){
        return 1;
    }
    if(strcmp(args[0], "cd") == 0 || strcmp(args[0], "cd..") == 0){
        char *path = (strcmp(args[0], "cd..") == 0) ? ".." : args[1];
        if(path == NULL){
            printf("Uso esperado: cd <diretorio>\n");
        }else{
            if(chdir(path) != 0){
                perror("Erro no cd");
            }
        }
        return 1;
    }
    if(strcmp(args[0], "fg") == 0){
        if(args[1] == NULL){
            printf("Uso esperado: fg <PID>\n");
        } else {
            pid_t pid = atoi(args[1]);
            if(waitpid(pid, NULL, 0) == -1){
                perror("Erro no fg");
            }
        }
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[]){
    FILE *entrada = stdin;
    char linha[100];
    int modo_batch = 0;

    if(argc == 2){
        entrada = fopen(argv[1], "r");
        if(entrada == NULL){
            perror("Erro ao abrir arquivo batch");
            exit(1);
        }
        modo_batch = 1;
    }else if (argc > 2){
        printf("Uso: %s [batchFile]\n", argv[0]);
        exit(1);
    }
    while(1){
        if(!modo_batch){
            printf("gpl2> ");
        }
        if(fgets(linha, sizeof(linha), entrada) == NULL){
            break;
        }
        char *linha_limpa = trim(linha);
        if(modo_batch){
            printf("%s", linha_limpa);
        }
        if(strcmp(linha_limpa, "exit") == 0){
            break;
        }
        if(strcmp(linha_limpa, "style sequential") == 0){
            while(1){
                int background = 0; 
                while (waitpid(-1, NULL, WNOHANG) > 0);
                if(!modo_batch){
                    printf("gpl2 seq> ");
                }
                if(fgets(linha, sizeof(linha), entrada) == NULL){
                    break;
                }
                char *l_seq = trim(linha);
                if(strcmp(linha, "exit") == 0){
                    break;
                }
                char *comandos[50];
                int cont = 0;
                char *ptr = strtok(l_seq, ";");
                while(ptr != NULL){
                    comandos[cont++] = trim(ptr);
                    ptr = strtok(NULL, ";");
                }
                for(int i = 0; i < cont; i++){
                    if(strstr(comandos[i], "|") != NULL){
                        char *cmd_esq_str = trim(strtok(comandos[i], "|"));
                        char *cmd_dir_str = trim(strtok(NULL, "|"));
                        int fd[2];
                        pipe(fd);
                        if(fork() == 0){
                            dup2(fd[1], STDOUT_FILENO);
                            close(fd[0]); 
                            close(fd[1]);
                            char *args_e[50]; 
                            int cont = 0;
                            char *te = strtok(cmd_esq_str, " ");
                            while(te){
                                args_e[cont++] = te; 
                                te = strtok(NULL, " ");
                            }
                            args_e[cont] = NULL;
                            execvp(args_e[0], args_e);
                            exit(1);
                        }
                        if(fork() == 0){
                            dup2(fd[0], STDIN_FILENO);
                            close(fd[0]); 
                            close(fd[1]);
                            char *args_d[50]; int cd = 0;
                            char *td = strtok(cmd_dir_str, " ");
                            while(td){
                                args_d[cd++] = td; 
                                td = strtok(NULL, " ");
                            }
                            args_d[cd] = NULL;
                            execvp(args_d[0], args_d);
                            exit(1);
                        }
                        close(fd[0]); 
                        close(fd[1]);
                        wait(NULL); 
                        wait(NULL);
                        continue;
                    }
                    char *input[50];
                    int arg_count = 0;
                    char *arq_out = NULL, *arq_in = NULL;
                    int anexa = (strstr(comandos[i], ">>") != NULL);
                    char *token = strtok(comandos[i], " ");
                    while(token != NULL){
                        if (strcmp(token, ">") == 0 || strcmp(token, ">>") == 0) {
                            token = strtok(NULL, " ");
                            if(token){
                                arq_out = trim(token);
                            }
                        }else if(strcmp(token, "<") == 0){
                            token = strtok(NULL, " ");
                            if (token) arq_in = trim(token);
                        }else{
                            input[arg_count++] = token;
                        }
                        token = strtok(NULL, " ");
                    }
                    input[arg_count] = NULL;

                    if(input[0] == NULL){
                        continue;
                    }
                    if(exec(input)){
                        continue;
                    }
                    if (arg_count > 0 && strcmp(input[arg_count - 1], "&") == 0) {
                        background = 1;
                        input[arg_count - 1] = NULL;
                    }
                    pid_t pid = fork();
                    if(pid == 0){
                        if(arq_out){
                            int flags = O_WRONLY | O_CREAT | (anexa ? O_APPEND : O_TRUNC);
                            int fd = open(arq_out, flags, 0644);
                    
                            if (fd >= 0) {
                                dup2(fd, STDOUT_FILENO);
                                close(fd);
                            }else{
                                perror("Erro ao abrir arquivo");
                                exit(1);
                            }
                        }
                        if(arq_in){
                            int fd = open(arq_in, O_RDONLY);
                            if(fd >= 0) {
                                dup2(fd, STDIN_FILENO); 
                                close(fd);
                            }
                        }
                        execvp(input[0], input);
                        printf("Comando não existe: %s\n", input[0]);
                        exit(1);
                    }else if (pid > 0){
                        if (background) {
                            printf("[1] %d\n", pid);
                        } else {
                            waitpid(pid, NULL, 0);
                        }
                    }
                }
            }
        }
        if(strcmp(linha_limpa, "style parallel") == 0){
            while(1){
                while (waitpid(-1, NULL, WNOHANG) > 0);
                if(!modo_batch){
                    printf("gpl2 par> ");
                }
                if(fgets(linha, sizeof(linha), entrada) == NULL){
                    break;
                }
                char *l_par = trim(linha);
                if(strcmp(l_par, "exit") == 0){
                    break;
                }

                char *comandos[50];
                int cont_cmd = 0;
                char *espaco = strtok(l_par, ";");
                while(espaco != NULL){
                    comandos[cont_cmd++] = trim(espaco);
                    espaco = strtok(NULL, ";");
                }
                int filhos = 0;
                for(int i = 0; i < cont_cmd; i++){
                    if(strstr(comandos[i], "|") != NULL){
                        char *cmd_esq = trim(strtok(comandos[i], "|"));
                        char *cmd_dir = trim(strtok(NULL, "|"));
                        int fd[2]; 
                        pipe(fd);
                        if(fork() == 0){
                            dup2(fd[1], STDOUT_FILENO);
                            close(fd[0]); 
                            close(fd[1]);
                            char *args_e[50]; 
                            int ce = 0;
                            char *te = strtok(cmd_esq, " ");    
                            while(te){
                                args_e[ce++] = te; 
                                te = strtok(NULL, " "); 
                            }
                            args_e[ce] = NULL; 
                            execvp(args_e[0], args_e); 
                            exit(1);
                        }
                        if(fork() == 0){
                            dup2(fd[0], STDIN_FILENO);
                            close(fd[0]); 
                            close(fd[1]);
                            char *args_d[50]; int cd = 0;
                            char *td = strtok(cmd_dir, " ");
                            while(td){ 
                                args_d[cd++] = td; 
                                td = strtok(NULL, " "); 
                            }
                            args_d[cd] = NULL;
                            execvp(args_d[0], args_d); 
                            exit(1);
                        }
                        close(fd[0]); close(fd[1]);
                        filhos += 2; continue;
                    }
                    char *input[50]; int arg_count = 0, background = 0;
                    char *arquivo_saida = NULL, *arquivo_entrada = NULL;
                    int anexa = (strstr(comandos[i], ">>") != NULL);
                    char *t = strtok(comandos[i], " ");
                    while(t != NULL){
                        if(strcmp(t, ">") == 0 || strcmp(t, ">>") == 0){
                            t = strtok(NULL, " ");
                            if(t){
                                arquivo_saida = t;
                            }
                        }else if(strcmp(t, "<") == 0){
                            t = strtok(NULL, " ");
                            if(t){
                                arquivo_entrada = t;
                            }
                        }else{ input[arg_count++] = t; }
                        t = strtok(NULL, " ");
                    }
                    input[arg_count] = NULL;
                    if(input[0] == NULL){
                        continue;
                    }
                    if(exec(input)){
                        continue;
                    } 
                    if (arg_count > 0 && strcmp(input[arg_count - 1], "&") == 0) {
                        background = 1; input[arg_count - 1] = NULL;
                    }
                    if (!background){
                        filhos++;
                    }
                    pid_t pid = fork();
                    if(pid == 0){
                        if(arquivo_saida){
                            int fd = open(trim(arquivo_saida), O_WRONLY|O_CREAT|(anexa?O_APPEND:O_TRUNC), 0644);
                            if(fd >= 0) {
                                dup2(fd, STDOUT_FILENO); close(fd); 
                            }
                        }
                        if(arquivo_entrada){
                            int fd = open(trim(arquivo_entrada), O_RDONLY);
                            if(fd >= 0) {
                                 dup2(fd, STDIN_FILENO); close(fd); 
                                }
                        }
                        execvp(input[0], input); exit(1);
                    }else if (pid > 0 && background){
                        printf("[1] %d\n", pid);
                    }
                }
                for(int i = 0; i < filhos; i++){
                    wait(NULL);
                }
            }
        }
    }
    if(modo_batch){
        fclose(entrada);
    }
    return 0;
}