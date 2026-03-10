#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;

enum Spec { ME, MF, FI, IM, KN };

struct Student {
    string prizv;
    unsigned kurs;
    Spec spec;
    unsigned phys;
    unsigned math;
    union {
        unsigned program;    // для КН
        unsigned nummethtod; // для ІМ
        unsigned pedagogy;   // для інших спеціальностей
    };
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
void InputThirdSubject(Student& p);
unsigned GetThirdSubjectGrade(const Student& p);
void Sort(Student* p, const int N);
int* IndexSort(Student* p, const int N);
void PrintIndexSorted(Student* p, int* I, const int N);
int BinSearch(Student* p, const int N, const string prizv, const unsigned grade);    

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Кількість студентів: ";
    cin >> N;

    Student* p = new Student[N];
	string prizv;
    int found;
    unsigned grade;

    int menuItem;
    do {
        cout << "\nМеню:" << endl;
        cout << "[1] Ввести дані" << endl;
        cout << "[2] Вивести дані" << endl;
        cout << "[3] Впорядкувати дані (фізичне)" << endl;
        cout << "[4] Індексне впорядкування" << endl;
		cout << "[5] Бінарний пошук" << endl;   
        cout << "[0] Вихід" << endl;
        cout << "Введіть значення: "; cin >> menuItem;
        cout << endl;

        switch (menuItem) {
        case 1: Create(p, N); break;
        case 2: Print(p, N); break;
        case 3: Sort(p, N); cout << "Дані впорядковано." << endl; break;
        case 4: {
            int* idx = IndexSort(p, N);
            PrintIndexSorted(p, idx, N);
            delete[] idx;
            break;
        }
        case 5:
        {
            cout << "Введіть ключі пошуку:" << endl;
            cin.ignore();
			cout << "Прізвище: "; getline(cin, prizv);
			cout << "Оцінка з третьої дисципліни: "; cin >> grade;
            if ((found = BinSearch(p, N, prizv, grade)) != -1)
                cout << "Знайдено студента в позиції " << found + 1 << "." << endl;
            else
                cout << "Студента не знайдено." << endl;
            break;
        }
        case 0: break;
        default: cout << "Невірне значення." << endl;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}


void InputThirdSubject(Student& p) {
    switch (p.spec) {
    case KN: cout << "Оцінка з програмування: "; cin >> p.program; break;
    case IM: cout << "Оцінка з чисельних методів: "; cin >> p.nummethtod; break;
    default: cout << "Оцінка з педагогіки: "; cin >> p.pedagogy; break;
    }
}

unsigned GetThirdSubjectGrade(const Student& p) {
    switch (p.spec) {
    case KN: return p.program;
    case IM: return p.nummethtod;
    default: return p.pedagogy;
    }
}

void Create(Student* p, const int N) {
    int spec;
    for (int i = 0; i < N; i++) {
        cout << "Студент #" << i + 1 << ":" << endl;
        cin.ignore();
        cout << "Прізвище: "; getline(cin, p[i].prizv);
        cout << "Курс: "; cin >> p[i].kurs;
        cout << "Спеціальність (0 - МЕ, 1 - МФ, 2 - ФІ, 3 - ІМ, 4 - КН): ";
        cin >> spec;
        p[i].spec = (Spec)spec;
        cout << "Оцінка з фізики: "; cin >> p[i].phys;
        cout << "Оцінка з математики: "; cin >> p[i].math;
        InputThirdSubject(p[i]);
    }
}

void Print(Student* p, int N) {
    cout << "\n" << string(69, '=') << endl;
    cout << "| # |   Прізвище   | Курс | Спец | Фіз | Мат | Прогр | Числ | Педаг |" << endl;
    cout << string(69, '-') << endl;
    string specNames[] = { "ME", "MF", "FI", "IM", "KN" };

    for (int i = 0; i < N; i++) {
        cout << "|" << setw(2) << i + 1 << " | " << setw(12) << p[i].prizv << " | " << setw(4) << p[i].kurs << " | "
            << setw(4) << specNames[p[i].spec] << " | " << setw(3) << p[i].phys << " | " << setw(3) << p[i].math << " | ";
        if (p[i].spec == KN) cout << setw(5) << p[i].program << " | " << setw(4) << "-" << " | " << setw(5) << "-" << " |";
        else if (p[i].spec == IM) cout << setw(5) << "-" << " | " << setw(4) << p[i].nummethtod << " | " << setw(5) << "-" << " |";
        else cout << setw(5) << "-" << " | " << setw(4) << "-" << " | " << setw(5) << p[i].pedagogy << " |";
        cout << endl;
    }
    cout << string(69, '=') << endl;
}

void Sort(Student* p, const int N) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            unsigned g1 = GetThirdSubjectGrade(p[j]), g2 = GetThirdSubjectGrade(p[j + 1]);
            if ((g1 < g2) || (g1 == g2 && p[j].spec > p[j + 1].spec) || (g1 == g2 && p[j].spec == p[j + 1].spec && p[j].prizv > p[j + 1].prizv))
                swap(p[j], p[j + 1]);
        }
    }
}

