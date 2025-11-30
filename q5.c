#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define INITIAL_CAPACITY 2
#define BUFFER_SIZE 4096

struct TextEditor {
    char** lines;
    int count;
    int capacity;
};

void handleError(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void initEditor(struct TextEditor* editor) {
    editor->count = 0;
    editor->capacity = INITIAL_CAPACITY;
    editor->lines = (char**)malloc(editor->capacity * sizeof(char*));
    if (!editor->lines) handleError("Initial allocation failed");
}

void ensureCapacity(struct TextEditor* editor) {
    if (editor->count >= editor->capacity) {
        int newCapacity = editor->capacity * 2;
        char** temp = (char**)realloc(editor->lines, newCapacity * sizeof(char*));
        
        if (!temp) handleError("Realloc expansion failed");
        
        editor->lines = temp;
        editor->capacity = newCapacity;
        printf("DEBUG: Buffer expanded to %d slots.\n", newCapacity);
    }
}

void insertLine(struct TextEditor* editor, int index, const char* text) {
    if (index < 0 || index > editor->count) {
        printf("Error: Index out of bounds.\n");
        return;
    }

    ensureCapacity(editor);

    char* newString = (char*)malloc(strlen(text) + 1);
    if (!newString) handleError("String allocation failed");
    strcpy(newString, text);

    if (index < editor->count) {
        memmove(&editor->lines[index + 1], 
                &editor->lines[index], 
                (editor->count - index) * sizeof(char*));
    }

    editor->lines[index] = newString;
    editor->count++;
}

void deleteLine(struct TextEditor* editor, int index) {
    if (index < 0 || index >= editor->count) {
        printf("Error: Index out of bounds.\n");
        return;
    }

    free(editor->lines[index]);

    if (index < editor->count - 1) {
        memmove(&editor->lines[index], 
                &editor->lines[index + 1], 
                (editor->count - index - 1) * sizeof(char*));
    }

    editor->count--;
}

void shrinkToFit(struct TextEditor* editor) {
    if (editor->count == 0) return;
    if (editor->count == editor->capacity) return;

    char** temp = (char**)realloc(editor->lines, editor->count * sizeof(char*));
    if (!temp) handleError("Shrink realloc failed");
    
    editor->lines = temp;
    editor->capacity = editor->count;
    printf("DEBUG: Memory shrunk to exactly %d slots.\n", editor->capacity);
}

void printAllLines(struct TextEditor* editor) {
    printf("--- Document Start ---\n");
    for (int i = 0; i < editor->count; i++) {
        printf("%d: %s\n", i + 1, editor->lines[i]);
    }
    printf("--- Document End ---\n");
}

void freeAll(struct TextEditor* editor) {
    for (int i = 0; i < editor->count; i++) {
        free(editor->lines[i]);
    }
    free(editor->lines);
    editor->lines = NULL;
    editor->count = 0;
    editor->capacity = 0;
}

void saveToFile(struct TextEditor* editor, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        perror("Error opening file for writing");
        return;
    }

    for (int i = 0; i < editor->count; i++) {
        fprintf(fp, "%s\n", editor->lines[i]);
    }
    
    fclose(fp);
    printf("Saved to %s successfully.\n", filename);
}

void loadFromFile(struct TextEditor* editor, const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file for reading");
        return;
    }

    freeAll(editor);
    initEditor(editor);

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, fp)) {
        buffer[strcspn(buffer, "\n")] = 0;
        insertLine(editor, editor->count, buffer);
    }

    fclose(fp);
    printf("Loaded from %s successfully.\n", filename);
}

int main() {

    struct TextEditor editor;
    initEditor(&editor);

    printf("=== TEST 1: Insertions & Growth ===\n");
    insertLine(&editor, 0, "Hello World");
    insertLine(&editor, 1, "This is line 2");
    insertLine(&editor, 2, "This is line 3");
    insertLine(&editor, 0, "Header Line"); 
    printAllLines(&editor);

    printf("\n== TEST 2: Deletion ==\n");
    deleteLine(&editor, 1); 
    printAllLines(&editor);

    printf("\n=== TEST 3: Optimization ===\n");
    shrinkToFit(&editor);

    printf("\n=== TEST 4: File I/O ===\n");
    saveToFile(&editor, "test_doc.txt");
    
    freeAll(&editor);
    initEditor(&editor); 
    
    loadFromFile(&editor, "test_doc.txt");
    printAllLines(&editor);

    freeAll(&editor);
    return 0;
}