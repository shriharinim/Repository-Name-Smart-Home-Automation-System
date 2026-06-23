#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

// Device Structure
typedef struct {
    int id;
    char type[20];
    char status[10];
} Device;

Device devices[MAX];
int deviceCount = 0;

// Command Queue
char commands[MAX][50];
int front = -1, rear = -1;

// Sensor Circular Queue
int sensors[MAX];
int sf = 0, sr = 0, scount = 0;

// BST Rule Structure
typedef struct Rule {
    int value;
    char action[30];
    struct Rule *left, *right;
} Rule;

// BST Functions
Rule* insertRule(Rule* root, int val, char* act) {
    if (root == NULL) {
        Rule* node = (Rule*)malloc(sizeof(Rule));
        node->value = val;
        strcpy(node->action, act);
        node->left = node->right = NULL;
        return node;
    }

    if (val < root->value)
        root->left = insertRule(root->left, val, act);
    else
        root->right = insertRule(root->right, val, act);

    return root;
}

void checkRule(Rule* root, int val) {
    if (root == NULL) {
        printf("No rule found for value %d\n", val);
        return;
    }

    if (val == root->value) {
        printf("Rule Triggered: %s\n", root->action);
        return;
    }

    if (val < root->value)
        checkRule(root->left, val);
    else
        checkRule(root->right, val);
}

// Device Functions
void addDevice(int id, char* type) {
    if (deviceCount >= MAX) {
        printf("Device limit reached!\n");
        return;
    }

    devices[deviceCount].id = id;
    strcpy(devices[deviceCount].type, type);
    strcpy(devices[deviceCount].status, "OFF");
    deviceCount++;

    printf("Device Added Successfully.\n");
}

void showDevices() {
    if (deviceCount == 0) {
        printf("No Devices Available.\n");
        return;
    }

    printf("\n----- DEVICE LIST -----\n");

    for (int i = 0; i < deviceCount; i++) {
        printf("ID: %d | Type: %s | Status: %s\n",
               devices[i].id,
               devices[i].type,
               devices[i].status);
    }
}

// Command Queue Functions
void addCommand(char* cmd) {
    if ((rear + 1) % MAX == front) {
        printf("Command Queue Full!\n");
        return;
    }

    if (front == -1)
        front = 0;

    rear = (rear + 1) % MAX;
    strcpy(commands[rear], cmd);

    printf("Command Added.\n");
}

void processCommand() {
    if (front == -1) {
        printf("No Commands Available.\n");
        return;
    }

    char act[20], typ[20];
    int id;

    sscanf(commands[front], "%s %s %d", act, typ, &id);

    int found = 0;

    for (int i = 0; i < deviceCount; i++) {
        if (devices[i].id == id &&
            strcmp(devices[i].type, typ) == 0) {

            if (strcmp(act, "TurnON") == 0)
                strcpy(devices[i].status, "ON");
            else
                strcpy(devices[i].status, "OFF");

            found = 1;
            printf("Command Executed.\n");
        }
    }

    if (!found)
        printf("Device Not Found.\n");

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
}

// Sensor Functions
void addSensor(int val) {
    if (scount == MAX) {
        sf = (sf + 1) % MAX;
        scount--;
    }

    sensors[sr] = val;
    sr = (sr + 1) % MAX;
    scount++;

    printf("Sensor Value Added.\n");
}

void showSensors() {
    if (scount == 0) {
        printf("No Sensor Data.\n");
        return;
    }

    printf("Sensor Data: ");

    int idx = sf;

    for (int i = 0; i < scount; i++) {
        printf("%d ", sensors[idx]);
        idx = (idx + 1) % MAX;
    }

    printf("\n");
}

// Main Function
int main() {
    Rule* rules = NULL;
    int choice;

    while (1) {
        printf("\n==============================\n");
        printf(" SMART HOME AUTOMATION SYSTEM\n");
        printf("==============================\n");
        printf("1. Add Device\n");
        printf("2. Show Devices\n");
        printf("3. Add Command\n");
        printf("4. Process Command\n");
        printf("5. Add Sensor Value\n");
        printf("6. Show Sensor Data\n");
        printf("7. Add Automation Rule\n");
        printf("8. Check Automation Rule\n");
        printf("9. Exit\n");
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch (choice) {

        case 1: {
            int id;
            char type[20];

            printf("Enter Device ID: ");
            scanf("%d", &id);

            printf("Enter Device Type (Light/Fan): ");
            scanf("%s", type);

            addDevice(id, type);
            break;
        }

        case 2:
            showDevices();
            break;

        case 3: {
            char action[20];
            char type[20];
            int id;
            char cmd[50];

            printf("Enter Action (TurnON/TurnOFF): ");
            scanf("%s", action);

            printf("Enter Device Type: ");
            scanf("%s", type);

            printf("Enter Device ID: ");
            scanf("%d", &id);

            sprintf(cmd, "%s %s %d", action, type, id);

            addCommand(cmd);
            break;
        }

        case 4:
            processCommand();
            break;

        case 5: {
            int value;

            printf("Enter Sensor Value: ");
            scanf("%d", &value);

            addSensor(value);
            break;
        }

        case 6:
            showSensors();
            break;

        case 7: {
            int value;
            char action[30];

            printf("Enter Trigger Sensor Value: ");
            scanf("%d", &value);

            getchar();

            printf("Enter Action: ");
            fgets(action, sizeof(action), stdin);

            action[strcspn(action, "\n")] = '\0';

            rules = insertRule(rules, value, action);

            printf("Automation Rule Added.\n");
            break;
        }

        case 8: {
            int value;

            printf("Enter Sensor Value To Check: ");
            scanf("%d", &value);

            checkRule(rules, value);
            break;
        }

        case 9:
            printf("Thank You!\n");
            return 0;

        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}