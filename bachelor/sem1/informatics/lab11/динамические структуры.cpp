#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>
#include <cctype>
using namespace std;

// ШАБЛОННЫЕ ОДНОНАПРАВЛЕННЫЙ И ДВУНАПРАВЛЕННЫЙ СПИСКИ
// Индексы в меню начинаются с 1.

template <typename T>
struct Node {
    T data;
    Node<T>* next;
    Node(const T& value) : data(value), next(NULL) {}
};

template <typename T>
struct DNode {
    T data;
    DNode<T>* next;
    DNode<T>* prev;
    DNode(const T& value) : data(value), next(NULL), prev(NULL) {}
};

template <typename T>
void printList(Node<T>* head) {
    if (!head) { cout << "Список пуст.\n"; return; }
    for (Node<T>* p = head; p; p = p->next) cout << p->data << " ";
    cout << '\n';
}

template <typename T>
void printDList(DNode<T>* head) {
    if (!head) { cout << "Список пуст.\n"; return; }
    for (DNode<T>* p = head; p; p = p->next) cout << p->data << " ";
    cout << '\n';
}

template <typename T>
void printDReverse(DNode<T>* head) {
    if (!head) { cout << "Список пуст.\n"; return; }
    DNode<T>* p = head;
    while (p->next) p = p->next;
    while (p) { cout << p->data << " "; p = p->prev; }
    cout << '\n';
}

template <typename T>
int listSize(Node<T>* head) {
    int n = 0; for (; head; head = head->next) ++n; return n;
}

template <typename T>
int dListSize(DNode<T>* head) {
    int n = 0; for (; head; head = head->next) ++n; return n;
}

template <typename T>
void addFirst(Node<T>*& head, const T& value) {
    Node<T>* p = new Node<T>(value);
    p->next = head; head = p;
}

template <typename T>
void addEnd(Node<T>*& head, const T& value) {
    Node<T>* p = new Node<T>(value);
    if (!head) { head = p; return; }
    Node<T>* t = head;
    while (t->next) t = t->next;
    t->next = p;
}

template <typename T>
bool addIndex(Node<T>*& head, int index, const T& value) {
    if (index < 1 || index > listSize(head) + 1) return false;
    if (index == 1) { addFirst(head, value); return true; }
    Node<T>* t = head;
    for (int i = 1; i < index - 1; ++i) t = t->next;
    Node<T>* p = new Node<T>(value);
    p->next = t->next; t->next = p;
    return true;
}

template <typename T>
bool addBefore(Node<T>*& head, const T& target, const T& value) {
    if (!head) return false;
    if (head->data == target) { addFirst(head, value); return true; }
    Node<T>* t = head;
    while (t->next && !(t->next->data == target)) t = t->next;
    if (!t->next) return false;
    Node<T>* p = new Node<T>(value);
    p->next = t->next; t->next = p;
    return true;
}

template <typename T>
bool addAfter(Node<T>* head, const T& target, const T& value) {
    while (head && !(head->data == target)) head = head->next;
    if (!head) return false;
    Node<T>* p = new Node<T>(value);
    p->next = head->next; head->next = p;
    return true;
}

template <typename T>
bool deleteIndex(Node<T>*& head, int index) {
    if (index < 1 || !head) return false;
    if (index == 1) {
        Node<T>* p = head; head = head->next; delete p; return true;
    }
    Node<T>* t = head;
    for (int i = 1; i < index - 1 && t; ++i) t = t->next;
    if (!t || !t->next) return false;
    Node<T>* p = t->next; t->next = p->next; delete p;
    return true;
}

template <typename T>
void deleteK(Node<T>*& head, int index, int k) {
    int removed = 0;
    for (int i = 0; i < k; ++i) {
        if (deleteIndex(head, index)) ++removed;
        else break;
    }
    cout << "Удалено элементов: " << removed << '\n';
}

template <typename T>
void addK(Node<T>*& head, int index, int k) {
    for (int i = 0; i < k; ++i) {
        T value;
        cout << "Значение элемента " << i + 1 << ": ";
        cin >> value;
        if (!addIndex(head, index + i, value)) {
            cout << "Не удалось вставить элемент: неверная позиция.\n";
            break;
        }
    }
}

template <typename T>
void clearList(Node<T>*& head) {
    while (head) { Node<T>* p = head; head = head->next; delete p; }
}

