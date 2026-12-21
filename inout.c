#include "queue.h"
#include <stdio.h>
#include "inout.h"
#include <ctype.h>
#include <stdlib.h>
#include <limits.h>
void SkipLine(FILE* fp){
    int ch = ' ';
    while((ch = getc(fp)) != EOF && ch != '\n'){}
}

int ShowFile(FILE* fp){
    int ch = getc(fp);

    if(ch == EOF){
        printf("Ошибка: файл пустой\n");
        return 1;
    }
    while(ch != EOF){
        putc(ch, stdout);
        ch = getc(fp);
    } 
    return 0;
}

int ReadQueue(FILE* fp, Queue* queue){
    int ch = ' ';
    char number[12];
    int error = 0;
    char* end;
    long long value;
    int has_number = 0;
    int length;
    while((ch = getc(fp)) != EOF && ch != '\n'){
        if(ch == ' '){  
            continue;
        }

        length = 0;

        if(ch != '-' && !isdigit(ch)){
            error = 1;
            break;
        }

        
        while(ch != EOF && ch != '\n' && ch != ' '){
            if(length >= 11){
                error = 1;
                break;
            }

            number[length] = ch;
            length++;
            ch = getc(fp); 
        }   
        if(error){
            break;
        }

        number[length] = '\0';
        value = strtoll(number,&end,10);
        if(value < INT_MIN || value > INT_MAX || end != &number[length]){
            error = 1;
            break;
        }
        if(push(queue,(int)value)){
            error = 1;
            break;
        }
        has_number = 1;
        if(ch == '\n' || ch == EOF){
            break;
        }
    }
    if(ch != '\n' && ch != EOF){
        SkipLine(fp);
    }
    if(error || !has_number){
        clearQueue(queue);
        return 1;
    }
    return 0;
}

int WriteInFile(FILE* fp, Queue* queue){
    if(fp == NULL){
        return 1;
    }
    Queue temp = {NULL,NULL};
    int error = 0;
    int error_pop = 0;
    int value;
    while(1){
        value = pop(queue, &error_pop);
        if(error_pop){
            break;
        }

        if(!error && fprintf(fp, "%d ", value) < 0){
            error = 1;
        }

        if(push(&temp, value)){
            clearQueue(&temp);
            return 1;
        };

    }
    if(MergeQueue(&temp, queue)){
        clearQueue(&temp);
        return 1;
    }
    fprintf(fp, "\n");
    return error; 
}
