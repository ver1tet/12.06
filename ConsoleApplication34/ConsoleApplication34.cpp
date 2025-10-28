#include <iostream>
using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    class Node {
    public:
        T value;
        Node* prev;
        Node* next;
        Node(const T& val) : value(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~DoublyLinkedList() { clear(); }

    void push_front(const T& value) {
        Node* node = new Node(value);
        node->next = head;
        if (head) head->prev = node;
        head = node;
        if (!tail) tail = node;
        count++;
    }

    void push_back(const T& value) {
        Node* node = new Node(value);
        node->prev = tail;
        if (tail) tail->next = node;
        tail = node;
        if (!head) head = node;
        count++;
    }

    void pop_front() {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        count--;
    }

    void pop_back() {
        if (!tail) return;
        Node* temp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        count--;
    }

    void insert(int position, const T& value) {
        if (position <= 0) {
            push_front(value);
            return;
        }
        else if (position >= count) {
            push_back(value);
            return;
        }
        Node* current = head;
        for (int i = 0; i < position; i++)
            current = current->next;
        Node* node = new Node(value);
        node->prev = current->prev;
        node->next = current;
        current->prev->next = node;
        current->prev = node;
        count++;
    }

    void erase(int position) {
        if (position < 0 || position >= count) return;
        Node* current = head;
        for (int i = 0; i < position; i++)
            current = current->next;
        if (current->prev) current->prev->next = current->next;
        else head = current->next;
        if (current->next) current->next->prev = current->prev;
        else tail = current->prev;
        delete current;
        count--;
    }

    Node* find(const T& value) {
        Node* current = head;
        while (current) {
            if (current->value == value) return current;
            current = current->next;
        }
        return nullptr;
    }

    void clear() {
        Node* current = head;
        while (current) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = tail = nullptr;
        count = 0;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }

    void print_forward() const {
        Node* current = head;
        while (current) {
            cout << current->value << " ";
            current = current->next;
        }
        cout << "\n";
    }

    void print_backward() const {
        Node* current = tail;
        while (current) {
            cout << current->value << " ";
            current = current->prev;
        }
        cout << "\n";
    }
};

// Пример использования
int main() {
    DoublyLinkedList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);
    list.insert(1, 7);

    cout << "Список вперед: ";
    list.print_forward();
    cout << "Список назад: ";
    list.print_backward();

    list.erase(1);
    cout << "После удаления позиции 1: ";
    list.print_forward();

    DoublyLinkedList<int>::Node* found = list.find(20);
    if (found) cout << "Найден элемент: " << found->value << "\n";

    list.pop_front();
    list.pop_back();
    cout << "После pop_front и pop_back: ";
    list.print_forward();

    cout << "Размер списка: " << list.size() << "\n";
    cout << "Список пуст? " << (list.empty() ? "Да" : "Нет") << "\n";

    list.clear();
    cout << "После clear, размер: " << list.size() << "\n";

    return 0;
}
