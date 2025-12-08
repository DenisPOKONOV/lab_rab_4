# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wno-sign-compare
LDFLAGS = -lUnitTest++

# Исходные файлы
MOD_SOURCES = test_modAlphaCipher.cpp modAlphaCipher.cpp
CODE_SOURCES = test_code.cpp code.cpp
MAIN_SOURCES = main.cpp modAlphaCipher.cpp code.cpp

# Цели
MOD_TEST = test_modAlphaCipher
CODE_TEST = test_code
MAIN_PROG = main

all: $(MOD_TEST) $(CODE_TEST) $(MAIN_PROG)

# Тесты для modAlphaCipher
$(MOD_TEST): $(MOD_SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(MOD_SOURCES) $(LDFLAGS)

# Тесты для code
$(CODE_TEST): $(CODE_SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(CODE_SOURCES) $(LDFLAGS)

# Основная программа
$(MAIN_PROG): $(MAIN_SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $(MAIN_SOURCES)

# Запуск всех тестов
test: $(MOD_TEST) $(CODE_TEST)
	@echo "=== ТЕСТЫ ДЛЯ modAlphaCipher (Задание 1, 22 теста) ==="
	@./$(MOD_TEST)
	@echo ""
	@echo "=== ТЕСТЫ ДЛЯ code (Задания 2-3, 16 тестов) ==="
	@./$(CODE_TEST)

# Очистка
clean:
	rm -f $(MOD_TEST) $(CODE_TEST) $(MAIN_PROG) *.o

.PHONY: all test clean
