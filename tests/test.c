#include <stdio.h>
#include <time.h>
#include "queue.h"
#include "sort.h"
#include "inout.h"
#include <stdlib.h>
#define SizeOFCount 7 
int WriteInTime(FILE* data, FILE* time, int count){
    int error = 0;
    Queue queue = {NULL,NULL};

    for(int i =0; i < count;i++){
        int value = rand() - RAND_MAX / 2;
        fprintf(data,"%d ",value);
    }
    rewind(data);

    ReadQueue(data,&queue);
    clock_t start = clock();
    error = SelectionSort(&queue);
    clock_t end = clock();
    ReadQueue(data, &queue);
    if(error){
        return 1;
    }
    double selection_time = (double)(end - start) / CLOCKS_PER_SEC;
    rewind(data);
    ReadQueue(data, &queue);
    start = clock();
    error = QuickSort(&queue);
    end = clock();
    clearQueue(&queue);
    if(error){
        return 1;
    }
    double quick_time = (double)(end - start) / CLOCKS_PER_SEC;
    fprintf(time,"%d,%.8f,%.8f\n",count,selection_time,quick_time);
    return 0;

}
int main(){
    srand((unsigned int)time(NULL));
    int sizes[SizeOFCount] = 
    {
        500 + rand() % 500,
        1000 + rand() % 1000,
        2000 + rand() % 2000,
        4000 + rand() % 3000,
        7000 + rand() % 3000,
        10000 + rand() % 5000,
        15000 + rand() % 5001    
    };
        
    FILE* time = fopen("tests/time.txt","w");
    if(time == NULL){
        return 1;
    }
    printf("Тест запустился\n");
    for(int i =0; i < SizeOFCount;i++){
        FILE* data = fopen("tests/data.txt","w+");
        if(data == NULL){
            fclose(time);
            return 1;
        }
        int error = WriteInTime(data,time,sizes[i]);
        fclose(data);
        if(error){
            fclose(time);
            return 1;
        }

    }
    fclose(time);
    printf("Тест завершился\n");
    return 0;
}
