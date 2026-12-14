#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <climits>
#include <cerrno>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Узел однонаправленного списка
struct Node1
{
    int key;
    Node1* next;
};

// Узел двунаправленного списка
struct Node2
{
    int key;
    Node2* prev;
    Node2* next;
};

// Ввод целого числа с проверкой
bool readInt(const char* prompt, int& outVal)
{
    char buf[128];
    int ok = 0;
    while (ok == 0)
    {
        cout << prompt << endl;
        if (!cin.getline(buf, sizeof(buf)))
        {
            if (cin.eof())
                return false;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Слишком длинный ввод, ошибка."
                 << " Введите целое число.\n";
            continue;
        }
        int len = (int)strlen(buf);
        while (len > 0 && (buf[len - 1] == '\r' ||
            buf[len - 1] == ' ' || buf[len - 1] == '\t'))
            buf[--len] = '\0';
        const char* p = buf;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0')
        {
            cout << "Введена пустая строка, ошибка."
                 << " Введите целое число.\n";
            continue;
        }
        char* endPtr = nullptr;
        errno = 0;
        long parsed = strtol(p, &endPtr, 10);
        if (*endPtr == '\0' && errno == 0 &&
            parsed >= INT_MIN && parsed <= INT_MAX)
        {
            outVal = (int)parsed;
            ok = 1;
        }
        else
        {
            cout << "Введено " << p << ", ошибка."
                 << " Введите целое число.\n";
        }
    }
    return true;
}

// Ввод целого числа в заданном диапазоне
bool readIntRange(const char* prompt, int minVal, int maxVal, int& outVal)
{
    int val = 0;
    int ok = 0;
    while (ok == 0)
    {
        if (!readInt(prompt, val))
            return false;
        if (val >= minVal && val <= maxVal)
        {
            outVal = val;
            ok = 1;
        }
        else
        {
            cout << "Введено " << val << ", ошибка."
                 << " Введите число от " << minVal
                 << " до " << maxVal << ".\n";
        }
    }
    return true;
}

// Пауза между пунктами вывода
bool pauseScreen()
{
    cout << "\nНажмите Enter для продолжения..." << endl;
    int ch = cin.get();
    if (ch == EOF)
        return false;
    while (ch != '\n' && ch != EOF)
        ch = cin.get();
    cout << "\n";
    return true;
}

// Сравнение ключей с учетом направления сортировки
bool inOrder(int a, int b, bool ascending)
{
    if (ascending)
        return a < b;
    return a > b;
}

// Однонаправленный список

Node1* makeNode1(int val, Node1* next)
{
    Node1* node = new Node1;
    node->key = val;
    node->next = next;
    return node;
}

int getLength1(const Node1* head)
{
    int count = 0;
    for (const Node1* cur = head; cur != nullptr; cur = cur->next)
        count++;
    return count;
}

