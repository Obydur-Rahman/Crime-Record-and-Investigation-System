#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 101
#define MAX_SUSPECTS 100
#define MAX_CASES 100

/* =========================================================
   STRUCTURES
   ========================================================= */

/* ---------------- SUSPECT STRUCTURE ---------------- */

typedef struct Suspect {
    int id;
    char name[50];
    int age;
    char gender[15];
    char crime[100];
    char status[30];

    struct Suspect *next;   // For Hash Table collision
} Suspect;

/* ---------------- CASE STRUCTURE ---------------- */

typedef struct CaseNode {
    int caseID;
    char crimeType[50];
    char location[100];
    char date[20];
    char status[30];

    struct CaseNode *left;
    struct CaseNode *right;
} CaseNode;

/* ---------------- GRAPH STRUCTURE ---------------- */

typedef struct {
    int adj[MAX_SUSPECTS][MAX_SUSPECTS];
    int count;
} Graph;


/* =========================================================
   GLOBAL VARIABLES
   ========================================================= */

Suspect *hashTable[HASH_SIZE];

Graph graph;

int suspectIDs[MAX_SUSPECTS];
int suspectCount = 0;


/* =========================================================
   UTILITY FUNCTIONS
   ========================================================= */

void clearInputBuffer()
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
        ;
}


int readInt(const char *prompt, int *value)
{
    if (prompt != NULL)
    {
        printf("%s", prompt);
    }

    if (scanf("%d", value) != 1)
    {
        printf("\nInvalid input! Please enter a number.\n");
        clearInputBuffer();
        return 0;
    }

    clearInputBuffer();
    return 1;
}

int readLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;

    if (prompt != NULL)
        printf("%s", prompt);

    if (fgets(buffer, (int)size, stdin) == NULL)
        return 0;

    length = strcspn(buffer, "\n");
    if (buffer[length] == '\n')
        buffer[length] = '\0';
    else
    {
        clearInputBuffer();
        printf("Input was too long and has been truncated.\n");
    }

    return 1;
}


/* =========================================================
   HASHING FUNCTIONS
   ========================================================= */

int hashFunction(int id)
{
    return (id % HASH_SIZE + HASH_SIZE) % HASH_SIZE;
}


/* Find suspect index for Graph */

int getSuspectIndex(int id)
{
    int i;

    for (i = 0; i < suspectCount; i++)
    {
        if (suspectIDs[i] == id)
            return i;
    }

    return -1;
}


void showAvailableSuspectIDs()
{
    int i;

    if (suspectCount == 0)
    {
        printf("\nNo suspects available. Add suspects first.\n");
        return;
    }

    printf("\nAvailable Suspect IDs: ");

    for (i = 0; i < suspectCount; i++)
    {
        printf("%d", suspectIDs[i]);

        if (i < suspectCount - 1)
        {
            printf(", ");
        }
    }

    printf("\n");
}


/* Add suspect ID to graph list */

void addSuspectToGraph(int id)
{
    if (suspectCount >= MAX_SUSPECTS)
    {
        printf("\nMaximum number of suspects reached.\n");
        return;
    }

    if (getSuspectIndex(id) != -1)
        return;

    suspectIDs[suspectCount] = id;
    suspectCount++;
}


/* Remove suspect ID from graph list */

void removeSuspectFromGraph(int id)
{
    int index = getSuspectIndex(id);
    int i, j;

    if (index == -1)
        return;

    for (i = index; i < suspectCount - 1; i++)
    {
        suspectIDs[i] = suspectIDs[i + 1];
    }

    suspectCount--;

    /* Shift adjacency matrix */

    for (i = index; i < suspectCount; i++)
    {
        for (j = 0; j < MAX_SUSPECTS; j++)
        {
            graph.adj[i][j] = graph.adj[i + 1][j];
        }
    }

    for (i = 0; i < MAX_SUSPECTS; i++)
    {
        for (j = index; j < suspectCount; j++)
        {
            graph.adj[i][j] = graph.adj[i][j + 1];
        }
    }
}


