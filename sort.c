#include "queue.h"
#include "sort.h"


int SelectionSort(Queue* queue){
    int count = SizeQueue(queue);
    int min_inf;
    int current_inf;
    int error = 0;
    for(int n = count; n > 0; n--){
        min_inf = pop(queue, &error);

        for(int i = n - 1; i > 0; i--){
            current_inf = pop(queue, &error);

            if(current_inf < min_inf){
                if(push(queue, min_inf)){
                    return 1;
                };
                min_inf = current_inf;
                continue;
            }
            if(push(queue,current_inf)){
                return 1;
            };
        }
        for(int i = count - n; i > 0; i--){
            current_inf = pop(queue, &error);
            if(push(queue, current_inf)){
                return 1;
            };     
        }
        if(push(queue, min_inf)){
            return 1;
        }
        
    }
    
    return 0;
}