Node1* createList1(const int* values, int n)
{
    Node1* head = nullptr;
    Node1* tail = nullptr;
    for (int i = 0; i < n; i++)
    {
        Node1* node = makeNode1(values[i], nullptr);
        if (head == nullptr)
        {
            head = node;
            tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void printList1(const Node1* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой\n";
        return;
    }
    for (const Node1* cur = head; cur != nullptr; cur = cur->next)
    {
        cout << cur->key;
        if (cur->next != nullptr)
            cout << " ";
    }
    cout << "\n";
}

void pushFront1(Node1*& head, int val)
{
    head = makeNode1(val, head);
}

void pushBack1(Node1*& head, int val)
{
    Node1* node = makeNode1(val, nullptr);
    if (head == nullptr)
    {
        head = node;
        return;
    }
    Node1* cur = head;
    while (cur->next != nullptr)
        cur = cur->next;
    cur->next = node;
}

bool insertAt1(Node1*& head, int index, int val)
{
    if (index < 0)
        return false;
    if (index == 0)
    {
        pushFront1(head, val);
        return true;
    }
    Node1* cur = head;
    for (int i = 0; i < index - 1 && cur != nullptr; i++)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    cur->next = makeNode1(val, cur->next);
    return true;
}

bool insertBeforeKey1(Node1*& head, int targetKey, int val)
{
    if (head == nullptr)
        return false;
    if (head->key == targetKey)
    {
        pushFront1(head, val);
        return true;
    }
    Node1* cur = head;
    while (cur->next != nullptr && cur->next->key != targetKey)
        cur = cur->next;
    if (cur->next == nullptr)
        return false;
    cur->next = makeNode1(val, cur->next);
    return true;
}

bool insertAfterKey1(Node1*& head, int targetKey, int val)
{
    Node1* cur = head;
    while (cur != nullptr && cur->key != targetKey)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    cur->next = makeNode1(val, cur->next);
    return true;
}

int removeKAt1(Node1*& head, int index, int k)
{
    if (head == nullptr || index < 0 || k <= 0)
        return 0;
    int removed = 0;
    if (index == 0)
    {
        while (removed < k && head != nullptr)
        {
            Node1* tmp = head;
            head = head->next;
            delete tmp;
            removed++;
        }
        return removed;
    }
    Node1* prev = head;
    for (int i = 0; i < index - 1 && prev != nullptr; i++)
        prev = prev->next;
    if (prev == nullptr)
        return 0;
    while (removed < k && prev->next != nullptr)
    {
        Node1* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
        removed++;
    }
    return removed;
}

void insertKAt1(Node1*& head, int index, const int* values, int k)
{
    for (int i = 0; i < k; i++)
        insertAt1(head, index + i, values[i]);
}

void insertionSort1(Node1*& head, bool ascending)
{
    Node1* sorted = nullptr;
    Node1* cur = head;
    while (cur != nullptr)
    {
        Node1* nextNode = cur->next;
        if (sorted == nullptr ||
            inOrder(cur->key, sorted->key, ascending))
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            Node1* s = sorted;
            while (s->next != nullptr &&
                !inOrder(cur->key, s->next->key, ascending))
                s = s->next;
            cur->next = s->next;
            s->next = cur;
        }
        cur = nextNode;
    }
    head = sorted;
}

void duplicateList1(Node1* head)
{
    Node1* cur = head;
    while (cur != nullptr)
    {
        Node1* copy = makeNode1(cur->key, cur->next);
        cur->next = copy;
        cur = copy->next;
    }
}

void destroyList1(Node1*& head)
{
    while (head != nullptr)
    {
        Node1* tmp = head;
        head = head->next;
        delete tmp;
    }
}

// Двунаправленный список

Node2* makeNode2(int val, Node2* prev, Node2* next)
{
    Node2* node = new Node2;
    node->key = val;
    node->prev = prev;
    node->next = next;
    return node;
}

int getLength2(const Node2* head)
{
    int count = 0;
    for (const Node2* cur = head; cur != nullptr; cur = cur->next)
        count++;
    return count;
}

Node2* createList2(const int* values, int n)
{
    Node2* head = nullptr;
    Node2* tail = nullptr;
    for (int i = 0; i < n; i++)
    {
        Node2* node = makeNode2(values[i], tail, nullptr);
        if (head == nullptr)
        {
            head = node;
            tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void printList2(const Node2* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой\n";
        return;
    }
    for (const Node2* cur = head; cur != nullptr; cur = cur->next)
    {
        cout << cur->key;
        if (cur->next != nullptr)
            cout << " ";
    }
    cout << "\n";
}

void printList2Reverse(const Node2* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой\n";
        return;
    }
    const Node2* tail = head;
    while (tail->next != nullptr)
        tail = tail->next;
    for (const Node2* cur = tail; cur != nullptr; cur = cur->prev)
    {
        cout << cur->key;
        if (cur->prev != nullptr)
            cout << " ";
    }
    cout << "\n";
}

void pushFront2(Node2*& head, int val)
{
    Node2* node = makeNode2(val, nullptr, head);
    if (head != nullptr)
        head->prev = node;
    head = node;
}

void pushBack2(Node2*& head, int val)
{
    Node2* node = makeNode2(val, nullptr, nullptr);
    if (head == nullptr)
    {
        head = node;
        return;
    }
    Node2* cur = head;
    while (cur->next != nullptr)
        cur = cur->next;
    cur->next = node;
    node->prev = cur;
}

bool insertAt2(Node2*& head, int index, int val)
{
    if (index < 0)
        return false;
    if (index == 0)
    {
        pushFront2(head, val);
        return true;
    }
    Node2* cur = head;
    for (int i = 0; i < index - 1 && cur != nullptr; i++)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    Node2* node = makeNode2(val, cur, cur->next);
    if (cur->next != nullptr)
        cur->next->prev = node;
    cur->next = node;
    return true;
}

bool insertBeforeKey2(Node2*& head, int targetKey, int val)
{
    Node2* cur = head;
    while (cur != nullptr && cur->key != targetKey)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    if (cur == head)
    {
        pushFront2(head, val);
        return true;
    }
    Node2* node = makeNode2(val, cur->prev, cur);
    cur->prev->next = node;
    cur->prev = node;
    return true;
}

bool insertAfterKey2(Node2*& head, int targetKey, int val)
{
    Node2* cur = head;
    while (cur != nullptr && cur->key != targetKey)
        cur = cur->next;
    if (cur == nullptr)
        return false;
    Node2* node = makeNode2(val, cur, cur->next);
    if (cur->next != nullptr)
        cur->next->prev = node;
    cur->next = node;
    return true;
}

int removeKAt2(Node2*& head, int index, int k)
{
    if (head == nullptr || index < 0 || k <= 0)
        return 0;
    Node2* cur = head;
    for (int i = 0; i < index && cur != nullptr; i++)
        cur = cur->next;
    if (cur == nullptr)
        return 0;
    Node2* left = cur->prev;
    int removed = 0;
    while (removed < k && cur != nullptr)
    {
        Node2* nextNode = cur->next;
        delete cur;
        cur = nextNode;
        removed++;
    }
    if (left != nullptr)
        left->next = cur;
    else
        head = cur;
    if (cur != nullptr)
        cur->prev = left;
    return removed;
}

void insertKAt2(Node2*& head, int index, const int* values, int k)
{
    for (int i = 0; i < k; i++)
        insertAt2(head, index + i, values[i]);
}

void insertionSort2(Node2*& head, bool ascending)
{
    Node2* sorted = nullptr;
    Node2* cur = head;
    while (cur != nullptr)
    {
        Node2* nextNode = cur->next;
        cur->prev = nullptr;
        cur->next = nullptr;
        if (sorted == nullptr ||
            inOrder(cur->key, sorted->key, ascending))
        {
            cur->next = sorted;
            if (sorted != nullptr)
                sorted->prev = cur;
            sorted = cur;
        }
        else
        {
            Node2* s = sorted;
            while (s->next != nullptr &&
                !inOrder(cur->key, s->next->key, ascending))
                s = s->next;
            cur->next = s->next;
            cur->prev = s;
            if (s->next != nullptr)
                s->next->prev = cur;
            s->next = cur;
        }
        cur = nextNode;
    }
    head = sorted;
}

void duplicateList2(Node2* head)
{
    Node2* cur = head;
    while (cur != nullptr)
    {
        Node2* copy = makeNode2(cur->key, cur, cur->next);
        if (cur->next != nullptr)
            cur->next->prev = copy;
        cur->next = copy;
        cur = copy->next;
    }
}

void destroyList2(Node2*& head)
{
    while (head != nullptr)
    {
        Node2* tmp = head;
        head = head->next;
        delete tmp;
    }
}

// Печать обоих списков и обратного обхода двунаправленного списка
void printBoth(const Node1* head1, const Node2* head2)
{
    cout << "Однонаправленный: ";
    printList1(head1);
    cout << "Двунаправленный:  ";
    printList2(head2);
    cout << "Обратный порядок: ";
    printList2Reverse(head2);
}

// Освобождение обоих списков при завершении работы
int freeAndExit(Node1*& head1, Node2*& head2)
{
    destroyList1(head1);
    destroyList2(head2);
    return 0;
}

int main()
{
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    char prompt[96];

    cout << "После каждой операции в консоль выводятся"
         << " оба списка (пункт 5).\n\n";

    // Пункт 1. Создание однонаправленного и двунаправленного списков
    cout << "=== Пункт 1. Создание списков ===\n";
    int n = 0;
    if (!readIntRange("Введите количество элементов n (0..100):",
        0, 100, n))
        return 0;
    int* initVals = nullptr;
    if (n > 0)
    {
        initVals = new int[n];
        for (int i = 0; i < n; i++)
        {
            snprintf(prompt, sizeof(prompt), "Элемент [%d]:", i);
            if (!readInt(prompt, initVals[i]))
            {
                delete[] initVals;
                return 0;
            }
        }
    }
    cout << "Исходные данные: n = " << n;
    if (n > 0)
    {
        cout << ", элементы";
        for (int i = 0; i < n; i++)
            cout << " " << initVals[i];
    }
    cout << "\n";
    Node1* list1 = createList1(initVals, n);
    Node2* list2 = createList2(initVals, n);
    delete[] initVals;
    printBoth(list1, list2);
    if (!pauseScreen())
        return freeAndExit(list1, list2);

    // Пункт 2. Добавление в начало, в конец и по заданному индексу
    cout << "=== Пункт 2. Добавление в начало, в конец и по индексу ===\n";
    int valFront = 0;
    if (!readInt("Введите значение для добавления в начало:", valFront))
        return freeAndExit(list1, list2);
    pushFront1(list1, valFront);
    pushFront2(list2, valFront);
    cout << "Добавление в начало значения " << valFront << "\n";
    printBoth(list1, list2);

    cout << "\n";
    int valBack = 0;
    if (!readInt("Введите значение для добавления в конец:", valBack))
        return freeAndExit(list1, list2);
    pushBack1(list1, valBack);
    pushBack2(list2, valBack);
    cout << "Добавление в конец значения " << valBack << "\n";
    printBoth(list1, list2);

    cout << "\n";
    int len = getLength1(list1);
    snprintf(prompt, sizeof(prompt),
        "Введите индекс для вставки (0..%d):", len);
    int insIdx = 0;
    int valIdx = 0;
    if (!readIntRange(prompt, 0, len, insIdx) ||
        !readInt("Введите значение для вставки:", valIdx))
        return freeAndExit(list1, list2);
    insertAt1(list1, insIdx, valIdx);
    insertAt2(list2, insIdx, valIdx);
    cout << "Вставка значения " << valIdx
         << " по индексу " << insIdx << "\n";
    printBoth(list1, list2);
    if (!pauseScreen())
        return freeAndExit(list1, list2);

    // Пункт 3. Добавление перед и после элемента с заданным ключом
    cout << "=== Пункт 3. Добавление перед и после"
         << " заданного элемента ===\n";
    int keyBefore = 0;
    int valBefore = 0;
    if (!readInt("Введите ключ элемента, перед которым добавить:",
        keyBefore) ||
        !readInt("Введите новое значение:", valBefore))
        return freeAndExit(list1, list2);
    cout << "Добавление значения " << valBefore
         << " перед ключом " << keyBefore << "\n";
    bool okBefore1 = insertBeforeKey1(list1, keyBefore, valBefore);
    bool okBefore2 = insertBeforeKey2(list2, keyBefore, valBefore);
    if (!okBefore1 || !okBefore2)
        cout << "Элемент с ключом " << keyBefore << " не найден.\n";
    printBoth(list1, list2);

    cout << "\n";
    int keyAfter = 0;
    int valAfter = 0;
    if (!readInt("Введите ключ элемента, после которого добавить:",
        keyAfter) ||
        !readInt("Введите новое значение:", valAfter))
        return freeAndExit(list1, list2);
    cout << "Добавление значения " << valAfter
         << " после ключа " << keyAfter << "\n";
    bool okAfter1 = insertAfterKey1(list1, keyAfter, valAfter);
    bool okAfter2 = insertAfterKey2(list2, keyAfter, valAfter);
    if (!okAfter1 || !okAfter2)
        cout << "Элемент с ключом " << keyAfter << " не найден.\n";
    printBoth(list1, list2);
    if (!pauseScreen())
        return freeAndExit(list1, list2);

    // Пункт 4. Удаление и добавление k элементов с заданного индекса
    cout << "=== Пункт 4. Удаление и добавление"
         << " k элементов с индекса ===\n";
    len = getLength1(list1);
    if (len == 0)
    {
        cout << "Списки пустые, удаление невозможно.\n";
    }
    else
    {
        snprintf(prompt, sizeof(prompt),
            "Введите начальный индекс (0..%d):", len - 1);
        int startIdx = 0;
        if (!readIntRange(prompt, 0, len - 1, startIdx))
            return freeAndExit(list1, list2);
        int maxK = len - startIdx;
        snprintf(prompt, sizeof(prompt),
            "Введите количество элементов k (0..%d):", maxK);
        int k = 0;
        if (!readIntRange(prompt, 0, maxK, k))
            return freeAndExit(list1, list2);

        removeKAt1(list1, startIdx, k);
        removeKAt2(list2, startIdx, k);
        cout << "Удаление k = " << k
             << " элементов с индекса " << startIdx << "\n";
        printBoth(list1, list2);

        cout << "\n";
        if (k > 0)
        {
            int* addVals = new int[k];
            cout << "Введите новые элементы (" << k << " шт.):\n";
            for (int i = 0; i < k; i++)
            {
                snprintf(prompt, sizeof(prompt),
                    "Новый элемент [%d]:", i);
                if (!readInt(prompt, addVals[i]))
                {
                    delete[] addVals;
                    return freeAndExit(list1, list2);
                }
            }
            cout << "Добавляемые элементы:";
            for (int i = 0; i < k; i++)
                cout << " " << addVals[i];
            cout << "\n";
            insertKAt1(list1, startIdx, addVals, k);
            insertKAt2(list2, startIdx, addVals, k);
            delete[] addVals;
        }
        cout << "Добавление k = " << k
             << " элементов с индекса " << startIdx << "\n";
        printBoth(list1, list2);
    }
    if (!pauseScreen())
        return freeAndExit(list1, list2);

    // Пункт 5. Вывод списков после пунктов 2-4
    cout << "=== Пункт 5. Сводный вывод списков после пунктов 2-4 ===\n";
    cout << "Количество элементов: однонаправленный "
         << getLength1(list1) << ", двунаправленный "
         << getLength2(list2) << "\n";
    cout << "Состояние обоих списков после операций"
         << " добавления и удаления:\n";
    printBoth(list1, list2);
    if (!pauseScreen())
        return freeAndExit(list1, list2);

    // Пункт 6. Сортировка методом вставки по возрастанию и по убыванию
    cout << "=== Пункт 6. Сортировка методом вставки ===\n";
    insertionSort1(list1, true);
    insertionSort2(list2, true);
    cout << "Сортировка по возрастанию:\n";
    printBoth(list1, list2);

    cout << "\n";
    insertionSort1(list1, false);
    insertionSort2(list2, false);
    cout << "Сортировка по убыванию:\n";
    printBoth(list1, list2);
    if (!pauseScreen())
        return freeAndExit(list1, list2);

    // Пункт 7. Удвоение списков и освобождение памяти
    cout << "=== Пункт 7. Удвоение списков ===\n";
    duplicateList1(list1);
    duplicateList2(list2);
    printBoth(list1, list2);

    cout << "\n=== Уничтожение списков ===\n";
    destroyList1(list1);
    destroyList2(list2);
    printBoth(list1, list2);

    return 0;
}
