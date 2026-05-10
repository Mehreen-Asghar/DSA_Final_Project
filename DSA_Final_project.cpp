

#include <iostream>
#include <string>
using namespace std;


const int MAX = 100;  // maximum items allowed

struct Item {
    int    id;
    string name;
    double price;
    int    quantity;
};


//  Stores all items the user added
struct Cart {
    Item items[MAX];
    int  size;   // how many items are currently in cart
};


//  Saves removed items so user can undo

struct Stack {
    Item data[MAX];
    int  top;   
};


//  Processes items in order
struct Queue {
    Item data[MAX];
    int  front;
    int  rear;
    int  size;
};


void stackInit(Stack &s) {
    s.top = -1;
}

bool stackIsEmpty(Stack &s) {
    return s.top == -1;
}

void stackPush(Stack &s, Item item) {
    if (s.top < MAX - 1) {
        s.top++;
        s.data[s.top] = item;
        cout << "[Stack] Saved \"" << item.name << "\" for undo.\n";
    }
}


Item stackPop(Stack &s) {
    Item item = s.data[s.top];
    s.top--;
    return item;
}


void queueInit(Queue &q) {
    q.front = 0;
    q.rear  = -1;
    q.size  = 0;
}

bool queueIsEmpty(Queue &q) {
    return q.size == 0;
}


void enqueue(Queue &q, Item item) {
    if (q.size < MAX) {
        q.rear++;
        q.data[q.rear] = item;
        q.size++;
    }
}

Item dequeue(Queue &q) {
    Item item = q.data[q.front];
    q.front++;
    q.size--;
    return item;
}


void cartInit(Cart &cart) {
    cart.size = 0;
}

void addItem(Cart &cart, Item newItem) {
    if (cart.size < MAX) {
        cart.items[cart.size] = newItem;
        cart.size++;
        cout << " Added " << newItem.name <<  " to cart"<<endl;
    } else {
        cout << "Cart is full!\n";
    }
}

void displayCart(Cart &cart) {
    if (cart.size == 0) {
        cout << "Cart is empty.\n";
        return;
    }
    cout << "\n--------------------------------------\n";
    cout << "  ID  | Name            | Price  | Qty\n";
    cout << "--------------------------------------\n";
    double total = 0;
    for (int i = 0; i < cart.size; i++) {
        cout << "  " << cart.items[i].id
             << "   | " << cart.items[i].name;
        int pad = 15 - cart.items[i].name.length();
        for (int j = 0; j < pad; j++) cout << " ";
        cout << " | " << cart.items[i].price
             << "  | " << cart.items[i].quantity << "\n";
        total += cart.items[i].price * cart.items[i].quantity;
    }
    cout << "--------------------------------------\n";
    cout << "  Total: Rs. " << total << "\n";
    cout << "--------------------------------------\n";
}


int linearSearch(Cart &cart, int searchId) {
    for (int i = 0; i < cart.size; i++) {
        if (cart.items[i].id == searchId) {
            return i;  
        }
    }
    return -1;  
}


void removeItem(Cart &cart, Stack &undoStack, int removeId) {
    int index = linearSearch(cart, removeId);
    if (index == -1) {
        cout << "Item with ID " << removeId << " not found in cart.\n";
        return;
    }
    
    stackPush(undoStack, cart.items[index]);

    
    for (int i = index; i < cart.size - 1; i++) {
        cart.items[i] = cart.items[i + 1];
    }
    cart.size--;
    cout << "Removed item (ID: " << removeId << ") from cart"<<endl;
}


void undoRemove(Cart &cart, Stack &undoStack) {
    if (stackIsEmpty(undoStack)) {
        cout << "Nothing to undo.\n";
        return;
    }
    Item restored = stackPop(undoStack);
    addItem(cart, restored);
    cout << " Undo successful! " << restored.name <<  " restored "<<endl;
}


void sortByPrice(Cart &cart) {
    cout << "\n[Sort] Sorting items by price...\n";
    for (int i = 0; i < cart.size - 1; i++) {
        int minIndex = i;
        
        for (int j = i + 1; j < cart.size; j++) {
            if (cart.items[j].price < cart.items[minIndex].price) {
                minIndex = j;
            }
        }
        
        if (minIndex != i) {
            Item temp          = cart.items[i];
            cart.items[i]      = cart.items[minIndex];
            cart.items[minIndex] = temp;
        }
    }
    cout << "✔ Cart sorted by price.\n";
}


