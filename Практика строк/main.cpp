#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>
#include <locale>
#include <windows.h> 

using namespace std;

// Изменяем функцию проверки пробела
bool isSpaceChar(unsigned char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

// Изменяем функцию проверки на букву/цифру
bool isAlphaNumChar(unsigned char c) {

    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || (c >= 192 && c <= 255); 
}

// Функция для преобразования русских строчных букв к заглавным 
char toUpperRussian(unsigned char c) {
    switch (c) {
        // а-п (224-239)
    case 224: return 192; 
    case 225: return 193; 
    case 226: return 194; 
    case 227: return 195; 
    case 228: return 196; 
    case 229: return 197; 
    case 230: return 198; 
    case 231: return 199; 
    case 232: return 200; 
    case 233: return 201; 
    case 234: return 202; 
    case 235: return 203; 
    case 236: return 204; 
    case 237: return 205; 
    case 238: return 206; 
    case 239: return 207; 

        // р-я (240-255)
    case 240: return 208; 
    case 241: return 209; 
    case 242: return 210; 
    case 243: return 211; 
    case 244: return 212; 
    case 245: return 213; 
    case 246: return 214;  
    case 247: return 215; 
    case 248: return 216; 
    case 249: return 217; 
    case 250: return 218; 
    case 251: return 219; 
    case 252: return 220; 
    case 253: return 221; 
    case 254: return 222; 
    case 255: return 223; 

        // ё (отдельно)
    case 184: return 168; 

    default: return c;
    }
}

// Функция для преобразования русских заглавных букв к строчным
char toLowerRussian(unsigned char c) {

    if (c >= 192 && c <= 207) {
        return c + 32; 
    }

    else if (c >= 208 && c <= 223) {
        return c + 80; 
    }

    else if (c == 197) {
        return 229; 
    }
    return c;
}

// Функция для преобразования строки 
string processString(const string& input) {

    if (input.empty()) {
        return "Строка пуста!";
    }

    string result = input;
    bool newWord = true;

    for (size_t i = 0; i < result.length(); i++) {
        unsigned char c = result[i];

        if (isSpaceChar(c)) {
            newWord = true;
        }
        else {
            if (newWord) {
                
                if (c >= 224 && c <= 255) { 
                    result[i] = toUpperRussian(c);
                }
                else if (c >= 'a' && c <= 'z') { 
                    result[i] = toupper(c);
                }
                else if (c >= 192 && c <= 223) { 
                }
                else if (c >= 'A' && c <= 'Z') { 
                }
                newWord = false;
            }
            else {
                if (c >= 192 && c <= 223) {
                    result[i] = toLowerRussian(c);
                }
                else if (c >= 'A' && c <= 'Z') { 
                    result[i] = tolower(c);
                }
                else if (c >= 224 && c <= 255) { 
                }
                else if (c >= 'a' && c <= 'z') { 
                }
            }
        }
    }

    // Проверка на наличие точки в конце 
    if (!result.empty()) {
        unsigned char lastChar = result.back();
        if (lastChar != '.' && lastChar != '!' && lastChar != '?') {
            result += '.';
        }
    }

    return result;
}

// Функция для поиска слова в предложении 
bool findWord(const string& sentence, const string& word) {
    if (word.empty()) return false;

    size_t pos = 0;

    while ((pos = sentence.find(word, pos)) != string::npos) {
        bool leftBoundary = true;
        bool rightBoundary = true;

        if (pos > 0) {
            unsigned char leftChar = sentence[pos - 1];
            leftBoundary = isSpaceChar(leftChar) || !isAlphaNumChar(leftChar);
        }

        if (pos + word.length() < sentence.length()) {
            unsigned char rightChar = sentence[pos + word.length()];
            rightBoundary = isSpaceChar(rightChar) || !isAlphaNumChar(rightChar);
        }

        if (leftBoundary && rightBoundary) {
            return true;
        }
        pos += 1;
    }

    return false;
}

// Функция для преобразования строки к нижнему регистру
string toLowerString(const string& str) {
    string result = str;

    for (size_t i = 0; i < result.length(); i++) {
        unsigned char c = result[i];
        if (c >= 192 && c <= 223) { 
            result[i] = toLowerRussian(c);
        }
        else if (c >= 'A' && c <= 'Z') {
            result[i] = tolower(c);
        }
    }

    return result;
}

// Функция для преобразования строки к верхнему регистру 
string toUpperString(const string& str) {
    string result = str;

    for (size_t i = 0; i < result.length(); i++) {
        unsigned char c = result[i];

        if (c >= 224 && c <= 255) { 
            result[i] = toUpperRussian(c);
        }
        else if (c >= 'a' && c <= 'z') { 
            result[i] = toupper(c);
        }
    }

    return result;
}

// Улучшенная функция для поиска слова без учета регистра 
bool findWordCaseInsensitive(const string& sentence, const string& word) {
    if (word.empty()) return false;
    string sentenceLower = toLowerString(sentence);
    string wordLower = toLowerString(word);

    return findWord(sentenceLower, wordLower);
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    string userInput;

    cout << "=============================================" << endl;
    cout << "ПРОГРАММА ДЛЯ ОБРАБОТКИ ТЕКСТА" << endl;
    cout << "=============================================" << endl;

    // Ввод строки от пользователя
    cout << "Введите предложение: ";
    getline(cin, userInput);

    string processedString = processString(userInput);

    cout << "\nРезультат обработки:" << endl;
    cout << processedString << endl;

    // Если строка не пустая, предлагаем поиск слова
    if (!userInput.empty()) {
        cout << "\n---------------------------------------------" << endl;
        cout << "ПОИСК СЛОВ В ПРЕДЛОЖЕНИИ" << endl;
        cout << "---------------------------------------------" << endl;

        string searchWord;
        cout << "Введите слово для поиска: ";
        getline(cin, searchWord);

        // Поиск с учетом регистра
        bool foundExact = findWord(processedString, searchWord);
        cout << "С учетом регистра: слово \"" << searchWord << "\" "
            << (foundExact ? "найдено" : "не найдено") << endl;

        // Поиск без учета регистра
        bool foundAnyCase = findWordCaseInsensitive(processedString, searchWord);
        cout << "Без учета регистра: слово \"" << searchWord << "\" "
            << (foundAnyCase ? "найдено" : "не найдено") << endl;
    }

    cout << "\n=============================================" << endl;
    cout << "ПРОГРАММА ЗАВЕРШИЛА РАБОТУ" << endl;
    cout << "=============================================" << endl;

    // Пауза перед выходом
    cout << "\nНажмите Enter для выхода...";
    system("pause");

    return 0;
}