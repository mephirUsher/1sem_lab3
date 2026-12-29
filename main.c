    #include <stdio.h>
    #include <string.h>
    #include "queue.h"
    #include "sort.h"
    #include "inout.h"
    int main(int argc, char *argv[]){
        FILE* fp = NULL;
        Queue queue;
        queue.BegQ = NULL;
        queue.EndQ = NULL;
        char ch;
        char repeat = '1';
        int error;
        if(argc >= 3 && (strcmp(argv[1],"--file") == 0)){
            fp = fopen(argv[2], "r");
            if(fp == NULL){
                printf("Ошибка: не удалось обработать данные\n");
                return 1;
            }
            error = ShowFile(fp);

            if(fclose(fp) != 0){
                printf("Ошибка: не удалось закрыть файл\n");
                return 1;
            }
            return error;

        }
        if(argc != 1){
            return 0;
        }
        while(repeat == '1'){
            printf("Введите последовательность чисел через пробел:\n");

            error = ReadQueue(stdin, &queue);

            if(feof(stdin)){
                clearQueue(&queue);
                return 0;
            }

            if(error){
                printf("Ошибка: некорректный ввод последовательности\n");
            } else {
                ch = ' ';
                printf("Выберите метод сортировки:\n");
                printf("1 - Сортировка прямым выбором\n");
                printf("2 - Быстрая сортировка\n");
                while(ch != '1' && ch != '2'){

                    if(scanf(" %c", &ch) == EOF){
                        clearQueue(&queue);
                        return 0;
                    }

                    SkipLine(stdin);
                    if(ch != '1' && ch != '2'){
                        printf("Ошибка: повторите ввод: ");
                    }

                }
                fp = fopen("result.txt","w");

                if(fp == NULL){
                    printf("Ошибка: не удалось открыть файл\n");
                    clearQueue(&queue);
                    return 1;
                }

                error = WriteInFile(fp, &queue);
                if(!error){
                    if(ch == '1'){
                        error = SelectionSort(&queue);
                    } else {
                        error = QuickSort(&queue);
                    }
                    if(error){
                        printf("Ошибка: не удалось отсортировать очередь\n");
                        fclose(fp);
                        clearQueue(&queue);
                        return 1;
                    }
                    error = WriteInFile(fp, &queue); 
                }
                if(fclose(fp) != 0){
                    printf("Ошибка: не удалось закрыть файл\n");
                    clearQueue(&queue);
                    return 1;
                }
                if(error){
                    printf("Ошибка: не удалось записать в файл\n");
                    clearQueue(&queue);
                    return 1;
                }
                printf("Данные успешно записаны в файл result.txt\n");
                clearQueue(&queue);

            }
            repeat = ' ';
            while(repeat != '1' && repeat != '0'){
                printf("Повторить программу?\n");
                printf("1 - да\n");
                printf("0 - нет\n");

                if(scanf(" %c", &repeat) == EOF){
                    return 0;
                }

                SkipLine(stdin);

                if(repeat != '1' && repeat != '0'){
                    printf("Ошибка: повторите ввод\n");
                }
            }
            
            
        }
    }