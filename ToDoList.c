#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a single Task
typedef struct {
    char *task;     // Pointer for dynamic string storage
    int completed;  // Flag: 0 for Pending, 1 for Done
} Task;

Task *tasks = NULL; // Global dynamic array to store tasks
int length = 0;     // Total count of tasks

// Function to add a new task
void addTask(const char *taskName) {
    // Resize array to fit one more task
    tasks = (Task *)realloc(tasks, (length + 1) * sizeof(Task));
    
    // Allocate exact memory for the task string and copy the task name
    tasks[length].task = (char *)malloc(strlen(taskName) + 1);
    strcpy(tasks[length].task, taskName);
    tasks[length].completed = 0; // Default to Pending
    
    length++;
    printf("Task added successfully!\n");
}

// Function to list all current tasks
void listTasks() {
    if (length == 0) {
        printf("Your list is empty.\n");
        return;
    }
    printf("\n*-* |Current To-Do List| *-*\n");
    for (int i = 0; i < length; i++) {
        // Display task number, status, and description
        printf("%d. [%s] %s\n", i + 1, tasks[i].completed ? "Done" : "Pending", tasks[i].task);
    }
}

// Function to mark a specific task as completed
void markTaskAsCompleted(int index) {
    if (index > 0 && index <= length) {
        tasks[index - 1].completed = 1;
        printf("Task %d marked as Done.\n", index);
    } else {
        printf("Error: Invalid task number.\n");
    }
}

// Function to remove a task and free its memory
void deleteTask(int index) {
    if (index > 0 && index <= length) {
        free(tasks[index - 1].task); // Free the string memory
        
        // Shift remaining tasks to fill the gap
        for (int i = index - 1; i < length - 1; i++) {
            tasks[i] = tasks[i + 1];
        }
        length--;
        
        // Shrink the array to save memory
        if (length > 0) {
            tasks = (Task *)realloc(tasks, length * sizeof(Task));
        } else {
            free(tasks);
            tasks = NULL;
        }
        printf("Task deleted.\n");
    } else {
        printf("Error: Invalid task number.\n");
    }
}

// Function to update task content and status
void editTask(int index, const char *newName, int newStatus) {
    if (index > 0 && index <= length) {
        // Free old string memory before allocating new memory for the updated task
        free(tasks[index - 1].task);
        tasks[index - 1].task = (char *)malloc(strlen(newName) + 1);
        strcpy(tasks[index - 1].task, newName);
        tasks[index - 1].completed = newStatus;
        printf("Task %d updated.\n", index);
    } else {
        printf("Error: Invalid task number.\n");
    }
}

// Clean up all allocated memory before exiting
void freeAllMemory() {
    for (int i = 0; i < length; i++) {
        free(tasks[i].task);
    }
    free(tasks);
}

int main() {
    int choice, indexinput, running = 1;
    char buffer[100];

    printf("*-* |Welcome To The To-Do List| *-*\n");

    while (running) {
        printf("\nWhat would you like to do?\n");
        printf("\n1. Add Task\n");
        printf("2. List Tasks\n");
        printf("3. Mark Task as Completed\n");
        printf("4. Delete Task\n");
        printf("5. Edit Task\n");
        printf("6. Exit\n");
        printf("How can I assist you?\nPlease enter the number of your choice: ");
        
        // Basic input validation for menu choice
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); // Clear invalid input
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter task name: ");
                scanf(" %[^\n]", buffer);
                addTask(buffer);
                break;
            case 2:
                listTasks();
                break;
            case 3:
                printf("Task number to mark done: ");
                scanf("%d", &indexinput);
                markTaskAsCompleted(indexinput);
                break;
            case 4:
                printf("Task number to delete: ");
                scanf("%d", &indexinput);
                deleteTask(indexinput);
                break;
            case 5:
                printf("Task number to edit: ");
                scanf("%d", &indexinput);
                if (indexinput > 0 && indexinput <= length) {
                    char newName[100];
                    int status;
                    printf("New description: ");
                    scanf(" %[^\n]", newName);
                    printf("Status (0: Pending, 1: Done): ");
                    scanf("%d", &status);
                    editTask(indexinput, newName, status);
                } else {
                    printf("Invalid index.\n");
                }
                break;
            case 6:
                running = 0;
                break;
            default:
                printf("Invalid option.\n");
        }
    }

    freeAllMemory(); // Final cleanup of allocated memory
    printf("Have a great day!\n");
    return 0;
}
