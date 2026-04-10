#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct Node {
    int val;
    struct Node* next;
};

struct Queue {
    struct Node* head;
    struct Node* tail;
    int size;
};

void enqueue(struct Queue* q, int input) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->val = input;
    node->next = NULL;

    if (q->size == 0) {
        q->head = node;
        q->tail = q->head;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
}

void dequeue(struct Queue* q) {

}

void tests() {

}

int main(int argc, char* argv[]) {
    //tests()
    printf("The is/are %d arguments passed\n", argc);
}