#include <iostream>
#include <stdexcept>
#include <string>

template <typename T> class List {
private:
  struct Node {
    T data;
    Node *next;
    Node *prev;
    Node(T val) : data(val), next(nullptr), prev(nullptr) {}
  };

  Node *head;
  Node *tail;
  size_t count;

public:
  List() : head(nullptr), tail(nullptr), count(0) {}

  ~List() {
    while (head) {
      Node *temp = head;
      head = head->next;
      delete temp;
    }
  }

  void pushFront(T val) {
    Node *newNode = new Node(val);
    if (!head) {
      head = tail = newNode;
    } else {
      newNode->next = head;
      head->prev = newNode;
      head = newNode;
    }
    count++;
  }

  void pushBack(T val) {
    Node *newNode = new Node(val);
    if (!tail) {
      head = tail = newNode;
    } else {
      newNode->prev = tail;
      tail->next = newNode;
      tail = newNode;
    }
    count++;
  }

  void popFront() {
    if (!head)
      throw std::underflow_error("List is empty");
    Node *temp = head;
    head = head->next;
    if (head)
      head->prev = nullptr;
    else
      tail = nullptr;
    delete temp;
    count--;
  }

  void popBack() {
    if (!tail)
      throw std::underflow_error("List is empty");
    Node *temp = tail;
    tail = tail->prev;
    if (tail)
      tail->next = nullptr;
    else
      head = nullptr;
    delete temp;
    count--;
  }

  T &getFront() {
    if (!head)
      throw std::underflow_error("List is empty");
    return head->data;
  }

  T &getBack() {
    if (!tail)
      throw std::underflow_error("List is empty");
    return tail->data;
  }

  bool empty() const { return count == 0; }
  size_t size() const { return count; }
};

template <typename T> class Deque {
private:
  List<T> storage;

public:
  void push_front(const T &value) { storage.pushFront(value); }

  void push_back(const T &value) { storage.pushBack(value); }

  void pop_front() {
    if (storage.empty()) {
      throw std::runtime_error(
          "Deque Error: Cannot pop from an empty deque (front)");
    }
    storage.popFront();
  }

  void pop_back() {
    if (storage.empty()) {
      throw std::runtime_error(
          "Deque Error: Cannot pop from an empty deque (back)");
    }
    storage.popBack();
  }

  T &front() {
    if (storage.empty()) {
      throw std::runtime_error("Deque Error: Deque is empty (front)");
    }
    return storage.getFront();
  }

  T &back() {
    if (storage.empty()) {
      throw std::runtime_error("Deque Error: Deque is empty (back)");
    }
    return storage.getBack();
  }

  bool isEmpty() const { return storage.empty(); }

  size_t getSize() const { return storage.size(); }
};

int main() {
  try {
    std::cout << "--- Testing int ---" << std::endl;
    Deque<int> intDeque;
    intDeque.push_back(10);
    intDeque.push_front(20);
    std::cout << "Front: " << intDeque.front() << ", Back: " << intDeque.back()
              << std::endl;
    intDeque.pop_front();
    intDeque.pop_back();
    // intDeque.pop_front(); // Trigger exception
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  }

  try {
    std::cout << "\n--- Testing double ---" << std::endl;
    Deque<double> doubleDeque;
    doubleDeque.push_back(5.5);
    doubleDeque.push_front(2.1);
    std::cout << "Front: " << doubleDeque.front() << std::endl;
    doubleDeque.pop_back();
    doubleDeque.pop_back();
    doubleDeque.back(); // Trigger exception
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  }

  try {
    std::cout << "\n--- Testing std::string ---" << std::endl;
    Deque<std::string> strDeque;
    strDeque.push_back("World");
    strDeque.push_front("Hello");
    std::cout << strDeque.front() << " " << strDeque.back() << std::endl;
    strDeque.pop_front();
    strDeque.pop_front();
    strDeque.pop_front(); // Trigger exception
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
  }

  return 0;
}