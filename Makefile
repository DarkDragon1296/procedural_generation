# Компилятор и флаги
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -g
LDFLAGS =
LDLIBS = -lncurses -lm

# Имя исполняемого файла
TARGET = program

# Директории
SRCDIR = src
OBJDIR = obj
DEPDIR = .deps

# Исходные файлы
SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))
DEPS = $(patsubst $(SRCDIR)/%.c,$(DEPDIR)/%.d,$(SOURCES))

# Создаем необходимые директории
$(shell mkdir -p $(OBJDIR) $(DEPDIR))

# Основная цель
$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

# Правило для компиляции .c в .o с генерацией зависимостей
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -MMD -MF $(DEPDIR)/$*.d -MP -c $< -o $@

# Подключаем файлы зависимостей
-include $(DEPS)

# Очистка
clean:
	rm -rf $(OBJDIR) $(DEPDIR) $(TARGET)

# Пересборка
rebuild: clean $(TARGET)

# Запуск программы с настройками терминала для ncurses
run: $(TARGET)
	./$(TARGET)

# Отладка
debug: $(TARGET)
	gdb ./$(TARGET)

# Просмотр зависимостей
show-deps:
	@echo "Source files: $(SOURCES)"
	@echo "Object files: $(OBJECTS)"
	@echo "Dependency files: $(DEPS)"

# Установка зависимостей (для Ubuntu/Debian)
install-deps:
	sudo apt-get update
	sudo apt-get install libncurses-dev

.PHONY: clean rebuild run debug show-deps install-deps
