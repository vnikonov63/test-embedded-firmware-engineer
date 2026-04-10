**What?** Technical exercise for Embedded Firmware Engineer Intern Position @ Apple in Auckland, New Zealand
**by:** Vasilii Nikonov
**on:** April 10 2026

## Coding exercise

Here I implement a Queue Abstract Data Type using a Linked List, following the requirement not to use an array to store the order of cards. Conceptually I think of the cards on the table and in the hands as two separate queues. I add cards to the correct queue based on the requirements of the problem. So I am solving this problem by simulating the process. Initially every card is assigned a unique `index`, namely: `1` for the first card, `2` for the second, ..., `n` for the n-th card. It is also stored as a queue. So after each round I check whether the queue representing the hand matches the queue representing the initial order. 

### Solution
```c
// file: main.c
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int val;
    struct Node* next;
};

struct Queue {
    struct Node* head;
    struct Node* tail;
    int size;
};

void free_queue(struct Queue* q) {
    struct Node* curr_node = q->head;
    while (curr_node != NULL) {
        struct Node* next = curr_node->next;
        free(curr_node);
        curr_node = next;
    }

    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

void enqueue(struct Queue* q, int input) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    node->val = input;
    node->next = NULL;

    if (q->size == 0) {
        q->head = node;
        q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }

    q->size++;
}

int dequeue(struct Queue* q) {
    /* We do not want silent errors, so if we try to dequeue 
    from an empty queue this should cause a loud error*/
    if (q->size == 0) {
        fprintf(stderr, "Dequeue from an empty queue\n");
        exit(1);
    }

    struct Node* curr_head = q->head;
    int curr_head_val = curr_head->val;
    q->head = q->head->next;

    /* If the queue only had 1 node and we deleted it then we need to 
    update the tail */
    if (q->head == NULL) {
        q->tail = NULL;
    }

    q->size--;
    free(curr_head);

    return curr_head_val;
}

int queues_equal(struct Queue* a, struct Queue* b) {
    struct Node* curr_a = a->head;
    struct Node* curr_b = b->head;

    while (curr_a && curr_b) {
        if (curr_a->val != curr_b->val) {
            return 0;
        }
        curr_a = curr_a->next;
        curr_b = curr_b->next;
    }

    /* Queues have to be of the same length to be considered equal */
    return curr_a == NULL && curr_b == NULL;
}

int simulation(int N) {
    int rounds = 0;

    /* Building the original order */
    struct Queue original = {NULL, NULL, 0};
    for (int i = 1; i <= N; i++) {
        enqueue(&original, i);
    }

    /* Hand Queue is initially in the original order */
    struct Queue hand = {NULL, NULL, 0};
    for (int i = 1; i <= N; i++) {
        enqueue(&hand, i);
    }

    while (1) {
        struct Queue table = {NULL, NULL, 0};
        /* if 0 place on the table. if 1 place on the bottom of the deck */
        int place = 0;

        while (hand.size > 0) {
            int curr_card = dequeue(&hand);
            if (place == 0) {
                enqueue(&table, curr_card);
            } else {
                enqueue(&hand, curr_card);
            }

            place = !place;
        }

        /* At the end of the round we pick up the 
        cards from the table and put it in our hand*/
        rounds += 1;
        free_queue(&hand);
        hand = table;

        if (queues_equal(&hand, &original)) {
            break;
        }
    }

    free_queue(&hand);
    free_queue(&original);

    return rounds;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Wrong number of arguments. You have to provide exactly 1 argument - number of cards\nExample: %s N\n", argv[0]);
        return 1;
    }
    
    int N = atoi(argv[1]);
    if (N <= 0) {
        fprintf(stderr, "Wrong argument format. The number of cards must be a positive integer\nExample: %s 52\n", argv[0]);
        return 1;
    }

    int result = simulation(N);
    printf("%d\n", result);

    return 0;
}

```

We can compile the above code using `clang` as this is a Technical exercise for Apple: 

```bash
clang main.c -o main
```

And run it with

```bash
./main <your desired number of cards>
```

It is always important to check the memory leaks to prevent the Resource Depletion, and turn warnings into errors, to check the code quality. We can do that by compiling with strict flags enabling debug information:
```bash
clang -std=c11 -Wall -Wextra -Werror -pedantic -g main.c -o main
```
and use the `leaks` with an example input of `52`.
```
leaks --atExit -- ./main 52
```

The code above does not have any memory leaks:
```
leaks Report Version: 4.0, multi-line stacks
Process 10000: 188 nodes malloced for 17 KB
Process 10000: 0 leaks for 0 total leaked bytes.
```
## Code review