/* =========================================================
   HASH TABLE - INSERT
   ========================================================= */

void insertSuspect()
{
    Suspect *newSuspect;
    Suspect *current;
    int id;
    int index;

    if (!readInt("\nEnter Suspect ID: ", &id))
        return;

    if (suspectCount >= MAX_SUSPECTS)
    {
        printf("\nMaximum number of suspects reached.\n");
        return;
    }

    /* Check duplicate */

    index = hashFunction(id);

    current = hashTable[index];

    while (current != NULL)
    {
        if (current->id == id)
        {
            printf("\nSuspect ID already exists!\n");
            return;
        }

        current = current->next;
    }

    newSuspect = (Suspect *)malloc(sizeof(Suspect));

    if (newSuspect == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return;
    }

    newSuspect->id = id;

    if (!readLine("Enter Name: ", newSuspect->name, sizeof(newSuspect->name)))
    {
        free(newSuspect);
        return;
    }

    if (!readInt("Enter Age: ", &newSuspect->age))
    {
        free(newSuspect);
        return;
    }

    if (!readLine("Enter Gender: ", newSuspect->gender, sizeof(newSuspect->gender)) ||
        !readLine("Enter Crime: ", newSuspect->crime, sizeof(newSuspect->crime)) ||
        !readLine("Enter Status: ", newSuspect->status, sizeof(newSuspect->status)))
    {
        free(newSuspect);
        return;
    }

    /* Insert at beginning of linked list */

    newSuspect->next = hashTable[index];
    hashTable[index] = newSuspect;

    addSuspectToGraph(id);

    printf("\nSuspect added successfully!\n");
}


/* =========================================================
   HASH TABLE - SEARCH
   ========================================================= */

Suspect *searchSuspect(int id)
{
    int index;
    Suspect *current;

    index = hashFunction(id);

    current = hashTable[index];

    while (current != NULL)
    {
        if (current->id == id)
            return current;

        current = current->next;
    }

    return NULL;
}


void searchSuspectMenu()
{
    int id;
    Suspect *s;

    if (!readInt("\nEnter Suspect ID to search: ", &id))
        return;

    s = searchSuspect(id);

    if (s == NULL)
    {
        printf("\nSuspect not found!\n");
        return;
    }

    printf("\n========== SUSPECT FOUND ==========\n");
    printf("ID       : %d\n", s->id);
    printf("Name     : %s\n", s->name);
    printf("Age      : %d\n", s->age);
    printf("Gender   : %s\n", s->gender);
    printf("Crime    : %s\n", s->crime);
    printf("Status   : %s\n", s->status);
    printf("===================================\n");
}


/* =========================================================
   HASH TABLE - UPDATE
   ========================================================= */

void updateSuspect()
{
    int id;
    Suspect *s;

    if (!readInt("\nEnter Suspect ID to update: ", &id))
        return;

    s = searchSuspect(id);

    if (s == NULL)
    {
        printf("\nSuspect not found!\n");
        return;
    }

    if (!readLine("\nEnter New Name: ", s->name, sizeof(s->name)))
        return;

    if (!readInt("Enter New Age: ", &s->age))
        return;

    if (!readLine("Enter New Gender: ", s->gender, sizeof(s->gender)) ||
        !readLine("Enter New Crime: ", s->crime, sizeof(s->crime)) ||
        !readLine("Enter New Status: ", s->status, sizeof(s->status)))
        return;

    printf("\nSuspect information updated successfully!\n");
}


/* =========================================================
   HASH TABLE - DELETE
   ========================================================= */

