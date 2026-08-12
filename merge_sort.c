#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

// Create a new node
struct Node* insertNode(struct Node *head, int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;

    if (head == NULL)
        return newNode;

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    return head;
}

// Create the linked list
struct Node* createList(int n) {
    struct Node *head = NULL;
    int data;

    for (int i = 0; i < n; i++) {
        scanf("%d", &data);
        head = insertNode(head, data);
    }

    return head;
}

// Display the linked list
void displayList(struct Node *head) {
    while (head != NULL) {
        printf("%d", head->data);

        if (head->next != NULL)
            printf(" -> ");

        head = head->next;
    }
    printf("\n");
}

// Split the list into two halves
void splitList(struct Node *source,
               struct Node **front,
               struct Node **back) {
    struct Node *slow;
    struct Node *fast;

    if (source == NULL || source->next == NULL) {
        *front = source;
        *back = NULL;
        return;
    }

    slow = source;
    fast = source->next;

    while (fast != NULL) {
        fast = fast->next;

        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *front = source;
    *back = slow->next;
    slow->next = NULL;
}

// Merge two sorted linked lists
struct Node* mergeLists(struct Node *a, struct Node *b) {
    struct Node *result = NULL;

    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    if (a->data <= b->data) {
        result = a;
        result->next = mergeLists(a->next, b);
    } else {
        result = b;
        result->next = mergeLists(a, b->next);
    }

    return result;
}

// Merge Sort
void mergeSort(struct Node **headRef) {
    struct Node *head = *headRef;
    struct Node *left;
    struct Node *right;

    if (head == NULL || head->next == NULL)
        return;

    splitList(head, &left, &right);

    mergeSort(&left);
    mergeSort(&right);

    *headRef = mergeLists(left, right);
}

int main() {
    int n;
    struct Node *head;

    scanf("%d", &n);

    head = createList(n);

    printf("Original List\n");
    displayList(head);

    mergeSort(&head);

    printf("Sorted List\n");
    displayList(head);

    return 0;
}
