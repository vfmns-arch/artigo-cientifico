#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define NUM_THREADS 5

FILE *fptr;
int count = 0;
int threads1[NUM_THREADS];
int threads2[NUM_THREADS];

void *task(void *arg){
    int id = *(int*)arg;

    while(count < 100){
        int clear = 0;
        threads1[id] = 1;
        while(!clear){
            int flag = 1;
            while(flag){
                flag = 0;
                for(int i = id + 1; i < NUM_THREADS; i++){
                    if(threads1[i]){
                        flag = 1;
                        break;
                    }
                }
            }
            flag = 1;
            threads2[id] = 1;
            while(flag){
                flag = 0;
                for(int i = 0; i < id; i++){
                    if(threads2[i]){
                        flag = 1;
                        break;
                    }
                }
            }
            clear = 1;
            for(int i = id + 1; i < NUM_THREADS; i++){
                if(threads2[i]){
                    clear = 0;
                    threads2[id] = 0;
                    break;
                }
            }
        }
        if(count < 100){
            for(int i = 0; i < NUM_THREADS; i++){
                printf("%d ", threads1[i]);
            }
            printf("\n");
            for(int i = 0; i < NUM_THREADS; i++){
                printf("%d ", threads2[i]);
            }
            printf("\n");
            printf("Thread %d incremented count to %d\n", id, ++count);
            threads2[id] = 0;
            threads1[id] = 0;
        } else {
            printf("Thread %d did not increment count because it is already %d\n", id, count);
            threads2[id] = 0;
            threads1[id] = 0;
            return NULL;
        }
    }
    return NULL;
}

int main(){
    int args[NUM_THREADS];

    pthread_t threads[NUM_THREADS];
    for(int i = 0; i < NUM_THREADS; i++){
        args[i] = i;
        threads1[i] = 0;
        threads2[i] = 0;
    }

    for(int i = 0; i < NUM_THREADS; i++){
        pthread_create(&threads[i], NULL, task, &args[i]);
    }
    for(int i = 0; i < NUM_THREADS; i++){
        pthread_join(threads[i], NULL);
    }


    return 0;
}