#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int token;
    char name[30];
    int people;
} Customer;

typedef struct Node {
    Customer data;
    struct Node *next;
} Node;

Node *front = NULL, *rear = NULL;
int tokenCounter = 1;

Node* createNode(Customer c) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = c;
    newNode->next = NULL;
    return newNode;
}

void enqueue(Customer c) {
    Node *newNode = createNode(c);
    if (rear == NULL)
        front = rear = newNode;
    else {
        rear->next = newNode;
        rear = newNode;
    }
    printf("\n✅ %s added to waitlist (Token %d)\n", c.name, c.token);
}

void dequeue() {
    if (front == NULL) {
        printf("\n⚠️  No customers waiting.\n");
        return;
    }
    Node *temp = front;
    printf("\n🍽️ Seating customer: %s (Token %d)\n", temp->data.name, temp->data.token);
    front = front->next;
    if (front == NULL) rear = NULL;
    free(temp);
}

void display() {
    if (front == NULL) {
        printf("\nNo customers in waitlist.\n");
        return;
    }
    Node *temp = front;
    printf("\n--- Current Waitlist ---\n");
    while (temp) {
        printf("Token %d: %s (%d people)\n", temp->data.token, temp->data.name, temp->data.people);
        temp = temp->next;
    }
}

int main() {
    int choice;
    while (1) {
        printf("\n--- Restaurant Waitlist System ---");
        printf("\n1. Add Customer\n2. Seat Customer\n3. Display Waitlist\n4. Exit\nEnter choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            Customer c;
            c.token = tokenCounter++;
            printf("Enter Name: ");
            scanf("%s", c.name);
            printf("Enter No. of People: ");
            scanf("%d", &c.people);
            enqueue(c);
        } else if (choice == 2) dequeue();
        else if (choice == 3) display();
        else if (choice == 4) break;
        else printf("\nInvalid choice.\n");
    }
    return 0;
}
