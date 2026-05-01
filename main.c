#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MSG_HELP "Usage: tkeep <command>\nAvailable commands:\n  help    - Show this help message\n  list    - List all tasks\n  add     - Add a new task\n  delete  - Delete a task\n"

enum COMMANDS{
    CMD_HELP,
    CMD_LIST,
    CMD_ADD,
    CMD_DELETE
};

void list_tasks() {
    FILE* file = fopen("tasks.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open tasks file.\n");
        return;
    }

    char line[256];

    int counter = 1;
    
    while (fgets(line, sizeof(line), file)) {
        printf("%d. %s", counter, line);
        counter++;
    }

    fclose(file);
}

void add_task(const char* task) {
    FILE* file = fopen("tasks.txt", "a");

    if (file == NULL) {
        printf("Error: Could not open tasks file.\n");
        return;
    }

    fprintf(file, "%s\n", task);
    fclose(file);
}

void delete_task(int task_number) {
    FILE* file = fopen("tasks.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open tasks file.\n");
        return;
    }

    char line[256];
    char temp_file[] = ".temp_tasks";
    FILE* temp = fopen(temp_file, "w");

    if (temp == NULL) {
        printf("Error: Could not create temporary file.\n");
        fclose(file);
        return;
    }

    int current_line = 1;

    while (fgets(line, sizeof(line), file)) {
        if (current_line != task_number) {
            fputs(line, temp);
        }
        current_line++;
    }

    fclose(file);
    fclose(temp);

    remove("tasks.txt");
    rename(temp_file, "tasks.txt");
}

int get_command(const char* cmd) {
    if (strcmp(cmd, "help") == 0) {
        return CMD_HELP;
    } else if (strcmp(cmd, "list") == 0) {
        return CMD_LIST;
    } else if (strcmp(cmd, "add") == 0) {
        return CMD_ADD;
    } else if (strcmp(cmd, "delete") == 0) {
        return CMD_DELETE;
    } else {
        return -1; // Invalid command
    }
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        printf(MSG_HELP);
        return 0;
    }

    else if(argc > 3){
        printf("Too many arguments provided.\n");
        return 0;
    }

    switch (get_command(argv[1]))
    {
        case CMD_HELP:
            printf(MSG_HELP);
            break;

        case CMD_LIST:
            list_tasks();
            break;

        case CMD_ADD:
            add_task(argv[2]);
            break;

        case CMD_DELETE:
            delete_task(atoi(argv[2]));
            break;

        default:
            printf("Invalid command.\n");
            printf(MSG_HELP);
        break;
    }
    

    return 0;
}