void checkout(Cart &cart, Queue &q) {
    if (cart.size == 0) {
        cout << "Cart is empty. Nothing to checkout.\n";
        return;
    }

    // Enqueue all cart items
    for (int i = 0; i < cart.size; i++) {
        enqueue(q, cart.items[i]);
    }

    cout << "\n====== CHECKOUT STARTED ======\n";
    double bill = 0;
    while (!queueIsEmpty(q)) {
        Item item = dequeue(q);
        double itemTotal = item.price * item.quantity;
        cout << "Processing: " << item.name
             << " x" << item.quantity
             << " = Rs. " << itemTotal << "\n";
        bill += itemTotal;
    }
    cout << "==============================\n";
    cout << "  TOTAL BILL: Rs. " << bill << "\n";
    cout << "  Thank you for shopping!\n";
    cout << "==============================\n";

    // Clear the cart after checkout
    cart.size = 0;
}


void searchItem(Cart &cart) {
    int id;
    cout << "Enter item ID to search: ";
    cin >> id;
    int index = linearSearch(cart, id);
    if (index == -1) {
        cout << "Item not found.\n";
    } else {
        cout << "✔ Found: " << cart.items[index].name
             << " | Price: Rs. " << cart.items[index].price
             << " | Qty: " << cart.items[index].quantity << "\n";
    }
}


int main() {

    Cart  cart;
    Stack undoStack;
    Queue checkoutQueue;

    cartInit(cart);
    stackInit(undoStack);
    queueInit(checkoutQueue);

    Item catalog[5] = {
        {101, "Apple",        30.0,  1},
        {102, "Laptop Bag",  850.0,  1},
        {103, "Water Bottle", 120.0, 2},
        {104, "Notebook",    55.0,  3},
        {105, "Pen Set",     40.0,  2}
    };

    int choice;

    cout << "=========================================\n";
    cout << "   WELCOME TO SMART SHOPPING CART SYSTEM \n";
    cout << "=========================================\n";

   
    cout << "\n--- Available Products ---\n";
    for (int i = 0; i < 5; i++) {
        cout << "ID: " << catalog[i].id
             << " | " << catalog[i].name
             << " | Rs. " << catalog[i].price << "\n";
    }

    do {
        cout << "\n====== MENU ======\n";
        cout << "1. Add Item to Cart\n";
        cout << "2. Remove Item from Cart\n";
        cout << "3. View Cart\n";
        cout << "4. Search Item by ID\n";
        cout << "5. Sort Cart by Price\n";
        cout << "6. Undo Last Remove\n";
        cout << "7. Checkout\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            // ── ADD ITEM ──
            int id;
            cout << "Enter Product ID to add: ";
            cin >> id;
            bool found = false;
            for (int i = 0; i < 5; i++) {
                if (catalog[i].id == id) {
                    int qty;
                    cout << "Enter quantity: ";
                    cin >> qty;
                    Item toAdd = catalog[i];
                    toAdd.quantity = qty;
                    addItem(cart, toAdd);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Product ID not found in catalog.\n";

        } else if (choice == 2) {
            // ── REMOVE ITEM ──
            int id;
            cout << "Enter Item ID to remove: ";
            cin >> id;
            removeItem(cart, undoStack, id);

        } else if (choice == 3) {
            // ── VIEW CART ──
            displayCart(cart);

        } else if (choice == 4) {
            // ── SEARCH ──
            searchItem(cart);

        } else if (choice == 5) {
            // ── SORT ──
            sortByPrice(cart);
            displayCart(cart);

        } else if (choice == 6) {
            // ── UNDO ──
            undoRemove(cart, undoStack);

        } else if (choice == 7) {
            // ── CHECKOUT ──
            checkout(cart, checkoutQueue);
            // Re-initialize queue for next use
            queueInit(checkoutQueue);

        } else if (choice != 0) {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    cout << "\nGoodbye!\n";
    return 0;
}