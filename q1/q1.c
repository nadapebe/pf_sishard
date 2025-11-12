// Leia o arquivo README.md ou README.html antes de iniciar este exercício!
// para compilar use:
// gcc q1.c -o q1 -pthread

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

// SÓ PODE USAR A ESTRUTURA ABAIXO, NÃO PODE USAR VARIÁVEIS GLOBAIS
typedef struct {
    sem_t *s1, *s2, *s3, *s4, *s5;
} t_arg;

void *thread1(void *_arg)
{
    t_arg *args = _arg;
    printf("A\n");
    sem_post(args->s1);
    sem_post(args->s1);
    sem_post(args->s1);

 //   sem_wait(args->s1);
  //  sem_wait(args->s2);
    
    printf("B\n");
    sem_post(args->s4);
    sem_post(args->s5);

    sem_wait(args->s5);
    sem_wait(args->s5);
    sem_wait(args->s5);
    
    printf("C\n");

    return NULL;
}

void *thread2(void *_arg)
{
    t_arg *args = _arg;
    printf("D\n");
    sem_post(args->s2);
    sem_post(args->s2);
    sem_post(args->s2);

    sem_wait(args->s1);
    sem_wait(args->s2);

    printf("E\n");
    sem_post(args->s4);
    sem_post(args->s5);
    
    return NULL;
}

void *thread3(void *_arg)
{
    t_arg *args = _arg;
    sem_wait(args->s1);
    sem_wait(args->s2);
    printf("F\n");
    sem_post(args->s4);
    sem_post(args->s5);

    return NULL;
}

void *thread4(void *_arg)
{
    t_arg *args = _arg;

    sem_wait(args->s1);
    sem_wait(args->s2);
  //  sem_wait(args->s4);
    printf("G\n");
    sem_post(args->s4);
    sem_post(args->s5);
    return NULL;
}

int main(int argc, char *argv[])
{

    pthread_t t1, t2, t3, t4;

    sem_t s1, s2, s3, s4, s5;
    sem_init(&s1, 0, 0);
    sem_init(&s2, 0, 0);
    sem_init(&s3, 0, 0);
    sem_init(&s4, 0, 0);
    sem_init(&s5, 0, 0);
    
    t_arg a = {
        .s1 = &s1,
        .s2 = &s2,
        .s3 = &s3,
        .s4 = &s4,
        .s5 = &s5
    };

    pthread_create(&t1, NULL, thread1, &a);
    pthread_create(&t2, NULL, thread2, &a);
    pthread_create(&t3, NULL, thread3, &a);
    pthread_create(&t4, NULL, thread4, &a);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);
    pthread_join(t4, NULL);

    sem_destroy(&s1);
    sem_destroy(&s2);
    sem_destroy(&s3);
    sem_destroy(&s4);
    sem_destroy(&s5);

    return 0;
}
