#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAXLINE = 256;
const int F1_COUNT = 12;

const char* F1_LINES[F1_COUNT] = {
    "Ветер гонит облака, ветер усиливается к вечеру.\n",
    "Осенью листья быстро опадают с деревьев.\n",
    "Тишина.\n",
    "Задача сложная, но задача, как ни странно, решена.\n",
    "На столе лежат книга, ручка и ручка для чертежа.\n",
    "Код проверен дважды, КОД работает без ошибок.\n",
    "Студенты сдают отчет по девятой лабораторной.\n",
    "Лаборатория.\n",
    "Свет в зале погас, потом свет вспыхнул снова.\n",
    "Мост ведет через реку, мосты города освещены.\n",
    "Время идет быстро, студенты ценят время.\n",
    "Утром на улице было прохладно и ясно.\n"
};

// Приведение буквы cp1251 к нижнему регистру
unsigned char toLowerChar(unsigned char ch)
{
    if ((ch >= 'A' && ch <= 'Z') || (ch >= 0xC0 && ch <= 0xDF))
        return (unsigned char)(ch + 32);
    if (ch == 0xA8)
        return 0xB8;
    return ch;
}

// Проверка, входит ли символ в слово (буква или цифра)
bool isWordChar(unsigned char ch)
{
    if ((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z'))
        return true;
    if ((ch >= 'a' && ch <= 'z') || ch >= 0xC0)
        return true;
    return ch == 0xA8 || ch == 0xB8;
}

// Согласная ли буква
bool isConsonant(unsigned char ch)
{
    unsigned char c = toLowerChar(ch);
    const char* s = "бвгджзйклмнпрстфхцчшщbcdfghjklmnpqrstvwxz";
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (c == (unsigned char)s[i])
            return true;
    }
    return false;
}

// Выделение очередного слова из строки с позиции pos
bool extractWord(const char* s, int& pos, char* word)
{
    while (s[pos] != '\0' && !isWordChar((unsigned char)s[pos]))
        pos++;
    int len = 0;
    while (s[pos] != '\0' && isWordChar((unsigned char)s[pos]))
    {
        word[len] = s[pos];
        len++;
        pos++;
    }
    word[len] = '\0';
    return len > 0;
}

// Сравнение двух слов без учета регистра
bool equalWords(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        unsigned char ca = toLowerChar((unsigned char)a[i]);
        unsigned char cb = toLowerChar((unsigned char)b[i]);
        if (ca != cb)
            return false;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

// Проверка наличия в строке слова, совпадающего с первым
bool hasFirstWordRepeat(const char* line)
{
    int pos = 0;
    char first[MAXLINE];
    char word[MAXLINE];
    if (!extractWord(line, pos, first))
        return false;
    while (extractWord(line, pos, word))
    {
        if (equalWords(first, word))
            return true;
    }
    return false;
}

// Формирование исходного файла F1
bool createFileF1(const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL)
        return false;
    for (int i = 0; i < F1_COUNT; i++)
        fputs(F1_LINES[i], f);
    fclose(f);
    return true;
}

// Печать содержимого текстового файла
bool printFile(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
        return false;
    char buf[MAXLINE];
    int num = 0;
    while (fgets(buf, MAXLINE, f) != NULL)
    {
        num++;
        cout << num << ": " << buf;
        if (buf[strlen(buf) - 1] != '\n')
            cout << "\n";
    }
    if (num == 0)
        cout << "Файл пуст.\n";
    fclose(f);
    return true;
}

// Копирование строк с повтором первого слова из F1 в F2
int copyMatchingLines(const char* srcName, const char* dstName)
{
    FILE* in = fopen(srcName, "r");
    if (in == NULL)
        return -1;
    FILE* out = fopen(dstName, "w");
    if (out == NULL)
    {
        fclose(in);
        return -1;
    }
    char buf[MAXLINE];
    int copied = 0;
    while (fgets(buf, MAXLINE, in) != NULL)
    {
        if (hasFirstWordRepeat(buf))
        {
            fputs(buf, out);
            copied++;
        }
    }
    fclose(in);
    fclose(out);
    return copied;
}

// Подсчет согласных букв в последней строке файла F2
int countConsonantsLast(const char* filename, char* lastLine)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
        return -1;
    char buf[MAXLINE];
    bool hasLine = false;
    while (fgets(buf, MAXLINE, f) != NULL)
    {
        strcpy(lastLine, buf);
        hasLine = true;
    }
    fclose(f);
    if (!hasLine)
        return -1;
    lastLine[strcspn(lastLine, "\r\n")] = '\0';
    int count = 0;
    for (int i = 0; lastLine[i] != '\0'; i++)
    {
        if (isConsonant((unsigned char)lastLine[i]))
            count++;
    }
    return count;
}

int main()
{
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    if (!createFileF1("F1.txt"))
    {
        cout << "Ошибка создания файла F1.txt.\n";
        return 1;
    }
    cout << "Содержимое файла F1.txt:\n";
    printFile("F1.txt");
    int copied = copyMatchingLines("F1.txt", "F2.txt");
    if (copied < 0)
    {
        cout << "Ошибка копирования в файл F2.txt.\n";
        return 1;
    }
    cout << "Содержимое файла F2.txt:\n";
    printFile("F2.txt");
    if (copied == 0)
    {
        cout << "Файл F2.txt пуст, подсчет не выполняется.\n";
        return 0;
    }
    char lastLine[MAXLINE];
    int cons = countConsonantsLast("F2.txt", lastLine);
    cout << "Последняя строка F2: " << lastLine << "\n";
    cout << "Количество согласных букв: " << cons << "\n";
    return 0;
}