template <typename T>
void sortList(Node<T>*& head, bool ascending = true) {
    Node<T>* sorted = NULL;
    Node<T>* current = head;
    int step = 1;
    while (current) {
        Node<T>* nextNode = current->next;
        if (!sorted || (ascending ? current->data < sorted->data
                                  : current->data > sorted->data)) {
            current->next = sorted; sorted = current;
        } else {
            Node<T>* p = sorted;
            while (p->next &&
                   (ascending ? !(current->data < p->next->data)
                              : !(current->data > p->next->data)))
                p = p->next;
            current->next = p->next; p->next = current;
        }
        cout << "Шаг " << step++ << ": ";
        printList(sorted);
        current = nextNode;
    }
    head = sorted;
}

template <typename T>
void addDFirst(DNode<T>*& head, const T& value) {
    DNode<T>* p = new DNode<T>(value);
    p->next = head;
    if (head) head->prev = p;
    head = p;
}

template <typename T>
void addDEnd(DNode<T>*& head, const T& value) {
    DNode<T>* p = new DNode<T>(value);
    if (!head) { head = p; return; }
    DNode<T>* t = head;
    while (t->next) t = t->next;
    t->next = p; p->prev = t;
}

template <typename T>
bool addDIndex(DNode<T>*& head, int index, const T& value) {
    if (index < 1 || index > dListSize(head) + 1) return false;
    if (index == 1) { addDFirst(head, value); return true; }
    DNode<T>* t = head;
    for (int i = 1; i < index - 1; ++i) t = t->next;
    DNode<T>* p = new DNode<T>(value);
    p->next = t->next; p->prev = t;
    if (t->next) t->next->prev = p;
    t->next = p;
    return true;
}

template <typename T>
bool addDBefore(DNode<T>*& head, const T& target, const T& value) {
    DNode<T>* t = head;
    while (t && !(t->data == target)) t = t->next;
    if (!t) return false;
    if (t == head) { addDFirst(head, value); return true; }
    DNode<T>* p = new DNode<T>(value);
    p->prev = t->prev; p->next = t;
    t->prev->next = p; t->prev = p;
    return true;
}

template <typename T>
bool addDAfter(DNode<T>* head, const T& target, const T& value) {
    while (head && !(head->data == target)) head = head->next;
    if (!head) return false;
    DNode<T>* p = new DNode<T>(value);
    p->prev = head; p->next = head->next;
    if (head->next) head->next->prev = p;
    head->next = p;
    return true;
}

template <typename T>
bool deleteDIndex(DNode<T>*& head, int index) {
    if (index < 1 || !head) return false;
    DNode<T>* p = head;
    for (int i = 1; i < index && p; ++i) p = p->next;
    if (!p) return false;
    if (p->prev) p->prev->next = p->next;
    else head = p->next;
    if (p->next) p->next->prev = p->prev;
    delete p; return true;
}

template <typename T>
void deleteDK(DNode<T>*& head, int index, int k) {
    int removed = 0;
    for (int i = 0; i < k; ++i) {
        if (deleteDIndex(head, index)) ++removed;
        else break;
    }
    cout << "Удалено элементов: " << removed << '\n';
}

template <typename T>
void addDK(DNode<T>*& head, int index, int k) {
    for (int i = 0; i < k; ++i) {
        T value;
        cout << "Значение элемента " << i + 1 << ": ";
        cin >> value;
        if (!addDIndex(head, index + i, value)) {
            cout << "Не удалось вставить элемент: неверная позиция.\n";
            break;
        }
    }
}

template <typename T>
void clearDList(DNode<T>*& head) {
    while (head) {
        DNode<T>* p = head; head = head->next; delete p;
    }
}

template <typename T>
void sortDList(DNode<T>*& head, bool ascending = true) {
    DNode<T>* sorted = NULL;
    DNode<T>* current = head;
    int step = 1;
    while (current) {
        DNode<T>* nextNode = current->next;
        if (!sorted || (ascending ? current->data < sorted->data
                                  : current->data > sorted->data)) {
            current->prev = NULL; current->next = sorted;
            if (sorted) sorted->prev = current;
            sorted = current;
        } else {
            DNode<T>* p = sorted;
            while (p->next &&
                   (ascending ? !(current->data < p->next->data)
                              : !(current->data > p->next->data)))
                p = p->next;
            current->next = p->next; current->prev = p;
            if (p->next) p->next->prev = current;
            p->next = current;
        }
        cout << "Шаг " << step++ << ": ";
        printDList(sorted);
        current = nextNode;
    }
    head = sorted;
}

