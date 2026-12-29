#include <stdio.h>
#include <time.h>
#include "../queue.h"
#include "../sort.h"
#include "../inout.h"
#include <stdlib.h>
#define SizeOFCount 13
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
    5, 8, 12,
    20, 25, 30, 35, 40,
    50, 60, 70, 85, 100    
    };
    FILE* data = NULL;
    FILE* time = fopen("tests/time.txt","w");
    if(time == NULL){
        return 1;
    }
    printf("Тест запустился\n");
    for(int j = 0; j < 50; j++){
        for(int i = 0; i < SizeOFCount;i++){
            data = fopen("tests/data.txt","w+");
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
    }

    fclose(time);
    printf("Тест завершился\n");
    return 0;
}
