#include <iostream>
#include <string>

using namespace std;

struct Shipment {
    int shipmentID;
    string itemName;
    string zoneLocation;
    int quantity;
};

struct ScanLog {
    int shipmentID;
    string itemName;
    string action;
};

const int MAX_STACK = 20;
ScanLog scanStack[MAX_STACK];
int top = -1;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == MAX_STACK - 1;
}

int stackSize() {
    return top + 1;
}

void pushScan(int id, string item, string action) {
    if (isStackFull()) {
        cout << "[Stack Overflow] Scan history is full! Cannot log new scan.\n";
        return;
    }
    top++;
    scanStack[top].shipmentID = id;
    scanStack[top].itemName = item;
    scanStack[top].action = action;
}

ScanLog popScan() {
    ScanLog emptyLog = {-1, "", ""};
    if (isStackEmpty()) {
        cout << "[Stack Underflow] No recent scans to pop.\n";
        return emptyLog;
    }
    ScanLog popped = scanStack[top];
    top--;
    return popped;
}

ScanLog peekScan() {
    ScanLog emptyLog = {-1, "", ""};
    if (isStackEmpty()) {
        cout << "Scan stack is empty!\n";
        return emptyLog;
    }
    return scanStack[top];
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "Recent receiving scans stack is empty.\n";
        return;
    }
    cout << "\n--- Recent Receiving Scans (Top to Bottom - LIFO) ---\n";
    for (int i = top; i >= 0; i--) {
        cout << "Shipment ID: " << scanStack[i].shipmentID
             << " | Item: " << scanStack[i].itemName
             << " | Action: " << scanStack[i].action << "\n";
    }
    cout << "Total Scans in Stack: " << stackSize() << "/" << MAX_STACK << "\n";
}

const int MAX_QUEUE = 20;
Shipment palletQueue[MAX_QUEUE];
int front = -1, rear = -1;

bool isQueueEmpty() {
    return front == -1;
}

bool isQueueFull() {
    return (rear + 1) % MAX_QUEUE == front;
}

int queueSize() {
    if (isQueueEmpty()) {
        return 0;
    }
    if (rear >= front) {
        return rear - front + 1;
    }
    return MAX_QUEUE - front + rear + 1;
}

bool existsInQueue(int id) {
    if (isQueueEmpty()) {
        return false;
    }
    int i = front;
    while (true) {
        if (palletQueue[i].shipmentID == id) {
            return true;
        }
        if (i == rear) {
            break;
        }
        i = (i + 1) % MAX_QUEUE;
    }
    return false;
}

void enqueuePallet(Shipment s) {
    if (isQueueFull()) {
        cout << "[Queue Overflow] Receiving dock queue is full!\n";
        return;
    }
    if (front == -1) {
        front = 0;
        rear = 0;
    } else {
        rear = (rear + 1) % MAX_QUEUE;
    }
    palletQueue[rear] = s;
    cout << "Pallet (Shipment ID: " << s.shipmentID << ") added to incoming dock queue.\n";
}

Shipment dequeuePallet() {
    Shipment emptyShipment = {-1, "", "", 0};
    if (isQueueEmpty()) {
        cout << "[Queue Underflow] No incoming pallets waiting in line.\n";
        return emptyShipment;
    }
    Shipment served = palletQueue[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front = (front + 1) % MAX_QUEUE;
    }
    return served;
}

Shipment peekPallet() {
    Shipment emptyShipment = {-1, "", "", 0};
    if (isQueueEmpty()) {
        cout << "Incoming pallet queue is empty.\n";
        return emptyShipment;
    }
    return palletQueue[front];
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "Incoming pallet queue is empty.\n";
        return;
    }
    cout << "\n--- Incoming Pallets Waiting at Dock (Front to Rear - FIFO) ---\n";
    int i = front;
    while (true) {
        cout << "Shipment ID: " << palletQueue[i].shipmentID
             << " | Item: " << palletQueue[i].itemName
             << " | Qty: " << palletQueue[i].quantity << "\n";
        if (i == rear) {
            break;
        }
        i = (i + 1) % MAX_QUEUE;
    }
    cout << "Total Pallets Waiting: " << queueSize() << "/" << MAX_QUEUE << "\n";
}