// СТЕК И ОЧЕРЕДЬ. Оба типа используют однонаправленные узлы.

void stackMenu() {
    Node<int>* top = NULL;
    int choice, value, index, k, target;
    do {
        cout << "\n--- СТЕК (LIFO) ---\n"
             << "1. Push (добавить на вершину)\n2. Pop (удалить вершину)\n"
             << "3. Показать вершину\n4. Вывести стек\n"
             << "5. Добавить по индексу\n6. Добавить перед значением\n"
             << "7. Добавить после значения\n8. Удалить по индексу\n"
             << "9. Удалить K элементов\n10. Добавить K элементов\n"
             << "11. Сортировать вставками\n12. Уничтожить стек\n0. Назад\nВыбор: ";
        cin >> choice;
        switch (choice) {
        case 1: cout << "Значение: "; cin >> value; addFirst(top, value); break;
        case 2: if (!deleteIndex(top, 1)) cout << "Стек пуст.\n"; break;
        case 3: if (top) cout << "Вершина: " << top->data << '\n'; else cout << "Стек пуст.\n"; break;
        case 4: cout << "Вершина -> "; printList(top); break;
        case 5: cout << "Индекс и значение: "; cin >> index >> value;
                if (!addIndex(top, index, value)) { cout << "Неверный индекс.\n"; }
                break;
        case 6: cout << "Целевое значение и новое значение: "; cin >> target >> value;
                if (!addBefore(top, target, value)) { cout << "Элемент не найден.\n"; }
                break;
        case 7: cout << "Целевое значение и новое значение: "; cin >> target >> value;
                if (!addAfter(top, target, value)) { cout << "Элемент не найден.\n"; }
                break;
        case 8: cout << "Индекс: "; cin >> index;
                if (!deleteIndex(top, index)) { cout << "Элемент не найден.\n"; }
                break;
        case 9: cout << "Индекс и K: "; cin >> index >> k; deleteK(top, index, k); break;
        case 10: cout << "Индекс и K: "; cin >> index >> k; addK(top, index, k); break;
        case 11: cout << "1 — по возрастанию, 2 — по убыванию: "; cin >> value;
                 sortList(top, value != 2); break;
        case 12: clearList(top); cout << "Стек очищен.\n"; break;
        }
    } while (choice != 0);
    clearList(top);
}

