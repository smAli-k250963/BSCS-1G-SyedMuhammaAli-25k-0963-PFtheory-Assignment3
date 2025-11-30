#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
};

void makeMostRecent(struct Book* shelf, int index, int currentSize) {
    struct Book temp = shelf[index];
    
    for (int i = index; i < currentSize - 1; i++) {
        shelf[i] = shelf[i + 1];
    }
    
    shelf[currentSize - 1] = temp;
}

void addBook(struct Book* shelf, int* currentSize, int capacity, int id, int popularity) {
    int foundIndex = -1;
    
    for (int i = 0; i < *currentSize; i++) {
        if (shelf[i].id == id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        shelf[foundIndex].popularity = popularity;
        makeMostRecent(shelf, foundIndex, *currentSize);
    } else {
        if (*currentSize < capacity) {
            // Case A
            shelf[*currentSize].id = id;
            shelf[*currentSize].popularity = popularity;
            (*currentSize)++;
        } else {
            // Case B
            for (int i = 0; i < capacity - 1; i++) {
                shelf[i] = shelf[i + 1];
            }
            shelf[capacity - 1].id = id;
            shelf[capacity - 1].popularity = popularity;
        }
    }
}

void accessBook(struct Book* shelf, int currentSize, int id) {
    int foundIndex = -1;
    
    for (int i = 0; i < currentSize; i++) {
        if (shelf[i].id == id) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        printf("%d\n", shelf[foundIndex].popularity);
        makeMostRecent(shelf, foundIndex, currentSize);
    } else {
        printf("-1\n");
    }
}

int main() {
    int capacity, Q;
    
    if (scanf("%d %d", &capacity, &Q) != 2) {
        return 1; 
    }

    struct Book* shelf = (struct Book*)malloc(capacity * sizeof(struct Book));
    if (shelf == NULL) {
        return 1;
    }

    int currentSize = 0;
    char operation[10];
    int x, y;

    for (int i = 0; i < Q; i++) {
        scanf("%s", operation);

        if (strcmp(operation, "ADD") == 0) {
            scanf("%d %d", &x, &y);
            addBook(shelf, &currentSize, capacity, x, y);
        } else if (strcmp(operation, "ACCESS") == 0) {
            scanf("%d", &x);
            accessBook(shelf, currentSize, x);
        }
    }

    free(shelf);
    return 0;
}