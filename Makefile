
# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall
# Имя исполняемого файла
TARGET = quad
# Исходники
SRC = app/main.cpp
# Правило сборки
all: $(TARGET)
$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)
# Очистка сгенерированных файлов
clean:
	rm -f $(TARGET) *.o