void queueMenu() {
    Node<int>* front = NULL;
    Node<int>* rear = NULL;
    int choice, value, index, k, target;
    auto enqueue = [&](int x) {
        Node<int>* p = new Node<int>(x);
        if (!rear) front = rear = p;
        else { rear->next = p; rear = p; }
    };
    auto eraseAt = [&](int pos) {
        if (pos < 1 || !front) return false;
        if (pos == 1) {
            Node<int>* p = front; front = front->next;
            if (!front) rear = NULL;
            delete p; return true;
        }
        Node<int>* t = front;
        for (int i = 1; i < pos - 1 && t; ++i) t = t->next;
        if (!t || !t->next) return false;
        Node<int>* p = t->next; t->next = p->next;
        if (p == rear) rear = t;
        delete p; return true;
    };
    auto insertAt = [&](int pos, int x) {
        if (pos < 1 || pos > listSize(front) + 1) return false;
        if (pos == 1) {
            Node<int>* p = new Node<int>(x); p->next = front; front = p;
            if (!rear) rear = p;
            return true;
        }
        Node<int>* t = front;
        for (int i = 1; i < pos - 1; ++i) t = t->next;
        Node<int>* p = new Node<int>(x); p->next = t->next; t->next = p;
        if (!p->next) rear = p;
        return true;
    };
    do {
        cout << "\n--- ОЧЕРЕДЬ (FIFO) ---\n"
             << "1. Добавить в конец (enqueue)\n2. Удалить первый (dequeue)\n"
             << "3. Показать первый элемент\n4. Вывести очередь\n"
             << "5. Добавить по индексу\n6. Добавить перед значением\n"
             << "7. Добавить после значения\n8. Удалить по индексу\n"
             << "9. Удалить K элементов\n10. Добавить K элементов\n"
             << "11. Сортировать вставками\n12. Уничтожить очередь\n0. Назад\nВыбор: ";
        cin >> choice;
        switch (choice) {
        case 1: cout << "Значение: "; cin >> value; enqueue(value); break;
        case 2: if (!eraseAt(1)) cout << "Очередь пуста.\n"; break;
        case 3: if (front) cout << "Первый элемент: " << front->data << '\n'; else cout << "Очередь пуста.\n"; break;
        case 4: printList(front); break;
        case 5: cout << "Индекс и значение: "; cin >> index >> value;
                if (!insertAt(index, value)) { cout << "Неверный индекс.\n"; }
                break;
        case 6: cout << "Целевое и новое значения: "; cin >> target >> value;
                { int pos = 1; Node<int>* p = front; while (p && p->data != target) { p = p->next; ++pos; }
                  if (!p || !insertAt(pos, value)) cout << "Элемент не найден.\n"; } break;
        case 7: cout << "Целевое и новое значения: "; cin >> target >> value;
                { int pos = 1; Node<int>* p = front; while (p && p->data != target) { p = p->next; ++pos; }
                  if (!p || !insertAt(pos + 1, value)) cout << "Элемент не найден.\n"; } break;
        case 8: cout << "Индекс: "; cin >> index; if (!eraseAt(index)) cout << "Элемент не найден.\n"; break;
        case 9: cout << "Индекс и K: "; cin >> index >> k;
                for (int i = 0; i < k && eraseAt(index); ++i) {} break;
        case 10: cout << "Индекс и K: "; cin >> index >> k;
                 for (int i = 0; i < k; ++i) { cout << "Значение: "; cin >> value;
                     if (!insertAt(index + i, value)) { cout << "Неверная позиция.\n"; break; } } break;
        case 11: {
            cout << "1 — по возрастанию, 2 — по убыванию: ";
            int order; cin >> order;
            bool ascending = (order != 2);
            Node<int>* sorted = NULL; Node<int>* cur = front; int step = 1;
            while (cur) {
                Node<int>* next = cur->next;
                if (!sorted || (ascending ? cur->data < sorted->data : cur->data > sorted->data)) {
                    cur->next = sorted; sorted = cur;
                } else {
                    Node<int>* p = sorted;
                    while (p->next && (ascending ? p->next->data <= cur->data : p->next->data >= cur->data))
                        p = p->next;
                    cur->next = p->next; p->next = cur;
                }
                cout << "Шаг " << step++ << ": "; printList(sorted); cur = next;
            }
            front = sorted; rear = front; while (rear && rear->next) rear = rear->next;
            break;
        }
        case 12: while (front) eraseAt(1); cout << "Очередь очищена.\n"; break;
        }
    } while (choice != 0);
    while (front) eraseAt(1);
}

// создать список, удалить элемент, добавить K значений, сохранить,
// очистить, восстановить и снова очистить.
void fileTaskFromReport() {
    Node<int>* head = NULL;
    int n, x, index, k;
    cout << "Количество исходных элементов: "; cin >> n;
    for (int i = 0; i < n; ++i) { cout << "Элемент: "; cin >> x; addEnd(head, x); }
    cout << "Исходный список: "; printList(head);
    cout << "Индекс элемента для удаления: "; cin >> index;
    if (!deleteIndex(head, index)) cout << "Элемент не найден.\n";
    cout << "После удаления: "; printList(head);
    cout << "Позиция вставки и количество K: "; cin >> index >> k;
    addK(head, index, k);
    cout << "После добавления: "; printList(head);
    ofstream out("list.txt");
    for (Node<int>* p = head; p; p = p->next) out << p->data << '\n';
    out.close();
    cout << "Список сохранён в list.txt.\n";
    clearList(head);
    cout << "После очистки: "; printList(head);
    ifstream in("list.txt");
    while (in >> x) addEnd(head, x);
    in.close();
    cout << "Восстановленный список: "; printList(head);
    clearList(head);
    cout << "После повторного уничтожения: "; printList(head);
}


// МЕНЮ СПИСКОВ И MAIN

