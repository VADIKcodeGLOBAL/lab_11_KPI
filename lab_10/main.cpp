#include <iostream>
#include <vector>

// Node of a singly linked stack
struct Node {
    int data;
    Node *next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

// Push element onto the stack (top of stack = head)
void push(Node *&top, int val) {
    Node *newNode = new Node(val);
    newNode->next = top;
    top = newNode;
}

// Pop element from the stack
bool pop(Node *&top, int &val) {
    if (top == nullptr) return false;

    Node *temp = top;
    val = top->data;
    top = top->next;
    delete temp;
    return true;
}

// Print all elements of the stack (from top to bottom)
void printStack(Node *top) {
    if (top == nullptr) {
        std::cout << "(empty stack)" << std::endl;
        return;
    }

    std::cout << "Stack (top -> bottom): ";
    Node *current = top;
    while (current != nullptr) {
        std::cout << current->data;
        if (current->next != nullptr) {
            std::cout << " -> ";
        }
        current = current->next;
    }
    std::cout << std::endl;
}

// Delete all elements and free memory
void clearStack(Node *&top) {
    while (top != nullptr) {
        Node *temp = top;
        top = top->next;
        delete temp;
    }
}

// Count how many elements are less than the average of all elements

struct AverageResult {
    int belowCount;
    double avgValue;
};

AverageResult Average(Node *top) {
    if (top == nullptr) return { 0, 0.0 };

    int sum = 0;
    int count = 0;
    Node *current = top;

    while (current != nullptr) {
        sum += current->data;
        count++;
        current = current->next;
    }

    double average = (double)sum / count;

    int belowCount = 0;
    current = top;
    while (current != nullptr) {
        if (current->data < average) {
            belowCount++;
        }
        current = current->next;
    }

    return { belowCount, average };
}

void runLogic() {
    Node *stack = nullptr;
    int choice;

    std::cout << "1 - Manual input\n2 - Default values\nChoice: ";
    std::cin >> choice;

    std::vector<int> values;

    if (choice == 1) {
        int n;
        std::cout << "Enter number of elements to push: ";
        std::cin >> n;

        for (int i = 0; i < n; i++) {
            int val;
            std::cout << "Value [" << i << "]: ";
            std::cin >> val;
            values.push_back(val);
        }
    }
    else {
        values = { 12, -30, 5, 47, -15, 0, 33, -42, 8, 21, -7, 50, -50, 3, 19 };
    }
    for (int val : values) {
        push(stack, val);
    }

    std::cout << "Stack after filling:" << std::endl;
    printStack(stack);
    std::cout << std::endl;

    AverageResult result = Average(stack);
    std::cout << "Average value: " << result.avgValue << std::endl;
    std::cout << "Number of elements less than the average: " << result.belowCount << std::endl;

    // Demonstrate pop
	std::cout << "Demonstrating pop operation: \n1-Yes\n2-No" << std::endl;
    std::cin >> choice;

    if (choice == 1) {
        int poppedVal;
        if (pop(stack, poppedVal)) 
            std::cout << "After pop (removed top element: " << poppedVal << "):" << std::endl;
        else
            std::cout << "Pop failed: stack is empty." << std::endl;
    }
    printStack(stack);

    std::cout << std::endl;
    
    // Clear stack
    clearStack(stack);
    std::cout << "After clearing:" << std::endl;
    printStack(stack);
}

int main() {
    runLogic();
    return 0;
}
