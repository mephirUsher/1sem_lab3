#include <stdio.h>
#include "queue.h"
#include "sort.h"


void SelectionSort(Queue* queue){
    int count = SizeQueue(queue);
    Elem* min_elem = NULL;
    Elem* p = NULL;
    for(int n = count; n > 0; n--){
        min_elem = PopElem(queue);

        for(int i = n - 1; i > 0; i--){
            p = PopElem(queue);
            if(p->inf < min_elem->inf){
                PushElem(queue, min_elem);
                min_elem = p;
                continue;
            }
            PushElem(queue,p);
        }
        for(int i = count - n; i > 0; i--){
            p = PopElem(queue);
            PushElem(queue, p);     
        }
        PushElem(queue, min_elem);
        
    }
    
}