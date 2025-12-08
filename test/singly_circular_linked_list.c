
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

// 建立新節點
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// 插入節點到尾端
void insertEnd(Node **head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        // printf("insertEnd points to yourself\n");
        *head = newNode;
        newNode->next = *head; // 自己指向自己形成環
    } else {
        // printf("insertEnd points to the next\n");
        Node* temp = *head;
        while (temp->next != *head) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->next = *head;
    }
}

// 顯示串列
void display(Node *head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    Node* temp = head;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("(back to head)\n");
}

// 刪除節點（依據值）
void deleteNode(Node **head, int key) {
    if (*head == NULL) {
        printf("List is empty. Cannot delete.\n");
        return;
    }

    Node *current = *head, *prev = NULL;

    // 刪除頭節點
    if (current->data == key) {
        if (current->next == *head) { // 只有一個節點
            free(current);
            *head = NULL;
            return;
        }
        Node* last = *head;
        while (last->next != *head) {
            last = last->next;
        }
        last->next = current->next;
        *head = current->next;
        free(current);
        return;
    }

    // 搜尋要刪除的節點
    do {
        prev = current;
        current = current->next;
        if (current->data == key) {
            prev->next = current->next;
            free(current);
            return;
        }
    } while (current != *head);

    printf("Node with value %d not found.\n", key);
}

// 搜尋節點
void searchNode(Node *head, int key) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    Node* temp = head;
    int found = 0;
    do {
        if (temp->data == key) {
            printf("Node with value %d found in the list.\n", key);
            found = 1;
            break;
        }
        temp = temp->next;
    } while (temp != head);

    if (!found) {
        printf("Node with value %d not found.\n", key);
    }
}

int main() {
    Node* head = NULL;
    int choice, value;

    while (1) {
        printf("\n--- Circular Linked List Menu ---\n");
        printf("1. Insert node\n");
        printf("2. Delete node\n");
        printf("3. Search node\n");
        printf("4. Display list\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insertEnd(&head, value);
                break;
            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                deleteNode(&head, value);
                break;
            case 3:
                printf("Enter value to search: ");
                scanf("%d", &value);
                searchNode(head, value);
                break;
            case 4:
                display(head);
                break;
            case 5:
                printf("Exit program.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}
