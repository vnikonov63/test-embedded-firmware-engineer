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

It is always important to check the memory leaks to prevent resource depletion, and turn warnings into errors, to check the code quality. We can do that by compiling with strict flags enabling debug information:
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

Given the following code: 

```c
char *GetErrorString(int x)
{
    char errorString[20];
    switch(x) {
        case 0: 
            errorString = "Success -- No error.";
            break;
        case 2:
            errorString = "Overflow!";
            break;
    }
    errorString[19] = 0;
    return errorString;
}

void main(void) 
{
    int err = DoSomething();
    if (err) 
    {
        printf("%s\n", GetErrorString(err));
    }
}
```

There are some **strengths**:
1. Author explicitly wrote, that the main function takes no arguments with `main(void)`, which is adding clarity for the compiler.
2. Author uses `printf` function correctly, using `%s` format specifier, showing good grasp of the fundamentals.
3. Author consistently uses Allman / BSD Style with the parenthesis in both of the provided functions. They open and close at the new line.
4. Author consistently uses the same `CamelCase` naming convention for their custom functions.

There are some **errors**:
1. The `main` function should return `int` and not `void`. The return value from `main` is used as an exit status, with `0` indicating that the program finished correctly and non-zero values indicate that the program finished with an abnormality.

2. Author cannot assign a hard-coded string literal to an array in C. `char errorString[20]` declares a contiguous block of stack memory, not a pointer variable. Array are not assignable after declaration. So expressions `errorString = /* some value here */` are not valid. Instead Author should import the `<string.h>` header file and use `strcpy` function, for example:
```c
    char errorString[21];
    strcpy(errorString, "Success -- No error.");
```

Note that I am increasing the size of the buffer to prevent overflow. The string "Success -- No error." has 20 visible characters + 1 null termination.

Alternatively, because string literals are stored in the `data` segment of the code (distinct from `heap` or `stack`), which is persistent throughout the lifetime of the program. Also, string literals are constants, so this should be reflected in the return type of the function. Author can write something of the form:
```
const char *GetErrorString(int x) {
    char *errorString;
    switch(x) {
        case 0:
            errorString = "Success -- No error.";
            break;
        case 2:
            errorString = "Overflow!";
            break;
    }
    /* continuation of the code, which is irrelevant to the matter currently considered */

    return errorString;
}
```

3. When Author writes `char errorString[20];` in the function `GetErrorString` 
and later tries to return it, there is undefined behaviour. `char errorString[20];` allocates memory on the stack, and once the function is finished that memory becomes invalid. It is better to use a pointer to a string literal, something considered in the next point.

4. There is no default branch in the switch statement, so for values other than `0` and `2`, `errorString` would be uninitialized, but the function `GetErrorString` still attempts to return it. Also, `break` stops the `switch` statement, but we can also exit the entire function by using the `return` statement.

5. The line `errorString[19] = 0;` wants to achieve null termination, but it relies on a magic number 19, which may cause errors in the future. Also, an overflow can happen before this line is reached in case the string, that is copied is larger than the capacity of the array, so it gives a wrong sense of security.

6. There is a logical inconsistency in the main function. Assume `DoSomething()` returns `0`. This would mean the `if` branch would not be executed, as `0` means false in `C` language. So case `0` in the `GetErrorString` function would be unreachable. If the user wants to print the "Success -- No error." statement I would recommend to get rid of the `if` statement in the `main` function. Alternatively if the intention of the `GetErrorString` function is only to return the error statements I would drop `case 0` from the switch statement, keep the `if` check in main and add a second `printf` statement with the Success message.

There is an **issue**:
1. User uses `printf`, but does not import the `<stdio.h>` header file. This would cause an error. But it is quite usual, when sharing the code to forget to paste the include statements, so the author should be more careful. 

Overall Author made a good attempt, but I would recommend rewriting the code as : 
```c
#include <stdio.h>
const char *GetErrorString(int x)
{
    switch(x) {
        case 0: 
            return "Success -- No error.";
        case 2:
            return "Overflow!";
        default:
            return "Unknown error.";
    }
}

int main(void)
{
    int err = DoSomething();
    printf("%s\n", GetErrorString(err));
    return 0;
}
```