struct StockNode {
    Shipment data;
    StockNode* next;
};

StockNode* head = NULL;

bool isListEmpty() {
    return head == NULL;
}

int listSize() {
    int count = 0;
    StockNode* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void insertStock(Shipment s) {
    StockNode* newNode = new StockNode;
    newNode->data = s;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        StockNode* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

StockNode* searchStock(int id) {
    StockNode* temp = head;
    while (temp != NULL) {
        if (temp->data.shipmentID == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

bool deleteStock(int id) {
    if (head == NULL) {
        return false;
    }

    if (head->data.shipmentID == id) {
        StockNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    StockNode* prev = head;
    StockNode* curr = head->next;
    while (curr != NULL && curr->data.shipmentID != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        return false;
    }

    prev->next = curr->next;
    delete curr;
    return true;
}

void displayStockList() {
    if (isListEmpty()) {
        cout << "Stock location linked list is empty.\n";
        return;
    }
    cout << "\n--- Warehouse Stock Location Records (Linked List Traversal) ---\n";
    StockNode* temp = head;
    while (temp != NULL) {
        cout << "[ID: " << temp->data.shipmentID
             << " | Item: " << temp->data.itemName
             << " | Zone: " << temp->data.zoneLocation
             << " | Qty: " << temp->data.quantity << "] -> ";
        temp = temp->next;
    }
    cout << "NULL\n";
    cout << "Total Stock Records: " << listSize() << "\n";
}

struct BSTNode {
    Shipment data;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* root = NULL;

BSTNode* createBSTNode(Shipment s) {
    BSTNode* newNode = new BSTNode;
    newNode->data = s;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BSTNode* insertBST(BSTNode* node, Shipment s, bool& inserted) {
    if (node == NULL) {
        inserted = true;
        return createBSTNode(s);
    }
    if (s.shipmentID < node->data.shipmentID) {
        node->left = insertBST(node->left, s, inserted);
    } else if (s.shipmentID > node->data.shipmentID) {
        node->right = insertBST(node->right, s, inserted);
    } else {
        inserted = false;
    }
    return node;
}

BSTNode* searchBST(BSTNode* node, int id) {
    if (node == NULL || node->data.shipmentID == id) {
        return node;
    }
    if (id < node->data.shipmentID) {
        return searchBST(node->left, id);
    }
    return searchBST(node->right, id);
}

BSTNode* getSuccessor(BSTNode* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

BSTNode* deleteBST(BSTNode* node, int id) {
    if (node == NULL) {
        return NULL;
    }

    if (id < node->data.shipmentID) {
        node->left = deleteBST(node->left, id);
    } else if (id > node->data.shipmentID) {
        node->right = deleteBST(node->right, id);
    } else {
        if (node->left == NULL) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        BSTNode* succ = getSuccessor(node);
        node->data = succ->data;
        node->right = deleteBST(node->right, succ->data.shipmentID);
    }
    return node;
}

void inorderBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    inorderBST(node->left);
    cout << "ID: " << node->data.shipmentID
         << " | Item: " << node->data.itemName
         << " | Zone: " << node->data.zoneLocation
         << " | Qty: " << node->data.quantity << "\n";
    inorderBST(node->right);
}

void preorderBST(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    cout << "ID: " << node->data.shipmentID
         << " | Item: " << node->data.itemName
         << " | Zone: " << node->data.zoneLocation
         << " | Qty: " << node->data.quantity << "\n";
    preorderBST(node->left);
    preorderBST(node->right);
}

void bubbleSortByID(Shipment arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].shipmentID > arr[j + 1].shipmentID) {
                Shipment temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSortByQuantity(Shipment arr[], int n) {
    for (int i = 1; i < n; i++) {
        Shipment key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].quantity > key.quantity) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int binarySearchByID(Shipment arr[], int n, int targetID) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (arr[mid].shipmentID == targetID) {
            return mid;
        } else if (arr[mid].shipmentID < targetID) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int getValidInt(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter numbers only.\n";
        } else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}

int main() {
    int choice;

    do {
        cout << "\n======================================================\n";
        cout << "   WAREHOUSE RECEIVING DOCK MANAGEMENT SYSTEM (CS212) \n";
        cout << "======================================================\n";
        cout << "1.  Receive Incoming Pallet into Queue (Enqueue)\n";
        cout << "2.  Process Next Pallet from Queue -> Store in Stock\n";
        cout << "3.  Direct Add Shipment to Stock (Linked List + BST)\n";
        cout << "4.  Search Shipment by ID (BST Lookup)\n";
        cout << "5.  Update Shipment Zone / Quantity (Sync List & BST)\n";
        cout << "6.  Delete Shipment Record (Sync List & BST)\n";
        cout << "7.  Display All Stock Records (Linked List Traversal)\n";
        cout << "8.  Display BST Traversals (Inorder & Preorder)\n";
        cout << "9.  Undo Last Receiving Scan (Stack Pop & Rollback)\n";
        cout << "10. View Queue & Stack Status (Front, Top, Size, Full)\n";
        cout << "11. Sort Stock & Run Binary Search (Algorithms)\n";
        cout << "0.  Exit\n";
        cout << "------------------------------------------------------\n";

        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: {
                if (isQueueFull()) {
                    cout << "Cannot receive pallet: Incoming Queue is FULL!\n";
                    break;
                }
                Shipment s;
                s.shipmentID = getValidInt("Enter unique Shipment ID (> 0): ");
                if (s.shipmentID <= 0) {
                    cout << "Error: Shipment ID must be positive.\n";
                    break;
                }
                if (searchBST(root, s.shipmentID) != NULL || existsInQueue(s.shipmentID)) {
                    cout << "Error: Duplicate Shipment ID! Already exists in stock or queue.\n";
                    break;
                }
                cout << "Enter Item Name: ";
                getline(cin, s.itemName);
                s.quantity = getValidInt("Enter Quantity (> 0): ");
                if (s.quantity <= 0) {
                    cout << "Error: Quantity must be greater than 0.\n";
                    break;
                }
                s.zoneLocation = "UNASSIGNED";
                enqueuePallet(s);
                break;
            }

            case 2: {
                if (isQueueEmpty()) {
                    cout << "No incoming pallets in the queue to process.\n";
                    break;
                }
                Shipment nextPallet = dequeuePallet();
                cout << "Processing Pallet -> ID: " << nextPallet.shipmentID
                     << " | Item: " << nextPallet.itemName
                     << " | Qty: " << nextPallet.quantity << "\n";
                cout << "Assign Warehouse Zone Location (e.g., Zone-A1): ";
                getline(cin, nextPallet.zoneLocation);

                bool inserted = false;
                root = insertBST(root, nextPallet, inserted);
                if (inserted) {
                    insertStock(nextPallet);
                    pushScan(nextPallet.shipmentID, nextPallet.itemName, "STORED");
                    cout << "Shipment stored in Linked List, indexed in BST, and logged in Stack!\n";
                } else {
                    cout << "Error: Duplicate ID detected in BST.\n";
                }
                break;
            }

            case 3: {
                Shipment s;
                s.shipmentID = getValidInt("Enter unique Shipment ID (> 0): ");
                if (s.shipmentID <= 0) {
                    cout << "Error: Shipment ID must be positive.\n";
                    break;
                }
                if (searchBST(root, s.shipmentID) != NULL || existsInQueue(s.shipmentID)) {
                    cout << "Error: Duplicate Shipment ID! Operation cancelled.\n";
                    break;
                }
                cout << "Enter Item Name: ";
                getline(cin, s.itemName);
                cout << "Enter Warehouse Zone Location (e.g., Zone-B2): ";
                getline(cin, s.zoneLocation);
                s.quantity = getValidInt("Enter Quantity (> 0): ");
                if (s.quantity <= 0) {
                    cout << "Error: Quantity must be positive.\n";
                    break;
                }

                bool inserted = false;
                root = insertBST(root, s, inserted);
                if (inserted) {
                    insertStock(s);
                    pushScan(s.shipmentID, s.itemName, "STORED");
                    cout << "Shipment added directly to Linked List, BST, and Stack!\n";
                }
                break;
            }

            case 4: {
                if (root == NULL) {
                    cout << "BST is empty! No shipments to search.\n";
                    break;
                }
                int id = getValidInt("Enter Shipment ID to search in BST: ");
                BSTNode* found = searchBST(root, id);
                if (found != NULL) {
                    cout << "\n[Shipment Found in BST]\n";
                    cout << "Shipment ID : " << found->data.shipmentID << "\n";
                    cout << "Item Name   : " << found->data.itemName << "\n";
                    cout << "Zone        : " << found->data.zoneLocation << "\n";
                    cout << "Quantity    : " << found->data.quantity << "\n";
                } else {
                    cout << "Shipment ID " << id << " not found in BST.\n";
                }
                break;
            }

            case 5: {
                if (isListEmpty()) {
                    cout << "Stock is empty! Nothing to update.\n";
                    break;
                }
                int id = getValidInt("Enter Shipment ID to update: ");
                StockNode* listNode = searchStock(id);
                BSTNode* bstNode = searchBST(root, id);

                if (listNode == NULL || bstNode == NULL) {
                    cout << "Shipment ID " << id << " does not exist.\n";
                    break;
                }

                string newZone;
                cout << "Current Zone: " << listNode->data.zoneLocation << " | Enter New Zone: ";
                getline(cin, newZone);
                int newQty = getValidInt("Current Qty: " + to_string(listNode->data.quantity) + " | Enter New Qty (> 0): ");
                if (newQty <= 0) {
                    cout << "Error: Quantity must be greater than 0.\n";
                    break;
                }

                listNode->data.zoneLocation = newZone;
                listNode->data.quantity = newQty;
                bstNode->data.zoneLocation = newZone;
                bstNode->data.quantity = newQty;

                pushScan(id, listNode->data.itemName, "UPDATED");
                cout << "Shipment updated and synchronized across Linked List, BST, and Stack!\n";
                break;
            }

            case 6: {
                if (isListEmpty()) {
                    cout << "Stock is empty! Nothing to delete.\n";
                    break;
                }
                int id = getValidInt("Enter Shipment ID to delete: ");
                StockNode* target = searchStock(id);
                if (target == NULL) {
                    cout << "Shipment ID " << id << " not found.\n";
                    break;
                }

                string deletedItemName = target->data.itemName;
                deleteStock(id);
                root = deleteBST(root, id);
                pushScan(id, deletedItemName, "DELETED");
                cout << "Shipment ID " << id << " deleted from both Linked List and BST!\n";
                break;
            }

            case 7: {
                displayStockList();
                break;
            }

            case 8: {
                if (root == NULL) {
                    cout << "BST is empty!\n";
                    break;
                }
                cout << "\n--- BST Inorder Traversal (Sorted by Shipment ID) ---\n";
                inorderBST(root);
                cout << "\n--- BST Preorder Traversal (Root -> Left -> Right) ---\n";
                preorderBST(root);
                break;
            }

            case 9: {
                if (isStackEmpty()) {
                    cout << "No recent receiving scans in Stack to undo!\n";
                    break;
                }
                ScanLog lastScan = popScan();
                cout << "Popped Scan -> Shipment ID: " << lastScan.shipmentID
                     << " | Item: " << lastScan.itemName
                     << " | Action: " << lastScan.action << "\n";

                if (lastScan.action == "STORED") {
                    if (searchStock(lastScan.shipmentID) != NULL) {
                        deleteStock(lastScan.shipmentID);
                        root = deleteBST(root, lastScan.shipmentID);
                        cout << "Undo Complete: Shipment ID " << lastScan.shipmentID
                             << " removed from Linked List and BST!\n";
                    } else {
                        cout << "Note: Shipment was already removed previously.\n";
                    }
                } else {
                    cout << "Scan log entry popped from Stack history.\n";
                }
                break;
            }

            case 10: {
                displayQueue();
                if (!isQueueEmpty()) {
                    Shipment f = peekPallet();
                    cout << "Front Pallet in Queue -> ID: " << f.shipmentID << " (" << f.itemName << ")\n";
                }
                cout << "Queue Empty? " << (isQueueEmpty() ? "Yes" : "No")
                     << " | Queue Full? " << (isQueueFull() ? "Yes" : "No") << "\n";

                displayStack();
                if (!isStackEmpty()) {
                    ScanLog t = peekScan();
                    cout << "Top Scan in Stack -> ID: " << t.shipmentID << " (" << t.action << ")\n";
                }
                cout << "Stack Empty? " << (isStackEmpty() ? "Yes" : "No")
                     << " | Stack Full? " << (isStackFull() ? "Yes" : "No") << "\n";
                break;
            }

            case 11: {
                int count = listSize();
                if (count == 0) {
                    cout << "Stock is empty! Add shipments first to sort/search.\n";
                    break;
                }

                Shipment arr[100];
                StockNode* temp = head;
                int idx = 0;
                while (temp != NULL && idx < 100) {
                    arr[idx] = temp->data;
                    idx++;
                    temp = temp->next;
                }

                cout << "\n1. Sort by Quantity (Insertion Sort)\n";
                cout << "2. Sort by Shipment ID (Bubble Sort) + Binary Search\n";
                int subChoice = getValidInt("Choose algorithm option: ");

                if (subChoice == 1) {
                    insertionSortByQuantity(arr, idx);
                    cout << "\n--- Shipments Sorted by Quantity (Ascending - Insertion Sort) ---\n";
                    for (int i = 0; i < idx; i++) {
                        cout << "Qty: " << arr[i].quantity
                             << " | ID: " << arr[i].shipmentID
                             << " | Item: " << arr[i].itemName
                             << " | Zone: " << arr[i].zoneLocation << "\n";
                    }
                } else if (subChoice == 2) {
                    bubbleSortByID(arr, idx);
                    cout << "\n--- Shipments Sorted by ID (Ascending - Bubble Sort) ---\n";
                    for (int i = 0; i < idx; i++) {
                        cout << "ID: " << arr[i].shipmentID
                             << " | Item: " << arr[i].itemName
                             << " | Zone: " << arr[i].zoneLocation
                             << " | Qty: " << arr[i].quantity << "\n";
                    }
                    int targetID = getValidInt("\nEnter Shipment ID to find via Binary Search: ");
                    int pos = binarySearchByID(arr, idx, targetID);
                    if (pos != -1) {
                        cout << "Binary Search Found at index " << pos
                             << " -> Item: " << arr[pos].itemName
                             << ", Zone: " << arr[pos].zoneLocation
                             << ", Qty: " << arr[pos].quantity << "\n";
                    } else {
                        cout << "Binary Search: Shipment ID " << targetID << " not found.\n";
                    }
                } else {
                    cout << "Invalid algorithm choice.\n";
                }
                break;
            }

            case 0:
                cout << "Exiting Warehouse Receiving Dock System. Goodbye!\n";
                break;

            default:
                cout << "Invalid Choice! Please select a valid option from the menu.\n";
        }
    } while (choice != 0);

    return 0;
}