void deleteSuspect()
{
    int id;
    int index;
    Suspect *current;
    Suspect *previous;

    if (!readInt("\nEnter Suspect ID to delete: ", &id))
        return;

    index = hashFunction(id);

    current = hashTable[index];
    previous = NULL;

    while (current != NULL)
    {
        if (current->id == id)
        {
            if (previous == NULL)
            {
                hashTable[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            free(current);

            removeSuspectFromGraph(id);

            printf("\nSuspect deleted successfully!\n");
            return;
        }

        previous = current;
        current = current->next;
    }

    printf("\nSuspect not found!\n");
}


/* =========================================================
   DISPLAY ALL SUSPECTS
   ========================================================= */

void displaySuspects()
{
    int i;
    int found = 0;
    Suspect *current;

    printf("\n============== ALL SUSPECTS ==============\n");

    for (i = 0; i < HASH_SIZE; i++)
    {
        current = hashTable[i];

        while (current != NULL)
        {
            found = 1;

            printf("\nSuspect ID : %d\n", current->id);
            printf("Name       : %s\n", current->name);
            printf("Age        : %d\n", current->age);
            printf("Gender     : %s\n", current->gender);
            printf("Crime      : %s\n", current->crime);
            printf("Status     : %s\n", current->status);
            printf("------------------------------------------\n");

            current = current->next;
        }
    }

    if (!found)
        printf("\nNo suspect records available.\n");
}


/* =========================================================
   BST FUNCTIONS
   ========================================================= */

/* Create new case */

CaseNode *createCase()
{
    CaseNode *newNode;

    newNode = (CaseNode *)malloc(sizeof(CaseNode));

    if (newNode == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return NULL;
    }

    if (!readInt("\nEnter Case ID: ", &newNode->caseID))
    {
        free(newNode);
        return NULL;
    }

    if (!readLine("Enter Crime Type: ", newNode->crimeType, sizeof(newNode->crimeType)) ||
        !readLine("Enter Location: ", newNode->location, sizeof(newNode->location)) ||
        !readLine("Enter Date: ", newNode->date, sizeof(newNode->date)) ||
        !readLine("Enter Case Status: ", newNode->status, sizeof(newNode->status)))
    {
        free(newNode);
        return NULL;
    }

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


/* BST Insert */

CaseNode *insertCase(CaseNode *root, CaseNode *newNode)
{
    if (root == NULL)
        return newNode;

    if (newNode->caseID < root->caseID)
    {
        root->left = insertCase(root->left, newNode);
    }
    else if (newNode->caseID > root->caseID)
    {
        root->right = insertCase(root->right, newNode);
    }
    else
    {
        printf("\nCase ID already exists!\n");
        free(newNode);
    }

    return root;
}


/* BST Search */

CaseNode *searchCase(CaseNode *root, int id)
{
    if (root == NULL)
        return NULL;

    if (root->caseID == id)
        return root;

    if (id < root->caseID)
        return searchCase(root->left, id);

    return searchCase(root->right, id);
}


void showAvailableCaseIDs(CaseNode *root)
{
    if (root == NULL)
        return;

    showAvailableCaseIDs(root->left);
    printf("%d ", root->caseID);
    showAvailableCaseIDs(root->right);
}


/* Display Case */

void displayCase(CaseNode *root)
{
    if (root == NULL)
        return;

    printf("\nCase ID     : %d\n", root->caseID);
    printf("Crime Type  : %s\n", root->crimeType);
    printf("Location    : %s\n", root->location);
    printf("Date        : %s\n", root->date);
    printf("Status      : %s\n", root->status);
    printf("------------------------------------------\n");
}


/* Inorder Traversal */

void inorderCases(CaseNode *root)
{
    if (root == NULL)
        return;

    inorderCases(root->left);

    displayCase(root);

    inorderCases(root->right);
}


/* Find minimum node */

CaseNode *findMin(CaseNode *root)
{
    CaseNode *current = root;

    while (current != NULL && current->left != NULL)
    {
        current = current->left;
    }

    return current;
}


/* BST Delete */

CaseNode *deleteCase(CaseNode *root, int id)
{
    CaseNode *temp;

    if (root == NULL)
    {
        return NULL;
    }

    if (id < root->caseID)
    {
        root->left = deleteCase(root->left, id);
    }
    else if (id > root->caseID)
    {
        root->right = deleteCase(root->right, id);
    }
    else
    {
        /* No child */

        if (root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }

        /* Only right child */

        else if (root->left == NULL)
        {
            temp = root->right;
            free(root);
            return temp;
        }

        /* Only left child */

        else if (root->right == NULL)
        {
            temp = root->left;
            free(root);
            return temp;
        }

        /* Two children */

        temp = findMin(root->right);

        root->caseID = temp->caseID;
        strcpy(root->crimeType, temp->crimeType);
        strcpy(root->location, temp->location);
        strcpy(root->date, temp->date);
        strcpy(root->status, temp->status);

        root->right = deleteCase(root->right, temp->caseID);
    }

    return root;
}


/* Add Case Menu */

CaseNode *addCaseMenu(CaseNode *root)
{
    CaseNode *newNode;

    newNode = createCase();

    if (newNode != NULL)
    {
        if (searchCase(root, newNode->caseID) != NULL)
        {
            printf("\nCase ID already exists!\n");
            free(newNode);
            return root;
        }

        root = insertCase(root, newNode);

        printf("\nCrime case added successfully!\n");
    }

    return root;
}


/* Search Case Menu */

void searchCaseMenu(CaseNode *root)
{
    int id;
    CaseNode *result;

    if (root == NULL)
    {
        printf("\nNo crime cases available.\n");
        return;
    }

    printf("\nAvailable Case IDs: ");
    showAvailableCaseIDs(root);
    printf("\n");

    if (!readInt("Enter Case ID to search: ", &id))
        return;

    result = searchCase(root, id);

    if (result == NULL)
    {
        printf("\nCase not found!\n");
        return;
    }

    printf("\n============= CASE FOUND =============\n");
    displayCase(result);
}


/* Delete Case Menu */

CaseNode *deleteCaseMenu(CaseNode *root)
{
    int id;

    if (root == NULL)
    {
        printf("\nNo crime cases available.\n");
        return root;
    }

    printf("\nAvailable Case IDs: ");
    showAvailableCaseIDs(root);
    printf("\n");

    if (!readInt("Enter Case ID to delete: ", &id))
        return root;

    if (searchCase(root, id) == NULL)
    {
        printf("\nCase not found!\n");
        return root;
    }

    root = deleteCase(root, id);

    printf("\nCase deleted successfully!\n");

    return root;
}


/* =========================================================
   GRAPH FUNCTIONS
   ========================================================= */


/* Add Relationship */

void addRelationship()
{
    int id1, id2;
    int index1, index2;

    if (suspectCount < 2)
    {
        printf("\nAt least two suspects are required to add a relationship.\n");
        return;
    }

    showAvailableSuspectIDs();

    if (!readInt("\nEnter First Suspect ID: ", &id1))
        return;

    if (!readInt("Enter Second Suspect ID: ", &id2))
        return;

    index1 = getSuspectIndex(id1);
    index2 = getSuspectIndex(id2);

    if (index1 == -1 || index2 == -1)
    {
        printf("\nOne or both suspects do not exist!\n");
        return;
    }

    if (index1 == index2)
    {
        printf("\nA suspect cannot have a relationship with himself!\n");
        return;
    }

    if (graph.adj[index1][index2] == 1)
    {
        printf("\nWarning: These suspects are already connected.\n");
        return;
    }

    graph.adj[index1][index2] = 1;
    graph.adj[index2][index1] = 1;

    printf("\nRelationship added successfully!\n");
}


/* Show Relationships */

void showRelationships()
{
    int id;
    int index;
    int i;
    int found = 0;

    if (suspectCount == 0)
    {
        printf("\nNo suspects available. Add suspects first.\n");
        return;
    }

    showAvailableSuspectIDs();

    if (!readInt("\nEnter Suspect ID: ", &id))
        return;

    index = getSuspectIndex(id);

    if (index == -1)
    {
        printf("\nSuspect not found!\n");
        return;
    }

    printf("\nRelationships of Suspect %d:\n", id);

    for (i = 0; i < suspectCount; i++)
    {
        if (graph.adj[index][i] == 1)
        {
            printf(" -> Suspect ID: %d\n", suspectIDs[i]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No relationships found.\n");
    }
}


/* BFS */

void BFS()
{
    int startID;
    int startIndex;
    int queue[MAX_SUSPECTS];
    int visited[MAX_SUSPECTS] = {0};

    int front = 0;
    int rear = 0;

    int current;
    int i;

    if (suspectCount == 0)
    {
        printf("\nNo suspects available. Add suspects first.\n");
        return;
    }

    showAvailableSuspectIDs();

    if (!readInt("\nEnter Starting Suspect ID: ", &startID))
        return;

    startIndex = getSuspectIndex(startID);

    if (startIndex == -1)
    {
        printf("\nSuspect not found!\n");
        return;
    }

    queue[rear++] = startIndex;
    visited[startIndex] = 1;

    printf("\nBFS Investigation Order:\n");

    while (front < rear)
    {
        current = queue[front++];

        printf("%d ", suspectIDs[current]);

        for (i = 0; i < suspectCount; i++)
        {
            if (graph.adj[current][i] == 1 &&
                visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    printf("\n");
}


/* DFS Helper */

void DFSUtil(int index, int visited[])
{
    int i;

    visited[index] = 1;

    printf("%d ", suspectIDs[index]);

    for (i = 0; i < suspectCount; i++)
    {
        if (graph.adj[index][i] == 1 &&
            visited[i] == 0)
        {
            DFSUtil(i, visited);
        }
    }
}


/* DFS */

void DFS()
{
    int startID;
    int startIndex;

    int visited[MAX_SUSPECTS] = {0};

    if (suspectCount == 0)
    {
        printf("\nNo suspects available. Add suspects first.\n");
        return;
    }

    showAvailableSuspectIDs();

    if (!readInt("\nEnter Starting Suspect ID: ", &startID))
        return;

    startIndex = getSuspectIndex(startID);

    if (startIndex == -1)
    {
        printf("\nSuspect not found!\n");
        return;
    }

    printf("\nDFS Investigation Order:\n");

    DFSUtil(startIndex, visited);

    printf("\n");
}


/* Display Graph */

void displayGraph()
{
    int i, j;
    int found;

    if (suspectCount == 0)
    {
        printf("\nNo suspects available in graph.\n");
        return;
    }

    printf("\n=========== INVESTIGATION GRAPH ===========\n");

    for (i = 0; i < suspectCount; i++)
    {
        printf("\nSuspect %d -> ", suspectIDs[i]);

        found = 0;

        for (j = 0; j < suspectCount; j++)
        {
            if (graph.adj[i][j] == 1)
            {
                printf("%d ", suspectIDs[j]);
                found = 1;
            }
        }

        if (!found)
            printf("No connections");
    }

    printf("\n");
}


/* =========================================================
   FILE HANDLING - SUSPECTS
   ========================================================= */

void saveSuspects()
{
    FILE *file;
    int i;
    Suspect *current;

    file = fopen("suspects.txt", "w");

    if (file == NULL)
    {
        printf("\nError opening suspect file!\n");
        return;
    }

    for (i = 0; i < HASH_SIZE; i++)
    {
        current = hashTable[i];

        while (current != NULL)
        {
            fprintf(file,
                    "%d|%s|%d|%s|%s|%s\n",
                    current->id,
                    current->name,
                    current->age,
                    current->gender,
                    current->crime,
                    current->status);

            current = current->next;
        }
    }

    fclose(file);

    printf("\nSuspect data saved successfully!\n");
}


/* Load Suspects */

void loadSuspects()
{
    FILE *file;
    Suspect *newSuspect;
    int index;

    file = fopen("suspects.txt", "r");

    if (file == NULL)
        return;

    while (1)
    {
        newSuspect = (Suspect *)malloc(sizeof(Suspect));

        if (newSuspect == NULL)
            break;

        if (fscanf(file,
                   "%d|%49[^|]|%d|%14[^|]|%99[^|]|%29[^\n]\n",
                   &newSuspect->id,
                   newSuspect->name,
                   &newSuspect->age,
                   newSuspect->gender,
                   newSuspect->crime,
                   newSuspect->status) != 6)
        {
            free(newSuspect);
            break;
        }

        index = hashFunction(newSuspect->id);

        newSuspect->next = hashTable[index];
        hashTable[index] = newSuspect;

        addSuspectToGraph(newSuspect->id);
    }

    fclose(file);
}


/* =========================================================
   FILE HANDLING - CASES
   ========================================================= */

void saveCases(CaseNode *root, FILE *file)
{
    if (root == NULL)
        return;

    saveCases(root->left, file);

    fprintf(file,
            "%d|%s|%s|%s|%s\n",
            root->caseID,
            root->crimeType,
            root->location,
            root->date,
            root->status);

    saveCases(root->right, file);
}


/* Save Cases */

void saveAllCases(CaseNode *root)
{
    FILE *file;

    file = fopen("cases.txt", "w");

    if (file == NULL)
    {
        printf("\nError opening case file!\n");
        return;
    }

    saveCases(root, file);

    fclose(file);

    printf("\nCase data saved successfully!\n");
}


/* Load Cases */

CaseNode *loadCases(CaseNode *root)
{
    FILE *file;
    CaseNode *newNode;

    file = fopen("cases.txt", "r");

    if (file == NULL)
        return root;

    while (1)
    {
        newNode = (CaseNode *)malloc(sizeof(CaseNode));

        if (newNode == NULL)
            break;

        if (fscanf(file,
                   "%d|%49[^|]|%99[^|]|%19[^|]|%29[^\n]\n",
                   &newNode->caseID,
                   newNode->crimeType,
                   newNode->location,
                   newNode->date,
                   newNode->status) != 5)
        {
            free(newNode);
            break;
        }

        newNode->left = NULL;
        newNode->right = NULL;

        root = insertCase(root, newNode);
    }

    fclose(file);

    return root;
}


/* =========================================================
   FILE HANDLING - GRAPH
   ========================================================= */

void saveGraph()
{
    FILE *file;
    int i, j;

    file = fopen("relationships.txt", "w");

    if (file == NULL)
    {
        printf("\nError opening relationship file!\n");
        return;
    }

    for (i = 0; i < suspectCount; i++)
    {
        for (j = i + 1; j < suspectCount; j++)
        {
            if (graph.adj[i][j] == 1)
            {
                fprintf(file,
                        "%d %d\n",
                        suspectIDs[i],
                        suspectIDs[j]);
            }
        }
    }

    fclose(file);

    printf("\nRelationship data saved successfully!\n");
}


/* Load Graph */

void loadGraph()
{
    FILE *file;
    int id1, id2;
    int index1, index2;

    file = fopen("relationships.txt", "r");

    if (file == NULL)
        return;

    while (fscanf(file, "%d %d", &id1, &id2) == 2)
    {
        index1 = getSuspectIndex(id1);
        index2 = getSuspectIndex(id2);

        if (index1 != -1 && index2 != -1)
        {
            graph.adj[index1][index2] = 1;
            graph.adj[index2][index1] = 1;
        }
    }

    fclose(file);
}


void addDefaultSuspect(int id, const char *name, int age, const char *gender,
                       const char *crime, const char *status)
{
    Suspect *suspect = (Suspect *)malloc(sizeof(Suspect));
    int index;

    if (suspect == NULL)
        return;

    suspect->id = id;
    suspect->age = age;
    strcpy(suspect->name, name);
    strcpy(suspect->gender, gender);
    strcpy(suspect->crime, crime);
    strcpy(suspect->status, status);

    index = hashFunction(id);
    suspect->next = hashTable[index];
    hashTable[index] = suspect;
    addSuspectToGraph(id);
}


CaseNode *addDefaultCase(CaseNode *root, int id, const char *crimeType,
                         const char *location, const char *date,
                         const char *status)
{
    CaseNode *caseNode = (CaseNode *)malloc(sizeof(CaseNode));

    if (caseNode == NULL)
        return root;

    caseNode->caseID = id;
    strcpy(caseNode->crimeType, crimeType);
    strcpy(caseNode->location, location);
    strcpy(caseNode->date, date);
    strcpy(caseNode->status, status);
    caseNode->left = NULL;
    caseNode->right = NULL;

    return insertCase(root, caseNode);
}


CaseNode *seedDefaultData(CaseNode *caseRoot)
{
    if (suspectCount != 0 || caseRoot != NULL)
        return caseRoot;

    addDefaultSuspect(101, "Rahim Ahmed", 32, "Male", "Robbery", "Under Investigation");
    addDefaultSuspect(102, "Karim Hasan", 28, "Male", "Cyber Fraud", "Wanted");
    addDefaultSuspect(103, "Nusrat Jahan", 26, "Female", "Identity Theft", "Arrested");
    addDefaultSuspect(104, "Sadia Islam", 35, "Female", "Money Laundering", "Under Investigation");
    addDefaultSuspect(105, "Imran Hossain", 40, "Male", "Illegal Arms Possession", "On Bail");

    caseRoot = addDefaultCase(caseRoot, 1001, "Armed Robbery", "Dhanmondi, Dhaka", "2026-07-12", "Open");
    caseRoot = addDefaultCase(caseRoot, 1002, "Cyber Fraud", "Gulshan, Dhaka", "2026-07-18", "Under Investigation");
    caseRoot = addDefaultCase(caseRoot, 1003, "Identity Theft", "Uttara, Dhaka", "2026-08-01", "Open");
    caseRoot = addDefaultCase(caseRoot, 1004, "Money Laundering", "Motijheel, Dhaka", "2026-08-09", "Pending Review");
    caseRoot = addDefaultCase(caseRoot, 1005, "Illegal Arms Possession", "Mirpur, Dhaka", "2026-08-15", "Open");

    graph.adj[0][1] = graph.adj[1][0] = 1;
    graph.adj[1][2] = graph.adj[2][1] = 1;
    graph.adj[1][3] = graph.adj[3][1] = 1;
    graph.adj[3][4] = graph.adj[4][3] = 1;

    printf("\nDefault sample data has been loaded.\n");
    return caseRoot;
}

int countCases(CaseNode *root)
{
    if (root == NULL)
        return 0;

    return 1 + countCases(root->left) + countCases(root->right);
}

int countRelationships()
{
    int i, j;
    int total = 0;

    for (i = 0; i < suspectCount; i++)
    {
        for (j = i + 1; j < suspectCount; j++)
        {
            if (graph.adj[i][j] == 1)
            {
                total++;
            }
        }
    }

    return total;
}

void showStartupDataSummary(CaseNode *caseRoot)
{
    int caseCount = countCases(caseRoot);
    int relationshipCount = countRelationships();

    printf("\nStartup Data Check:\n");
    printf("Suspects loaded      : %d\n", suspectCount);
    printf("Cases loaded         : %d\n", caseCount);
    printf("Relationships loaded : %d\n", relationshipCount);

    if (suspectCount == 0 && caseCount == 0 && relationshipCount == 0)
    {
        printf("No saved/sample data found. Add records to start building data.\n");
    }
}


/* =========================================================
   INITIALIZATION
   ========================================================= */

void initializeSystem()
{
    int i, j;

    suspectCount = 0;

    for (i = 0; i < HASH_SIZE; i++)
    {
        hashTable[i] = NULL;
    }

    graph.count = 0;

    for (i = 0; i < MAX_SUSPECTS; i++)
    {
        suspectIDs[i] = 0;

        for (j = 0; j < MAX_SUSPECTS; j++)
        {
            graph.adj[i][j] = 0;
        }
    }
}


/* =========================================================
   MAIN MENU
   ========================================================= */

void displayMenu()
{
    printf("\n\n");
    printf("===============================================\n");
    printf("     CRIME RECORD AND INVESTIGATION SYSTEM\n");
    printf("===============================================\n");

    printf("\n----- SUSPECT MANAGEMENT -----\n");
    printf("1.  Add Suspect\n");
    printf("2.  Search Suspect\n");
    printf("3.  Update Suspect\n");
    printf("4.  Delete Suspect\n");
    printf("5.  Display All Suspects\n");

    printf("\n----- CRIME CASE MANAGEMENT -----\n");
    printf("6.  Add Crime Case\n");
    printf("7.  Search Crime Case\n");
    printf("8.  Delete Crime Case\n");
    printf("9.  Display All Crime Cases\n");

    printf("\n----- INVESTIGATION GRAPH -----\n");
    printf("10. Add Suspect Relationship\n");
    printf("11. Show Suspect Relationships\n");
    printf("12. Display Investigation Graph\n");
    printf("13. BFS Investigation\n");
    printf("14. DFS Investigation\n");

    printf("\n----- FILE MANAGEMENT -----\n");
    printf("15. Save All Data\n");
    printf("16. Reload All Data\n");

    printf("\n0. Exit\n");

    printf("\nEnter your choice: ");
}


/* =========================================================
   FREE MEMORY
   ========================================================= */

void freeSuspects()
{
    int i;
    Suspect *current;
    Suspect *temp;

    for (i = 0; i < HASH_SIZE; i++)
    {
        current = hashTable[i];

        while (current != NULL)
        {
            temp = current;
            current = current->next;
            free(temp);
        }

        hashTable[i] = NULL;
    }
}


void freeCases(CaseNode *root)
{
    if (root == NULL)
        return;

    freeCases(root->left);
    freeCases(root->right);

    free(root);
}


CaseNode *reloadAllData(CaseNode *caseRoot)
{
    freeSuspects();
    freeCases(caseRoot);

    caseRoot = NULL;

    initializeSystem();

    loadSuspects();
    caseRoot = loadCases(caseRoot);
    loadGraph();
    caseRoot = seedDefaultData(caseRoot);

    printf("\nAll data reloaded from files.\n");
    showStartupDataSummary(caseRoot);

    return caseRoot;
}


/* =========================================================
   MAIN FUNCTION
   ========================================================= */

int main()
{
    int choice;

    CaseNode *caseRoot = NULL;

    initializeSystem();

    /* Load previously saved data */

    loadSuspects();

    caseRoot = loadCases(caseRoot);

    loadGraph();
    caseRoot = seedDefaultData(caseRoot);

    showStartupDataSummary(caseRoot);

    printf("\n===============================================\n");
    printf(" Welcome to Crime Record and Investigation System\n");
    printf("===============================================\n");

    do
    {
        displayMenu();

        if (!readInt(NULL, &choice))
        {
            choice = -1;
        }

        switch (choice)
        {
            /* Suspect Management */

            case 1:
                insertSuspect();
                break;

            case 2:
                searchSuspectMenu();
                break;

            case 3:
                updateSuspect();
                break;

            case 4:
                deleteSuspect();
                break;

            case 5:
                displaySuspects();
                break;


            /* Case Management */

            case 6:
                caseRoot = addCaseMenu(caseRoot);
                break;

            case 7:
                searchCaseMenu(caseRoot);
                break;

            case 8:
                caseRoot = deleteCaseMenu(caseRoot);
                break;

            case 9:

                if (caseRoot == NULL)
                {
                    printf("\nNo crime cases available.\n");
                }
                else
                {
                    printf("\n========== ALL CRIME CASES ==========\n");
                    inorderCases(caseRoot);
                }

                break;


            /* Graph */

            case 10:
                addRelationship();
                break;

            case 11:
                showRelationships();
                break;

            case 12:
                displayGraph();
                break;

            case 13:
                BFS();
                break;

            case 14:
                DFS();
                break;


            /* File */

            case 15:

                saveSuspects();
                saveAllCases(caseRoot);
                saveGraph();

                printf("\nAll data saved successfully!\n");

                break;

            case 16:
                caseRoot = reloadAllData(caseRoot);
                break;


            /* Exit */

            case 0:

                saveSuspects();
                saveAllCases(caseRoot);
                saveGraph();

                freeSuspects();
                freeCases(caseRoot);

                printf("\nThank you for using the system!\n");

                break;


            default:

                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}
