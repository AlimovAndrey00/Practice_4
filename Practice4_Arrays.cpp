// Алимов Андрей Максимович, УИБО-02-25
// Практическая работа 4. Массивы и строки
#include <iostream>
#include <string>
#include <sstream>
#include <clocale>
#include <iomanip>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Считываем целое число, пока пользователь не введет его правильно.
bool readInt(const string& prompt, int& number)
{
    string line;
    char extra;
    while (true)
    {
        cout << prompt;
        if (!getline(cin, line))
            return false;
        istringstream input(line);
        if (input >> number && !(input >> extra))
            return true;
        cout << "Ошибка: введите целое число.\n";
    }
}

// Одномерный массив из пяти элементов.
bool arrayTask()
{
    long long numbers[5]{};
    cout << "\nВведите 5 целых чисел.\n";
    for (int i = 0; i < 5; i++)
    {
        int value;
        if (!readInt("Элемент " + to_string(i + 1) + ": ", value))
            return false;
        numbers[i] = value;
    }

    cout << "Исходный массив: ";
    for (int i = 0; i < 5; i++)
        cout << numbers[i] << " ";
    cout << "\nПервый элемент (индекс 0): " << numbers[0] << '\n';
    cout << "Последний элемент (индекс 4): " << numbers[4] << '\n';

    long long sum = 0;
    long long minNumber = numbers[0], maxNumber = numbers[0];
    for (long long number : numbers)
    {
        sum += number;
        if (number < minNumber) minNumber = number;
        if (number > maxNumber) maxNumber = number;
    }
    cout << "Сумма: " << sum << '\n';
    cout << "Среднее: " << fixed << setprecision(2) << sum / 5.0 << '\n';
    cout << "Минимум: " << minNumber << "\nМаксимум: " << maxNumber << '\n';

    // При переборе по значению сам массив не изменяется.
    cout << "Элементы + 3 (копии): ";
    for (long long number : numbers)
    {
        number += 3;
        cout << number << " ";
    }
    cout << "\nМассив после перебора по значению: ";
    for (long long number : numbers)
        cout << number << " ";

    // Ссылка позволяет изменить оригинал.
    for (long long& number : numbers)
        number += 3;
    cout << "\nМассив после изменения по ссылке: ";
    for (long long number : numbers)
        cout << number << " ";
    cout << '\n';
    return true;
}

// Двумерный массив 3 на 3.
bool matrixTask()
{
    int matrix[3][3]{};
    cout << "\nВведите элементы матрицы 3 x 3.\n";
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (!readInt("[" + to_string(i + 1) + ", " + to_string(j + 1) + "]: ", matrix[i][j]))
                return false;

    cout << "Матрица:\n";
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            cout << setw(12) << matrix[i][j];
        cout << '\n';
    }
    cout << "Элемент второй строки, третьего столбца: " << matrix[1][2] << '\n';

    long long total = 0, diagonal = 0;
    for (auto& row : matrix)
        for (int number : row)
            total += number;
    for (int i = 0; i < 3; i++)
        diagonal += matrix[i][i];
    cout << "Сумма всех элементов: " << total << '\n';
    cout << "Сумма главной диагонали: " << diagonal << '\n';
    cout << "Транспонированная матрица:\n";
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
            cout << setw(12) << matrix[j][i];
        cout << '\n';
    }
    return true;
}

// Массив char: 19 ASCII-символов и один нулевой символ.
bool charTask()
{
    const int maxSize = 20;
    char text[maxSize]{};
    string input;
    while (true)
    {
        cout << "\nВведите текст латиницей (до 19 ASCII-символов): ";
        if (!getline(cin, input)) return false;
        bool ascii = true;
        for (unsigned char ch : input)
            if (ch > 127 || ch == 0) ascii = false;
        if (ascii && input.size() < maxSize) break;
        cout << "Ошибка: используйте не более 19 ASCII-символов.\n";
    }
    // Копируем текст в массив и добавляем конец строки.
    for (size_t i = 0; i < input.size(); i++)
        text[i] = input[i];
    text[input.size()] = '\0';
    cout << "Массив символов: " << text << '\n';
    cout << "Коды ASCII (включая конец строки): ";
    for (size_t i = 0; i <= input.size(); i++)
        cout << static_cast<int>(static_cast<unsigned char>(text[i])) << " ";
    cout << "\nДлина без нулевого символа: " << input.size() << '\n';
    return true;
}

// Работа со строкой, в том числе с русским текстом в UTF-8.
bool stringTask()
{
    string text, search, replacement;
    cout << "\nВведите строку: ";
    if (!getline(cin, text)) return false;
    cout << "Исходная строка: " << text << '\n';
    cout << "Длина в байтах: " << text.size() << '\n';

    istringstream words(text);
    string word;
    int count = 0;
    while (words >> word) count++;
    cout << "Количество слов: " << count << '\n';

    cout << "Введите фрагмент для замены: ";
    if (!getline(cin, search)) return false;
    if (search.empty())
    {
        cout << "Пустой фрагмент - замена не выполняется.\n";
        return true;
    }
    size_t position = text.find(search);
    if (position == string::npos)
    {
        cout << "Фрагмент не найден.\n";
        return true;
    }
    cout << "Введите новый фрагмент: ";
    if (!getline(cin, replacement)) return false;
    text.replace(position, search.size(), replacement);
    cout << "После замены: " << text << '\n';
    return true;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#else
    setlocale(LC_ALL, "");
#endif
    cout << "Практическая работа 4. Массивы и строки\n";
    cout << "Алимов Андрей, УИБО-02-25\n";
    int choice = -1;
    bool active = true;
    do
    {
        cout << "\n1 - Одномерный массив\n"
             << "2 - Двумерный массив\n"
             << "3 - Массив символов\n"
             << "4 - Строки\n"
             << "0 - Выход\n";
        if (!readInt("Выберите раздел: ", choice)) break;
        switch (choice)
        {
        case 1: active = arrayTask(); break;
        case 2: active = matrixTask(); break;
        case 3: active = charTask(); break;
        case 4: active = stringTask(); break;
        case 0: break;
        default: cout << "Такого раздела нет.\n";
        }
    } while (choice != 0 && active);
    cout << "Работа завершена.\n";
    return 0;
}
