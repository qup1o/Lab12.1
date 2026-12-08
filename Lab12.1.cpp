// Lab 12.1
// Бінарні файли
// Варіант 28

// Сформувати файл даних, компонентами якого є дійсні числа.
// Переписати в інший файл даних ті компоненти, які не можуть бути
// значеннями функції sqrt(x).
// Вивести на екран вміст результуючого файлу.

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int    InputInt(const string& prompt, const int low, const int high);
double InputDouble(const string& prompt);
string InputFileName(const string& prompt);
bool   CanBeSqrtValue(const double x);
int    CreateBFile(const string& fname);
bool   PrintBFile(const string& fname, ostream& out);
int    CopyNotSqrtValues(const string& fname, const string& gname);
void   PrintMenu();

int main()
{
    string fname = InputFileName("Enter name of the first file: ");
    if (fname.empty())                           // кінець вводу
        return 1;

    int choice;
    do
    {
        PrintMenu();
        choice = InputInt("Your choice: ", 0, 4);

        switch (choice)
        {
        case 1:
        {
            const int n = CreateBFile(fname);
            if (n < 0)
                cout << "Error: cannot write to the file" << endl;
            else
                cout << "File created, components: " << n << endl;
            break;
        }
        case 2:
            if (!PrintBFile(fname, cout))
                cout << "Error: file \"" << fname << "\" cannot be opened" << endl;
            break;
        case 3:
        {
            const string gname = InputFileName("Enter name of the second file: ");
            if (gname.empty())
                return 1;
            if (gname == fname)
            {
                cout << "Error: the second file must differ from the first" << endl;
                break;
            }
            const int n = CopyNotSqrtValues(fname, gname);
            if (n < 0)
                cout << "Error: cannot process the files" << endl;
            else
            {
                cout << "Components that cannot be values of sqrt(x): " << n << endl;
                PrintBFile(gname, cout);
            }
            break;
        }
        case 4:
            fname = InputFileName("Enter name of the first file: ");
            if (fname.empty())
                return 1;
            break;
        }
    } while (choice != 0);

    return 0;
}

// виведення меню
void PrintMenu()
{
    cout << endl
        << "1 - create the first file (the old content will be replaced)" << endl
        << "2 - view the first file" << endl
        << "3 - copy components that cannot be values of sqrt(x)" << endl
        << "4 - change the name of the first file" << endl
        << "0 - exit" << endl;
}

// введення цілого числа з контролем діапазону
int InputInt(const string& prompt, const int low, const int high)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= low && value <= high)
        {
            cin.ignore(10000, '\n');             // очищуємо буфер клавіатури
            return value;
        }
        if (cin.eof())                           // кінець вводу - уникаємо зациклення
            return low;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: enter an integer from " << low << " to " << high << endl;
    }
}

// введення дійсного числа
double InputDouble(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(10000, '\n');
            return value;
        }
        if (cin.eof())
            return 0;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: enter a real number" << endl;
    }
}

// введення непорожнього імені файлу (порожній рядок - ознака кінця вводу)
string InputFileName(const string& prompt)
{
    string fname;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, fname))
            return "";
        if (!fname.empty())
            return fname;
        cout << "Error: the file name must not be empty" << endl;
    }
}

// чи може число x бути значенням функції sqrt(x):
// арифметичний квадратний корінь не набуває від'ємних значень
bool CanBeSqrtValue(const double x)
{
    return x >= 0;
}

// формування бінарного файлу з дійсних чисел, введених з клавіатури;
// повертає кількість записаних компонентів або -1, якщо файл не відкрито
int CreateBFile(const string& fname)
{
    ofstream fout(fname, ios::binary);
    if (!fout)
        return -1;

    int n = 0;
    char answer;
    do
    {
        const double x = InputDouble("Enter a real number: ");
        fout.write(reinterpret_cast<const char*>(&x), sizeof(x));   // запис компонента
        n++;

        cout << "Add one more number? (y/n): ";
        cin >> answer;
        cin.ignore(10000, '\n');
    } while (answer == 'y' || answer == 'Y');

    return fout ? n : -1;
}

// виведення компонентів бінарного файлу на екран; false - файл не відкрито
bool PrintBFile(const string& fname, ostream& out)
{
    ifstream fin(fname, ios::binary);
    if (!fin)
        return false;

    double x;
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(x)))   // послідовне читання
        out << x << endl;
    return true;
}

// переписування у файл gname тих компонентів файлу fname, які не можуть бути
// значеннями sqrt(x); повертає кількість переписаних компонентів
// або -1, якщо файли не відкрито
int CopyNotSqrtValues(const string& fname, const string& gname)
{
    ifstream fin(fname, ios::binary);
    ofstream fout(gname, ios::binary);
    if (!fin || !fout)
        return -1;

    int k = 0;
    double x;
    while (fin.read(reinterpret_cast<char*>(&x), sizeof(x)))
        if (!CanBeSqrtValue(x))
        {
            fout.write(reinterpret_cast<const char*>(&x), sizeof(x));
            k++;
        }
    return fout ? k : -1;
}
