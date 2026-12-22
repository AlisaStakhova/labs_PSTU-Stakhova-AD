#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

// sqrt(1 - 0.4*x^2) - asin(x) = 0, x принадлежит [0; 1].
// Точность eps = 0.000001.

const double EPS = 0.000001;
const double A = 0.0;
const double B = 1.0;
const double ROOT_FROM_TASK = 0.7672;

double f(double x) {
    return sqrt(1.0 - 0.4 * x * x) - asin(x);
}

double df(double x) {
    return -0.4 * x / sqrt(1.0 - 0.4 * x * x)
           - 1.0 / sqrt(1.0 - x * x);
}

double ddf(double x) {
    return -0.4 / pow(1.0 - 0.4 * x * x, 1.5)
           - x / pow(1.0 - x * x, 1.5);
}

// Преобразование для метода простой итерации:
// x = phi(x) = sin(sqrt(1 - 0.4*x*x)).
double phi(double x) {
    return sin(sqrt(1.0 - 0.4 * x * x));
}

double bisection() {
    double a = A, b = B;
    int step = 1;

    cout << "\nМЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ\n";
    cout << "Шаг\t a\t\t b\t\t x\t\t f(x)\n";

    while ((b - a) / 2.0 > EPS) {
        double x = (a + b) / 2.0;
        double fx = f(x);

        cout << step++ << '\t'
             << a << '\t' << b << '\t'
             << x << '\t' << fx << '\n';

        if (f(a) * fx < 0.0)
            b = x;
        else
            a = x;
    }

    return (a + b) / 2.0;
}

double newton() {
    // Начальное приближение x0 = 0.9:
    // f(0.9) и f''(0.9) имеют одинаковый знак.
    double x = 0.9;
    int step = 1;

    cout << "\nМЕТОД НЬЮТОНА\n";
    cout << "Формула: x(n+1) = x(n) - f(x(n))/f'(x(n))\n";
    cout << "Шаг\t x(n)\t\t f(x)\t\t f'(x)\t\t x(n+1)\t\t |разность|\n";

    while (true) {
        double fx = f(x);
        double dfx = df(x);

        if (fabs(dfx) < 1e-14) {
            cout << "Производная слишком близка к нулю.\n";
            return x;
        }

        double nextX = x - fx / dfx;
        double difference = fabs(nextX - x);

        cout << step++ << '\t' << x << '\t' << fx << '\t'
             << dfx << '\t' << nextX << '\t' << difference << '\n';

        if (difference <= EPS)
            return nextX;

        x = nextX;
        if (step > 1000) {
            cout << "Превышено допустимое число итераций.\n";
            return x;
        }
    }
}

double simpleIteration() {
    double x = 0.5;
    int step = 1;

    cout << "\nМЕТОД ПРОСТОЙ ИТЕРАЦИИ\n";
    cout << "Формула: x(n+1) = sin(sqrt(1 - 0.4*x(n)^2))\n";
    cout << "Шаг\t x(n)\t\t x(n+1)\t\t |разность|\n";

    while (true) {
        double nextX = phi(x);
        double difference = fabs(nextX - x);

        cout << step++ << '\t' << x << '\t'
             << nextX << '\t' << difference << '\n';

        if (difference <= EPS)
            return nextX;

        x = nextX;
        if (step > 1000) {
            cout << "Превышено допустимое число итераций.\n";
            return x;
        }
    }
}

void printResult(const string& method, double root) {
    cout << "\n" << method << '\n';
    cout << "Найденный корень:       " << root << '\n';
    cout << "Значение из условия:    " << ROOT_FROM_TASK << '\n';
    cout << "Отклонение от 0.7672:   " << fabs(root - ROOT_FROM_TASK) << '\n';
    cout << "Проверка f(x):          " << f(root) << "\n";
}

void checkInterval() {
    cout << "ПРОВЕРКА ИНТЕРВАЛА\n";
    cout << "f(0) = " << f(0.0) << " > 0\n";
    cout << "f(1) = " << f(1.0) << " < 0\n";
    cout << "Функция непрерывна на [0; 1], поэтому на отрезке есть корень.\n";
    cout << "На рассматриваемом отрезке функция убывает, следовательно корень единственный.\n";
}

void geometryTable() {
    // Таблица точек для геометрической интерпретации графика y=f(x).
    cout << "\nТАБЛИЦА ДЛЯ ГЕОМЕТРИЧЕСКОЙ ИНТЕРПРЕТАЦИИ y = f(x)\n";
    cout << "x\t\tf(x)\n";
    for (int i = 0; i <= 20; ++i) {
        double x = i / 20.0;
        cout << x << '\t' << f(x) << '\n';
    }

    cout << "\nДля метода простой итерации можно сравнить графики y = phi(x) и y = x:\n";
    cout << "x\t\tphi(x)\t\ty=x\n";
    for (int i = 0; i <= 12; ++i) {
        double x = 0.4 + i * 0.05;
        cout << x << '\t' << phi(x) << '\t' << x << '\n';
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    cout << fixed << setprecision(8);

    checkInterval();

    double root1 = bisection();
    printResult("РЕЗУЛЬТАТ МЕТОДА ПОЛОВИННОГО ДЕЛЕНИЯ", root1);

    double root2 = newton();
    printResult("РЕЗУЛЬТАТ МЕТОДА НЬЮТОНА", root2);

    double root3 = simpleIteration();
    printResult("РЕЗУЛЬТАТ МЕТОДА ПРОСТОЙ ИТЕРАЦИИ", root3);

    cout << "\nСРАВНЕНИЕ ТРЁХ МЕТОДОВ\n";
    cout << "Половинное деление: " << root1 << '\n';
    cout << "Ньютон:             " << root2 << '\n';
    cout << "Простая итерация:   " << root3 << '\n';

    geometryTable();

    cout << "\nПроизводные, используемые в методе Ньютона:\n";
    cout << "f'(x) = -0.4*x/sqrt(1-0.4*x^2) - 1/sqrt(1-x^2)\n";
    cout << "f''(x) = -0.4/(1-0.4*x^2)^(3/2) - x/(1-x^2)^(3/2)\n";

    return 0;
}
