# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -I./src
LDFLAGS = -lncurses -lm

# Директории
SRCDIR = src
BUILDDIR = build
TARGET = program
SAVES = saves

# Исходные файлы
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SOURCES))

# Цель по умолчанию
all: $(TARGET)

# Линковка объектных файлов в исполняемый файл
$(TARGET): $(OBJECTS)
	$(CC) $^ -o $@ $(LDFLAGS)

# Компиляция .c файлов в .o файлы
$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Создание директории build
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(SAVES):
	mkdir -p $(SAVES)

# Очистка
clean:
	rm -rf $(BUILDDIR) $(TARGET) $(SAVES)

# Установка (опционально)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Запуск с проверкой наличия библиотек
run: $(TARGET)
	./$(TARGET)

# Проверка зависимостей
check-deps:
	@echo "Проверка наличия библиотек..."
	@pkg-config --exists ncurses || echo "ВНИМАНИЕ: ncurses не найдена через pkg-config"
	@echo "Для установки ncurses на Ubuntu/Debian: sudo apt-get install libncurses-dev"
	@echo "Для установки ncurses на Fedora: sudo dnf install ncurses-devel"
	@echo "Для установки ncurses на Arch: sudo pacman -S ncurses"

# Отладка
debug: CFLAGS += -g -O0
debug: $(TARGET)

# Оптимизированная сборка
release: CFLAGS += -O3 -DNDEBUG
release: $(TARGET)

# Показать переменные
vars:
	@echo "SOURCES: $(SOURCES)"
	@echo "OBJECTS: $(OBJECTS)"
	@echo "TARGET: $(TARGET)"

.PHONY: all clean install run check-deps debug release vars
