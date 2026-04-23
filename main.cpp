#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* next;
    
    Node(int val) : value(val), next(nullptr) {}
};

class CircularLinkedList {
private:
    Node* head;
    int size;
    
public:
    CircularLinkedList(int n) : head(nullptr), size(n) {
        if (n <= 0) return;
        
        head = new Node(1);
        Node* current = head;
        
        for (int i = 2; i <= n; i++) {
            current->next = new Node(i);
            current = current->next;
        }
        
        current->next = head;
    }
    
    void josephus(int m) {
        if (head == nullptr) return;
        
        Node* current = head;
        Node* prev = head;
        
        while (prev->next != head) {
            prev = prev->next;
        }
        
        while (current->next != current) {
            for (int i = 1; i < m; i++) {
                prev = current;
                current = current->next;
            }
            
            cout << current->value << endl;
            
            prev->next = current->next;
            Node* toDelete = current;
            current = current->next;
            delete toDelete;
            size--;
        }
        
        cout << current->value << endl;
        delete current;
    }
    
    ~CircularLinkedList() {
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    
    CircularLinkedList cll(n);
    cll.josephus(m);
    
    return 0;
}
