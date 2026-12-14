#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAXLEN = 256;

// Ввод целого числа в заданном диапазоне
bool readInt(const char* msg, int lo, int hi, int& out)
{
    char buf[MAXLEN];
    int ok = 0;
    while (ok == 0)
    {
        cout << msg << endl;
        cin.getline(buf, MAXLEN);
        if (cin.fail())
        {
            if (cin.eof())
            {
                return false;
            }
            cin.clear();
            cin.ignore(10000, '\n');
        }
        else
        {
            char* endPtr = nullptr;
            long val = strtol(buf, &endPtr, 10);
            int valid = (endPtr != buf);
            while (*endPtr == ' ' || *endPtr == '\t' || *endPtr == '\r')
            {
                endPtr++;
            }
            if (valid && *endPtr == '\0' && val >= lo && val <= hi)
            {
                out = (int)val;
                ok = 1;
            }
        }
        if (ok == 0)
        {
            cout << "Введено " << buf << ", ошибка. Введите число от "
                 << lo << " до " << hi << "." << endl;
        }
    }
    return true;
}

// Формирование динамического массива строк
char** createArray(int n)
{
    char** arr = new char*[n];
    char buf[MAXLEN];
    cout << "Введите строки массива:" << endl;
    for (int i = 0; i < n; i++)
    {
        cin.getline(buf, MAXLEN);
        if (cin.fail() && !cin.eof())
        {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        int len = (int)strlen(buf);
        arr[i] = new char[len + 1];
        strcpy(arr[i], buf);
    }
    return arr;
}

// Печать массива строк с номерами
void printArray(char** arr, int n)
{
    if (n == 0 || arr == nullptr)
    {
        cout << "Массив пуст" << endl;
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            cout << i + 1 << ": " << arr[i] << endl;
        }
    }
    cout << endl;
}

// Удаление строки с заданным номером (нумерация с 1)
char** removeRow(char** arr, int n, int pos, int& newN)
{
    newN = n - 1;
    char** res = nullptr;
    if (newN > 0)
    {
        res = new char*[newN];
        int k = 0;
        for (int i = 0; i < n; i++)
        {
            if (i != pos - 1)
            {
                int len = (int)strlen(arr[i]);
                res[k] = new char[len + 1];
                strcpy(res[k], arr[i]);
                k++;
            }
        }
    }
    return res;
}

// Освобождение динамической памяти массива строк
void deleteArray(char**& arr, int n)
{
    if (arr != nullptr)
    {
        for (int i = 0; i < n; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
    }
    arr = nullptr;
}

int main()
{
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    int n = 0;
    bool ok = readInt("Введите количество строк (1..50):", 1, 50, n);
    if (!ok)
    {
        cout << "Ввод прерван." << endl;
        return 0;
    }
    cout << "Количество строк n = " << n << endl;
    char** arr = createArray(n);

    cout << "\nИсходный массив строк:\n";
    printArray(arr, n);

    int pos = 0;
    ok = readInt("Введите номер удаляемой строки:", 1, n, pos);
    if (!ok)
    {
        deleteArray(arr, n);
        cout << "Ввод прерван." << endl;
        return 0;
    }
    cout << "Номер удаляемой строки: " << pos << endl;

    int newN = 0;
    char** res = removeRow(arr, n, pos, newN);
    deleteArray(arr, n);

    cout << "\nМассив после удаления строки " << pos << ":\n";
    printArray(res, newN);

    deleteArray(res, newN);
    cout << "Память освобождена." << endl;

    return 0;
}
