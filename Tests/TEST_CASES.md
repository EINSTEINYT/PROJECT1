# Tests

Run from the project root after building. In Bash, use `./warehouse < Tests/inputs/T01.txt`. In PowerShell, use `Get-Content Tests/inputs/T01.txt | .\warehouse.exe`.

All seven replays ended normally and matched the output checks below.

| Case | Scenario | Input summary | Verified output |
| --- | --- | --- | --- |
| T01 | Empty structures | 2 / 4 / 7 / 9 / 0 | No incoming pallets in the queue to process.<br>BST is empty! No shipments to search.<br>Stock location linked list is empty.<br>No recent receiving scans in Stack to undo! |
| T02 | FIFO, receiving and LIFO rollback | Enqueue 7 and 3, process two, search 7, undo, list stock | Processing Pallet -> ID: 7<br>Processing Pallet -> ID: 3<br>[Shipment Found in BST]<br>Undo Complete: Shipment ID 3 removed from Linked List and BST!<br>Total Stock Records: 1 |
| T03 | Update and delete | Add 4, update to Zone-C and quantity 12, search, delete, display | Shipment updated and synchronized<br>Zone        : Zone-C<br>Quantity    : 12<br>Shipment ID 4 deleted from both Linked List and BST!<br>Stock location linked list is empty. |
| T04 | Duplicate and invalid input | Invalid menu text, enqueue 7, retry 7, enter option 77 | Invalid input! Please enter numbers only.<br>Error: Duplicate Shipment ID!<br>Invalid Choice! |
| T05 | BST and sorting | Add 9, 4, 12, sort by quantity and ID, find 4, delete root 9 | BST Inorder Traversal<br>BST Preorder Traversal<br>Qty: 2 \| ID: 4<br>Qty: 3 \| ID: 12<br>Qty: 7 \| ID: 9<br>Shipments Sorted by ID<br>Binary Search Found at index 0<br>Shipment ID 9 deleted<br>ID: 4 \| Item: Item 4<br>ID: 12 \| Item: Item 12 |
| T06 | Queue capacity and wraparound | Fill 20 slots, try to add another, process one, refill | Cannot receive pallet: Incoming Queue is FULL!<br>Processing Pallet -> ID: 1<br>Pallet (Shipment ID: 21) added<br>Total Pallets Waiting: 20/20<br>Front Pallet in Queue -> ID: 2 |
| T07 | Stack capacity | Direct-add 21 records and check full status | [Stack Overflow] Scan history is full!<br>Total Scans in Stack: 20/20<br>Total Stock Records: 21 |
