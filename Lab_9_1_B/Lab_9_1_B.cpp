// Варіант 15.
// 1. Обчислити найбільший середній бал
// (порівнюючи середні бали для кожного студента).
// 2. Обчислити процент студентів, які отримали 
// з фізики оцінки “5” або “4”.

#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

// Перелік для спеціальностей
enum Specialnist { KN, INF, ME, FI, TN };

// Масив рядків для виводу спеціальностей
string specStr[] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

// Визначення структури з ОБ'ЄДНАННЯМ (Рівень В)
struct Student {
    string prizv;
    int kurs;
    Specialnist spec;
    int fizyka;
    int matematyka;

    // Анонімне об'єднання для третьої оцінки
    union {
        int programuvannya;   // для КН
        int chyselni_metody;  // для ІНФ
        int pedagogika;       // для МЕ, ФІ, ТН
    };
};

// Прототипи функцій
void Create(Student* p, const int N);
void Print(Student* p, const int N);
double MaxAverageGrade(Student* p, const int N);
double PercentPhysicsGoodGrades(Student* p, const int N);

int main() {
    // Забезпечення відображення кирилиці (кодування 1251)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів N: ";
    cin >> N;

    // Створення динамічного масиву структур
    Student* p = new Student[N];

    // Формування масиву
    Create(p, N);

    // Вивід масиву у вигляді великої таблиці
    Print(p, N);

    // Варіант 15, Завдання 1: найбільший середній бал
    double maxAvg = MaxAverageGrade(p, N);
    cout << "Найбільший середній бал серед студентів: " << setprecision(2) << fixed << maxAvg << endl;

    // Варіант 15, Завдання 2: процент студентів з оцінками 5 або 4 з фізики
    double percent = PercentPhysicsGoodGrades(p, N);
    cout << "Процент студентів, які отримали з фізики оцінки \"5\" або \"4\": " << setprecision(2) << fixed << percent << "%" << endl;

    // Звільнення пам'яті
    delete[] p;

    return 0;
}

// Функція введення даних (з урахуванням спеціальності)
void Create(Student* p, const int N) {
    int ispec;
    for (int i = 0; i < N; i++) {
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.get();  // очищуємо буфер клавіатури
        cin.sync(); // бо залишаються символи "кінець рядка"

        cout << "  прізвище: "; getline(cin, p[i].prizv);
        cout << "  курс: "; cin >> p[i].kurs;
        cout << "  спеціальність (0 - КН, 1 - ІНФ, 2 - МЕ, 3 - ФІ, 4 - ТН): ";
        cin >> ispec;
        p[i].spec = (Specialnist)ispec;

        cout << "  оцінка з фізики: "; cin >> p[i].fizyka;
        cout << "  оцінка з математики: "; cin >> p[i].matematyka;

        // Введення третьої оцінки залежно від спеціальності
        switch (p[i].spec) {
        case KN:
            cout << "  оцінка з програмування: ";
            cin >> p[i].programuvannya;
            break;
        case INF:
            cout << "  оцінка з чисельних методів: ";
            cin >> p[i].chyselni_metody;
            break;
        case ME:
        case FI:
        case TN:
            cout << "  оцінка з педагогіки: ";
            cin >> p[i].pedagogika;
            break;
        }
        cout << endl;
    }
}

// Функція виводу таблиці (9 колонок)
void Print(Student* p, const int N) {
    cout << "=========================================================================================================" << endl;

    // Шапка таблиці
    cout << "| " << setw(2) << left << "№"
        << " | " << setw(15) << left << "Прізвище"
        << " | " << setw(4) << left << "Курс"
        << " | " << setw(25) << left << "Спеціальність"
        << " | " << setw(6) << left << "Фізика"
        << " | " << setw(6) << left << "Матем."
        << " | " << setw(8) << left << "Програм."
        << " | " << setw(9) << left << "Чис. мет."
        << " | " << setw(8) << left << "Педагог." << " |" << endl;

    cout << "---------------------------------------------------------------------------------------------------------" << endl;

    // Вивід даних
    for (int i = 0; i < N; i++) {
        cout << "| " << setw(2) << right << i + 1
            << " | " << setw(15) << left << p[i].prizv
            << " | " << setw(4) << right << p[i].kurs
            << " | " << setw(25) << left << specStr[p[i].spec]
            << " | " << setw(6) << right << p[i].fizyka
            << " | " << setw(6) << right << p[i].matematyka;

        // Вивід третьої оцінки у відповідну колонку
        switch (p[i].spec) {
        case KN:
            cout << " | " << setw(8) << right << p[i].programuvannya
                << " | " << setw(9) << right << ""
                << " | " << setw(8) << right << "" << " |" << endl;
            break;
        case INF:
            cout << " | " << setw(8) << right << ""
                << " | " << setw(9) << right << p[i].chyselni_metody
                << " | " << setw(8) << right << "" << " |" << endl;
            break;
        case ME:
        case FI:
        case TN:
            cout << " | " << setw(8) << right << ""
                << " | " << setw(9) << right << ""
                << " | " << setw(8) << right << p[i].pedagogika << " |" << endl;
            break;
        }
    }
    cout << "=========================================================================================================" << endl;
    cout << endl;
}

// Варіант 15.1: Обчислити найбільший середній бал (враховуючи union)
double MaxAverageGrade(Student* p, const int N) {
    double maxAvg = 0;
    for (int i = 0; i < N; i++) {
        double currentAvg = 0;

        // Знаходимо третю оцінку залежно від спеціальності
        if (p[i].spec == KN) {
            currentAvg = (p[i].fizyka + p[i].matematyka + p[i].programuvannya) / 3.0;
        }
        else if (p[i].spec == INF) {
            currentAvg = (p[i].fizyka + p[i].matematyka + p[i].chyselni_metody) / 3.0;
        }
        else {
            currentAvg = (p[i].fizyka + p[i].matematyka + p[i].pedagogika) / 3.0;
        }

        if (currentAvg > maxAvg) {
            maxAvg = currentAvg;
        }
    }
    return maxAvg;
}

// Варіант 15.2: Обчислити процент студентів, які отримали з фізики оцінки "5" або "4"
double PercentPhysicsGoodGrades(Student* p, const int N) {
    int k = 0;
    for (int i = 0; i < N; i++) {
        if (p[i].fizyka == 5 || p[i].fizyka == 4) {
            k++;
        }
    }

    if (N == 0) return 0.0;
    return 100.0 * k / N;
}