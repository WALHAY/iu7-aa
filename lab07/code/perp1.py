"""
Поиск структурных ошибок в PDF: проверка что ВВЕДЕНИЕ/ЗАКЛЮЧЕНИЕ 
не содержат нумерованные подразделы.
"""

import sys
import re
from typing import List, Tuple
from PyPDF2 import PdfReader


def extract_text_with_positions(pdf_path: str) -> Tuple[bool, List[Tuple[str, int, int]]]:
    """
    Извлекает из PDF строки, которые являются подразделами внутри 
    ВВЕДЕНИЯ или ЗАКЛЮЧЕНИЯ (ошибка структуры).
    
    Args:
        pdf_path: путь к PDF-файлу
        
    Returns:
        Кортеж (found, matches), где:
        - found: True, если найдены ошибки структуры
        - matches: список (line_text, page_number, line_number)
    """
    
    # Паттерны для заголовков ВВЕДЕНИЕ и ЗАКЛЮЧЕНИЕ
    intro_pattern = re.compile(r'^\s*(?:введение|ВВЕДЕНИЕ)\s*$', re.IGNORECASE)
    conclusion_pattern = re.compile(r'^\s*(?:заключение|ЗАКЛЮЧЕНИЕ)\s*$', re.IGNORECASE)
    
    # Паттерн для заголовков основных разделов (глав): "1. ", "2. ", и т.д.
    chapter_pattern = re.compile(r'^\s*\d+\.\s+')
    
    # Паттерн для нумерованных подразделов (ошибка): "1.1", "1.2.", "2.1 " и т.д.
    # НЕ совпадает с "1. " (это заголовок главы)
    subsection_pattern = re.compile(r'^\s*\d+\.\d+')
    
    matches: List[Tuple[str, int, int]] = []
    
    try:
        reader = PdfReader(pdf_path)
    except Exception as e:
        print(f"Ошибка при открытии PDF: {e}")
        return False, []
    
    inside_restricted_section = False
    
    # Обработка каждой страницы
    for page_num, page in enumerate(reader.pages, start=1):
        try:
            text = page.extract_text()
        except Exception as e:
            print(f"Ошибка при извлечении текста со страницы {page_num}: {e}")
            continue
        
        if not text:
            continue
        
        # Разбиваем на строки по символу перевода строки
        lines = text.split('\n')
        
        # Обработка каждой строки
        for line_num, line in enumerate(lines, start=1):
            stripped = line.strip()
            
            if not stripped:
                continue
            
            # Вход в ВВЕДЕНИЕ или ЗАКЛЮЧЕНИЕ
            if intro_pattern.match(stripped) or conclusion_pattern.match(stripped):
                inside_restricted_section = True
                continue
            
            # Если мы внутри ВВЕДЕНИЯ/ЗАКЛЮЧЕНИЯ
            if inside_restricted_section:
                # Выход: встретили заголовок главы (например "1. Обзор литературы")
                if chapter_pattern.match(stripped):
                    inside_restricted_section = False
                    continue
                
                # Проверка ошибки: наличие подраздела (например "1.1 Введение в тему")
                if subsection_pattern.match(stripped):
                    matches.append((line, page_num, line_num))
    
    found = len(matches) > 0
    return found, matches


if __name__ == "__main__":
    # Пример использования функции
    pdf_file = sys.argv[1]
    
    found, matches = extract_text_with_positions(pdf_file)
    
    print(f"Найдены ошибки структуры: {found}")
    print()
    
    if found and matches:
        first_match = matches[0]
        print(f"Первое вхождение:")
        print(f"  Текст: {first_match[0][:80]}")
        print(f"  Страница: {first_match[1]}")
        print(f"  Строка: {first_match[2]}")
    elif not found:
        print("Структурные ошибки не найдены.")