int* IndexSort(Student* p, const int N) {
    int* I = new int[N];
    for (int i = 0; i < N; i++) I[i] = i;
    for (int i = 1; i < N; i++) {
        int value = I[i];
        unsigned gVal = GetThirdSubjectGrade(p[value]);
        int j = i - 1;
        for (; j >= 0; j--) {
            unsigned gJ = GetThirdSubjectGrade(p[I[j]]);
            if ((gJ < gVal) || (gJ == gVal && p[I[j]].spec > p[value].spec) || (gJ == gVal && p[I[j]].spec == p[value].spec && p[I[j]].prizv > p[value].prizv))
                I[j + 1] = I[j];
            else break;
        }
        I[j + 1] = value;
    }
    return I;
}

void PrintIndexSorted(Student* p, int* I, const int N) {
    cout << "\nІндексний вивід:" << endl;
    cout << "\n" << string(69, '=') << endl;
    cout << "| # |   Прізвище   | Курс | Спец | Фіз | Мат | Прогр | Числ | Педаг |" << endl;
    string specNames[] = { "ME", "MF", "FI", "IM", "KN" };
    cout << string(69, '=') << endl;
    for (int i = 0; i < N; i++) {
        int idx = I[i]; 
        cout <<  "|" << setw(2)   << i + 1
             << " | " << setw(12) << p[idx].prizv 
             << " | " << setw(4)  << p[idx].kurs 
             << " | " << setw(4)  << specNames[p[idx].spec]
             << " | " << setw(3)  << p[idx].phys 
             << " | " << setw(3)  << p[idx].math 
             << " | ";

        if (p[idx].spec == KN) 
            cout << setw(5) << p[idx].program << 
           " | " << setw(4) << "-" << 
           " | " << setw(5) << "-" << 
           " |";

        else if (p[idx].spec == IM) 
            cout << setw(5) << "-" << 
            " | " << setw(4) << p[idx].nummethtod << 
            " | " << setw(5) << "-" << 
            " |";

        else 
            cout << setw(5) << "-" << 
            " | " << setw(4) << "-" << 
            " | " << setw(5) << p[idx].pedagogy << 
            " |";
        cout << endl;
    }
    cout << string(69, '=') << endl;
}

int BinSearch (Student* p, const int N, const string prizv, const unsigned grade)
{
    int L = 0, R = N - 1;

    while (L <= R)
    {
		int m = (L + R) / 2;
		unsigned mGrade = GetThirdSubjectGrade(p[m]);   
        if ((p[m].prizv == prizv) && (mGrade == grade))
            return m; 
        if ((mGrade < grade) || (mGrade == grade && p[m].prizv < prizv))
            L = m + 1;
        else
			R = m - 1;
    }
	return -1;
}