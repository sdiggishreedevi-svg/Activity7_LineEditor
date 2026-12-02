
#include <stdio.h>
#include <string.h>

#define MAX 100
#define LEN 200

char lines[MAX][LEN];
int count = 0;

void insertLine() {
    int pos;
    char text[LEN];

    printf("Enter line number: ");
    scanf("%d", &pos);
    getchar();

    if (pos < 1 || pos > count + 1 || count == MAX) {
        printf("Invalid position!\n");
        return;
    }

    printf("Enter text: ");
    fgets(text, LEN, stdin);
    text[strcspn(text, "\n")] = '\0';

    for (int i = count; i >= pos; i--)
        strcpy(lines[i], lines[i - 1]);

    strcpy(lines[pos - 1], text);
    count++;

    printf("Line inserted!\n");
}

void deleteLine() {
    int pos;

    printf("Enter line number: ");
    scanf("%d", &pos);

    if (pos < 1 || pos > count) {
        printf("Invalid line number!\n");
        return;
    }

    for (int i = pos - 1; i < count - 1; i++)
        strcpy(lines[i], lines[i + 1]);

    count--;
    printf("Line deleted!\n");
}

void display() {
    if (count == 0) {
        printf("Document is empty!\n");
        return;
    }

    for (int i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, lines[i]);
}

void saveFile() {
    FILE *fp = fopen("document.txt", "w");

    if (fp == NULL) {
        printf("Unable to save file!\n");
        return;
    }

    for (int i = 0; i < count; i++)
        fprintf(fp, "%s\n", lines[i]);

    fclose(fp);
    printf("File saved!\n");
}

void loadFile() {
    FILE *fp = fopen("document.txt", "r");

    if (fp == NULL) {
        printf("No saved file found!\n");
        return;
    }

    count = 0;

    while (count < MAX &&
           fgets(lines[count], LEN, fp)) {
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }

    fclose(fp);
    printf("File loaded!\n");
}

void searchWord() {
    char word[LEN];
    int found = 0;

    printf("Enter word to search: ");
    scanf("%199s", word);

    for (int i = 0; i < count; i++) {
        if (strstr(lines[i], word)) {
            printf("Found in line %d\n", i + 1);
            found = 1;
        }
    }

    if (!found)
        printf("Word not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n--- SIMPLE LINE EDITOR ---\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save File\n");
        printf("5. Load File\n");
        printf("6. Search Word\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: insertLine(); break;
            case 2: deleteLine(); break;
            case 3: display(); break;
            case 4: saveFile(); break;
            case 5: loadFile(); break;
            case 6: searchWord(); break;
            case 7: printf("Exiting Editor!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}
