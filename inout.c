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
    int value = 0;
    int sign = 1;
    char digit[2];
    int error = 0;
    int has_digit = 0;
    while((ch = getc(fp)) != EOF && ch != '\n'){
        if(ch == ' '){  
            continue;
        }
        value = 0;
        sign = 1;
        has_digit = 0;

        if(ch == '-'){
            sign = -1;
        } else if(!isdigit((unsigned char)ch)){
            error = 1;
            break;
        }

        
        if(isdigit((unsigned char)ch)){
            digit[0] = ch;
            digit[1] = '\0';
            value = sign * atoi(digit);
            has_digit = 1;
        }
        
        while((ch = getc(fp)) != EOF && ch != '\n' && isdigit((unsigned char)ch)){
            digit[0] = ch;  
            digit[1] = '\0';
            if((sign == 1 && value > (INT_MAX - atoi(digit)) / 10) ||
                (sign == -1 && value < (INT_MIN + atoi(digit)) / 10)){
                error = 1;
                break;          
            }
            value = value*10 + sign * atoi(digit);
            has_digit = 1;
        }   
        if(error){
            break;

        }

        if(ch != ' ' && ch != '\n' && ch != EOF){
            error = 1;
            break;
        }

        if(!has_digit){
            error = 1;
            break;
        }
        if(push(queue, value) != 0){
            error = 1;
            break;
        }
        if(ch == '\n' || ch == EOF){
            break;
        }
        
    }
    if(ch != '\n'){
        SkipLine(fp);
    }

    if(error || SizeQueue(queue) == 0 || ferror(fp)){
        clearQueue(queue);
        return 1;
    }
    return 0;
}

int WriteInFile(FILE* fp, Queue* queue){
    if(fp == NULL){
        return 1;
    }
    int count = SizeQueue(queue);
    int error = 0;
    int err = 0;
    int value;
    for(int i = 0; i < count; i++){
        value = pop(queue, &err);

        if(fprintf(fp, "%d ", value) < 0){
            error = 1;
        }

        if(push(queue, value)){
            return 1;
        };
        
        if(error){
            return error;
        }
    }

    fprintf(fp, "\n");
    return error; 
}
