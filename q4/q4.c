// Leia o arquivo README.md ou README.html antes de iniciar este exercício!
// para compilar use
// gcc  q4.c -g -o q4
// ./q4 caso1.txt caso2.txt
// valgrind --leak-check=yes ./q4 caso1.txt caso2.txt

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_LINHA 100

sem_t sem_limit;

typedef struct
{
    char *palavra;
    int res;
} t_arg;

int classifier(char *palavra)
{
    int sleep_time = rand() % 1 + 4;

    sleep(sleep_time);

    int soma = 157;

    for (int i = 0; palavra[i] != '\0'; i++)
    {
        soma += palavra[i];
    }

    int res = (soma % 3);

    return res;
}

void *classifier_thread(void *_arg)
{
    t_arg *arg = _arg;

    arg->res = classifier(arg->palavra);

    sem_post(&sem_limit);

    return NULL;
}

char *le_palavra(int fd) {
     char *buffer = malloc(MAX_LINHA);
    if (buffer == NULL) return NULL;

    int i = 0;
    char c;

    while (read(fd, &c, 1) == 1) {
        if (c == '\n') {
            break;
        }
        buffer[i++] = c;
        if (i >= MAX_LINHA - 1) {
            break;
        }
    }

    if (i == 0) {
        free(buffer);
        return NULL;
    }

    buffer[i] = '\0';
    return buffer;
}
int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Use:\n./q4 arquivo1.txt arquivo2.txt\n");
        return EXIT_FAILURE;
    }

    // Escreva a partir daqui o trecho de codigo que abre os dois arquivos de entrada
    // e cria o arquivo de saida ...
    
    int n_threads = atoi(argv[1]);
    char *file_name = argv[2];

    int fd1 = open(file_name, O_RDONLY);

    if (fd1 == -1)
    {
        fprintf(stderr, "Falha ao abrir o arquivo!\n");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL));

    sem_init(&sem_limit, 0, n_threads);

    int threads_limit = 2;
    pthread_t *tids = malloc(sizeof(pthread_t) * threads_limit);
    t_arg **args = malloc(sizeof(t_arg *) * threads_limit);

    int threads_created = 0;

    for (int i = 0;; i++)
    {
        char *palavra = le_palavra(fd1);

        if (palavra == NULL)
        {
            break;
        }

        t_arg *arg = malloc(sizeof(t_arg));
        arg->palavra = palavra;

        if (threads_limit == threads_created)
        {
            threads_limit *= 2;
            tids = realloc(tids, sizeof(pthread_t) * threads_limit);
            args = realloc(args, sizeof(t_arg *) * threads_limit);
        }

        args[i] = arg;

        sem_wait(&sem_limit);

        pthread_create(&tids[i], NULL, classifier_thread, arg);
        printf("CRIOU THREAD %02d PARA PROCESSAR A PALAVRA %s\n", i, arg->palavra);

        threads_created++;
    }

    int classe0 = 0, classe1 = 0, classe2 = 0;

    for (int i = 0; i < threads_created; i++) {
        pthread_join(tids[i], NULL);
        printf("THREAD %02d TERMINOU COM O RESULTADO %d\n", i, args[i]->res);

        if (args[i]->res == 0) classe0++;
        else if (args[i]->res == 1) classe1++;
        else if (args[i]->res == 2) classe2++;

        free(args[i]->palavra);
        free(args[i]);
    }

    printf("RESULTADO:\n");
    printf("TOTAL CLASSE 0: %d\n", classe0);
    printf("TOTAL CLASSE 1: %d\n", classe1);
    printf("TOTAL CLASSE 2: %d\n", classe2);

    free(tids);
    free(args);
    close(fd1);

    sem_destroy(&sem_limit);

    return 0;
}