void singlyMenu() {
    Node<int>* head = NULL;
    int c, x, index, k, target, order;
    do {
        cout << "\n--- ОДНОНАПРАВЛЕННЫЙ СПИСОК ---\n"
             << "1 Начало  2 Конец  3 По индексу  4 Перед значением\n"
             << "5 После значения  6 Удалить по индексу  7 Удалить K\n"
             << "8 Добавить K  9 Вывести  10 Сортировка вставками\n"
             << "11 Уничтожить  0 Назад\nВыбор: ";
        cin >> c;
        switch (c) {
        case 1: cout << "Значение: "; cin >> x; addFirst(head, x); break;
        case 2: cout << "Значение: "; cin >> x; addEnd(head, x); break;
        case 3: cout << "Индекс и значение: "; cin >> index >> x;
                if (!addIndex(head, index, x)) { cout << "Неверный индекс.\n"; }
                break;
        case 4: cout << "Целевое и новое значения: "; cin >> target >> x;
                if (!addBefore(head, target, x)) { cout << "Элемент не найден.\n"; }
                break;
        case 5: cout << "Целевое и новое значения: "; cin >> target >> x;
                if (!addAfter(head, target, x)) { cout << "Элемент не найден.\n"; }
                break;
        case 6: cout << "Индекс: "; cin >> index;
                if (!deleteIndex(head, index)) { cout << "Элемент не найден.\n"; }
                break;
        case 7: cout << "Индекс и K: "; cin >> index >> k; deleteK(head, index, k); break;
        case 8: cout << "Индекс и K: "; cin >> index >> k; addK(head, index, k); break;
        case 9: printList(head); break;
        case 10: cout << "1 — возрастание, 2 — убывание: "; cin >> order; sortList(head, order != 2); break;
        case 11: clearList(head); cout << "Список уничтожен.\n"; break;
        }
    } while (c != 0);
    clearList(head);
}

void doublyMenu() {
    DNode<int>* head = NULL;
    int c, x, index, k, target, order;
    do {
        cout << "\n--- ДВУНАПРАВЛЕННЫЙ СПИСОК ---\n"
             << "1 Начало  2 Конец  3 По индексу  4 Перед значением\n"
             << "5 После значения  6 Удалить по индексу  7 Удалить K\n"
             << "8 Добавить K  9 Вывести вперёд  10 Вывести назад\n"
             << "11 Сортировка вставками  12 Уничтожить  0 Назад\nВыбор: ";
        cin >> c;
        switch (c) {
        case 1: cout << "Значение: "; cin >> x; addDFirst(head, x); break;
        case 2: cout << "Значение: "; cin >> x; addDEnd(head, x); break;
        case 3: cout << "Индекс и значение: "; cin >> index >> x;
                if (!addDIndex(head, index, x)) { cout << "Неверный индекс.\n"; }
                break;
        case 4: cout << "Целевое и новое значения: "; cin >> target >> x;
                if (!addDBefore(head, target, x)) { cout << "Элемент не найден.\n"; }
                break;
        case 5: cout << "Целевое и новое значения: "; cin >> target >> x;
                if (!addDAfter(head, target, x)) { cout << "Элемент не найден.\n"; }
                break;
        case 6: cout << "Индекс: "; cin >> index;
                if (!deleteDIndex(head, index)) { cout << "Элемент не найден.\n"; }
                break;
        case 7: cout << "Индекс и K: "; cin >> index >> k; deleteDK(head, index, k); break;
        case 8: cout << "Индекс и K: "; cin >> index >> k; addDK(head, index, k); break;
        case 9: printDList(head); break;
        case 10: printDReverse(head); break;
        case 11: cout << "1 — возрастание, 2 — убывание: "; cin >> order; sortDList(head, order != 2); break;
        case 12: clearDList(head); cout << "Список уничтожен.\n"; break;
        }
    } while (c != 0);
    clearDList(head);
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;
    do {
        cout << "\n========== ЛАБОРАТОРНАЯ РАБОТА №11 ==========\n"
             << "1. Однонаправленный список\n2. Двунаправленный список\n"
             << "3. Стек\n4. Очередь\n5. Сохранение и восстановление списка из файла\n0. Выход\nВыбор: ";
        cin >> choice;
        switch (choice) {
        case 1: singlyMenu(); break;
        case 2: doublyMenu(); break;
        case 3: stackMenu(); break;
        case 4: queueMenu(); break;
        case 5: fileTaskFromReport(); break;
        case 0: cout << "Работа завершена.\n"; break;
        default: cout << "Нет такого пункта меню.\n";
        }
    } while (choice != 0);
    return 0;
}
