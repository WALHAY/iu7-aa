#!/bin/bash

# --- НАСТРОЙКИ ---
# Укажите путь к вашему Python-скрипту
PYTHON_SCRIPT="$1"

# Укажите путь к папке с файлами
INPUT_DIR="./tests"

# Интерпретатор (python или python3)
PYTHON_EXEC="python3"
# -----------------

# Проверка, существует ли папка с данными
if [ ! -d "$INPUT_DIR" ]; then
    echo "Ошибка: Папка $INPUT_DIR не найдена!"
    exit 1
fi

# Цикл по всем файлам в папке
for file_path in "$INPUT_DIR"/*; do
    # Проверяем, что это действительно файл, а не подпапка
    if [ -f "$file_path" ]; then
        echo "Обработка файла: $file_path"
        
        # Запуск python скрипта
        # "$file_path" передает полный путь (например: ./data_folder/image.png)
        # Если нужно только имя файла, используйте $(basename "$file_path")
        "$PYTHON_EXEC" "$PYTHON_SCRIPT" "$file_path"
        
    fi
done

echo "Готово!"
