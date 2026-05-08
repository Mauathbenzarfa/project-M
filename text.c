#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node* suiv;
};

struct Queue {
    struct Node* head;
    struct Node* tail;
};

struct StackNode {
    int val;
    struct StackNode* next;
};

void enqueue(struct Queue* q, int value) {
    struct Node* nv = (struct Node*)malloc(sizeof(struct Node));
    nv->val = value;
    nv->suiv = NULL;
    
    if (q->tail == NULL) {
        q->head = q->tail = nv;
    } else {
        q->tail->suiv = nv;
        q->tail = nv;
    }
}

int dequeue(struct Queue* q) {
    if (q->head == NULL) {
        return -1;
    }
    
    struct Node* temp = q->head;
    int value = temp->val;
    q->head = q->head->suiv;
    
    if (q->head == NULL) {
        q->tail = NULL;
    }
    
    free(temp);
    return value;
}

void push(struct StackNode** top, int value) {
    struct StackNode* nv = (struct StackNode*)malloc(sizeof(struct StackNode));
    nv->val = value;
    nv->next = *top;
    *top = nv;
}

int pop(struct StackNode** top) {
    if (*top == NULL) return -1;
    
    struct StackNode* temp = *top;
    int value = temp->val;
    *top = (*top)->next;
    free(temp);
    return value;
}

void reverseQueue(struct Queue* q) {
    struct StackNode* stack = NULL;
    
    while (q->head != NULL) {
        push(&stack, dequeue(q));
    }
    
    while (stack != NULL) {
        enqueue(q, pop(&stack));
    }
}

void displayQueue(struct Queue q) {
    struct Node* cr = q.head;
    while (cr != NULL) {
        printf("[%d] ", cr->val);
        cr = cr->suiv;
    }
    printf("\n");
}

int main() {
    struct Queue myQueue = {NULL, NULL};

    enqueue(&myQueue, 10);
    enqueue(&myQueue, 20);
    enqueue(&myQueue, 30);
    enqueue(&myQueue, 40);
    displayQueue(myQueue);

    dequeue(&myQueue);
    displayQueue(myQueue);

    reverseQueue(&myQueue);
    displayQueue(myQueue);

    return 0;
}