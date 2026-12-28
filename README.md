# Food Order System in C++ using Stack and Priority Queue

A console-based food ordering system with customer IDs and live order tracking, built as a Data Structures mini project (CS25C08).

## Problem
In restaurants, orders are often served out of turn, items added by mistake are hard to remove, VIP orders cannot be given priority, and customers cannot know whether their food is still waiting, on the way, or delivered.

## Solution
| Feature | Data structure | Why |
|---|---|---|
| Cart (add and undo item) | Stack (LIFO) | The last item added is removed first, so undo is one pop |
| Order handling | Priority Queue | VIP orders are served first; equal priority is first come, first served |
| Order records and tracking | Vector | Stores every order so its status can be tracked by customer ID |

## Features
- Heading screen with a live count of waiting, out for delivery and delivered orders
- Takes the customer name and gives every customer a unique ID (starting from 101)
- Menu with prices, add item to cart, undo last item, view cart with total bill
- Confirm the order as a Normal or VIP order
- Send the next order for delivery (VIP first, then first come, first served)
- Mark an order as delivered
- Track any order by customer ID
- View all orders in a table with their status

## Order status flow
```
Waiting in queue  ->  Out for delivery  ->  Delivered
```

## Data structures and syllabus topics used
- Stack: `stack<int>` for the cart
- Priority Queue: `priority_queue` with a custom comparison for VIP orders
- Vector: `vector<Order>` for order records
- Structure: `struct Order` stores customer ID, name, items, total, type and status

## Time complexity
| Operation | Time |
|---|---|
| Add item / Undo item | O(1) |
| Confirm order (push into priority queue) | O(log n) |
| Send next order (top and pop) | O(log n) |
| Track order by customer ID | O(n) |

## How to run

**Option 1: Online compiler (no installation)**
1. Open an online C++ compiler such as OnlineGDB or Programiz.
2. Paste the code from `food_order.cpp`.
3. Click Run and type the inputs in the console.

**Option 2: On your computer**
```
g++ food_order.cpp -o food_order
./food_order
```

## Sample output
```
Welcome, Priya! Your Customer ID is 101

===== ORDER PLACED =====
Customer : Priya (ID 101)
Items    : Biryani, Idli,
Total    : Rs 180
Type     : Normal
Status   : Waiting in queue
```

## Future scope
- Hashing for fast menu and customer lookup
- Sorting and binary search on the menu
- Dijkstra's algorithm for the shortest delivery route
- Web interface

## Author
Muthulakshmi V
B.E. Computer Science and Engineering, Government College of Engineering, Tirunelveli