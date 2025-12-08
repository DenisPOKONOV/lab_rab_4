#include <iostream>
#include <string>
#include <locale>
#include "modAlphaCipher.h"
#include "code.h"

using namespace std;

void demonstrate_modAlphaCipher() {
    wcout << L"\n=== ДЕМОНСТРАЦИЯ ШИФРА ГРОНСВЕЛЬДА ===\n\n";
    
    string key = "Б";
    string plain = "ПРИВЕТМИР";
    
    try {
        modAlphaCipher cipher(key);
        string encrypted = cipher.encrypt(plain);
        string decrypted = cipher.decrypt(encrypted);
        
        wcout << L"Ключ: " << key.c_str() << L"\n";
        wcout << L"Исходный текст: " << plain.c_str() << L"\n";
        wcout << L"Зашифрованный текст: " << encrypted.c_str() << L"\n";
        wcout << L"Расшифрованный текст: " << decrypted.c_str() << L"\n";
        wcout << L"Совпадение: " << (plain == decrypted ? L"ДА" : L"НЕТ") << L"\n";
    } catch (const exception& e) {
        wcout << L"Ошибка: " << e.what() << L"\n";
    }
}

void demonstrate_code() {
    wcout << L"\n=== ДЕМОНСТРАЦИЯ ШИФРА МАРШРУТНОЙ ПЕРЕСТАНОВКИ ===\n\n";
    
    code cipher(4, "CRYPTOGRAPHY");
    string plain = "CRYPTOGRAPHY";
    
    try {
        string encrypted = cipher.encryption(plain);
        string decrypted = cipher.transcript(encrypted, plain);
        
        cout << "Ключ (столбцов): " << 4 << "\n";
        cout << "Исходный текст: " << plain << "\n";
        cout << "Зашифрованный текст: " << encrypted << "\n";
        cout << "Расшифрованный текст: " << decrypted << "\n";
        cout << "Совпадение: " << (plain == decrypted ? "ДА" : "НЕТ") << "\n";
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "");
    locale::global(locale(""));
    
    wcout << L"=== ЛАБОРАТОРНАЯ РАБОТА №3 ===\n";
    wcout << L"МОДУЛЬНОЕ ТЕСТИРОВАНИЕ ШИФРОВ\n";
    wcout << L"==============================\n";
    
    demonstrate_modAlphaCipher();
    demonstrate_code();
    
    wcout << L"\n=== ВЫПОЛНЕНЫ ВСЕ 3 ЗАДАНИЯ ЛАБОРАТОРНОЙ РАБОТЫ ===\n";
    wcout << L"1. Тестирование шифра Гронсвельда - 22 теста\n";
    wcout << L"2. Разработка тестов для маршрутной перестановки - 16 тестов\n";
    wcout << L"3. Модульные тесты для маршрутной перестановки - 16 тестов\n";
    
    return 0;
}
