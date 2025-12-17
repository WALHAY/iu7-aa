import PyPDF2 as pdf_reader
import sys
import re
from typing import List, Tuple, Dict, Optional


# ================== CONTENT EXTRACTION FUNCTIONS ==================


def get_content_lines(file_path: str) -> Optional[List[str]]:
    """
    Extracts text lines from first pages of PDF.
    """
    try:
        with open(file_path, 'rb') as f:
            doc = pdf_reader.PdfReader(f)
            content_lines = []

            for i in range(min(5, len(doc.pages))):
                page_text = doc.pages[i].extract_text()
                if page_text:
                    content_lines.extend(page_text.split('\n'))

                # Stop if we found table of contents indicator
                recent = content_lines[-20:] if len(content_lines) >= 20 else content_lines
                if any('СОДЕРЖАНИЕ' in l.upper() or 'ОГЛАВЛ' in l.upper() for l in recent):
                    break

            return content_lines
    except Exception as err:
        print(f"Could not read file: {err}")
        return None


def get_content_with_positions(file_path: str) -> Optional[List[Tuple[str, int, int]]]:
    """
    Gets table of contents lines with their location (page, line number).
    """
    try:
        with open(file_path, 'rb') as f:
            doc = pdf_reader.PdfReader(f)
            result = []
            content_found = False

            for page_idx in range(min(10, len(doc.pages))):
                page = doc.pages[page_idx]
                text = page.extract_text()
                if not text:
                    continue

                lines = text.split('\n')

                for idx, line in enumerate(lines):
                    clean_line = line.strip()
                    if not clean_line:
                        continue

                    if 'СОДЕРЖАНИЕ' in clean_line.upper() or 'ОГЛАВЛ' in clean_line.upper():
                        content_found = True
                        continue

                    if content_found:
                        result.append((clean_line, page_idx + 1, idx + 1))

                if content_found and page_idx > 0:
                    break

            return result if result else None
    except Exception as err:
        print(f"Error reading PDF (with coordinates): {err}")
        return None


def analyze_content_structure(lines: List[str]) -> Dict[str, List[str]]:
    """
    Analyzes the structure of the document table of contents.
    
    Returns a dictionary:
    {
        'ВВЕДЕНИЕ': [...подразделы...],
        'ГЛАВА 1': [...подразделы...],
        ...
    }
    """
    doc_structure: Dict[str, List[str]] = {}
    current_section = None

    # Filter empty lines
    clean_lines = [l.strip() for l in lines if l.strip()]

    for line in clean_lines:
        # Skip table of contents header
        if 'СОДЕРЖАНИЕ' in line.upper() or 'ОГЛАВЛ' in line.upper():
            continue

        # Check for special sections
        special_pattern = r'\b(Введение|Заключение|ВВЕД|ЗАКЛ)\b'
        if re.search(special_pattern, line, re.IGNORECASE):
            num_match = re.match(r'^(\d+)\s+', line)
            section_name = None

            if 'ВВЕД' in line.upper():
                section_name = "ВВЕДЕНИЕ"
            elif 'ЗАКЛ' in line.upper():
                section_name = "ЗАКЛЮЧЕНИЕ"

            if section_name:
                current_section = section_name
                doc_structure[current_section] = []
                continue

        # Check for main chapters (numbered)
        chapter_match = re.match(r'^(\d+)\s+', line)
        if chapter_match:
            # Check if this is not introduction or conclusion
            is_special = any(word in line.upper() for word in ['ВВЕД', 'ЗАКЛ'])
            if not is_special:
                chapter_num = chapter_match.group(1)
                current_section = f"РАЗДЕЛ {chapter_num}"
                doc_structure[current_section] = []
                continue

        # Search for subsections (format X.Y or X.Y.Z)
        subsection_match = re.match(r'^(\d+\.\d+(?:\.\d+)?)', line)
        if subsection_match and current_section:
            doc_structure[current_section].append(subsection_match.group(1))

    return doc_structure


def validate_intro_conclusion(structure: Dict[str, List[str]]) -> Tuple[bool, str, List[str], List[str]]:
    """
    Checks for subsections in introduction and conclusion.
    """
    issues = []
    intro_subnumbers = []
    concl_subnumbers = []

    for section in structure:
        section_upper = section.upper()
        
        if 'ВВЕД' in section_upper:
            if structure[section]:
                intro_subnumbers = structure[section].copy()
                issues.append(
                    "Errors found in INTRODUCTION: " +
                    ", ".join(structure[section])
                )
            else:
                print("INTRODUCTION correct")

        if 'ЗАКЛ' in section_upper:
            if structure[section]:
                concl_subnumbers = structure[section].copy()
                issues.append(
                    "Errors found in CONCLUSION: " +
                    ", ".join(structure[section])
                )
            else:
                print("CONCLUSION correct")

    if issues:
        return True, "\n".join(issues), intro_subnumbers, concl_subnumbers
    else:
        return False, "Errors not found", intro_subnumbers, concl_subnumbers


# ================== ERROR DETECTION FUNCTIONS ==================


def locate_problematic_items(
    file_path: str,
    intro_items: List[str],
    concl_items: List[str],
) -> List[Tuple[str, Tuple[int, int]]]:
    """
    Finds problematic lines in table of contents with their location.
    """
    if not intro_items and not concl_items:
        return []

    content_data = get_content_with_positions(file_path)
    if not content_data:
        return []

    problematic_numbers = set(intro_items + concl_items)
    pattern = re.compile(r'^(\d+\.\d+(?:\.\d+)?)\b')

    found_items = []

    for text, page, line_num in content_data:
        match = pattern.match(text)
        if match and match.group(1) in problematic_numbers:
            found_items.append((text, (page, line_num)))

    return found_items


# ================== MAIN FUNCTION ==================


def analyze_document(document_path: str) -> Tuple[bool, List[Tuple[str, Tuple[int, int]]]]:
    """
    Main document analysis function.
    
    Возвращает:
    - Наличие проблем (True/False)
    - Список проблемных строк с координатами
    """
    # Get table of contents lines
    content_lines = get_content_lines(document_path)
    if not content_lines:
        return False, []

    # Analyze structure
    doc_structure = analyze_content_structure(content_lines)
    if not doc_structure:
        return False, []

    # Check introduction and conclusion
    has_problems, message, intro_subs, concl_subs = validate_intro_conclusion(doc_structure)

    if not has_problems:
        return False, []

    # Find problematic lines
    problematic = locate_problematic_items(document_path, intro_subs, concl_subs)

    return True, problematic


# ================== ENTRY POINT ==================


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Использование: python doc_checker.py <путь_к_документу>")
        sys.exit(1)

    input_file = sys.argv[1]

    problems_exist, problem_list = analyze_document(input_file)

    print("\n" + "="*50)
    print("РЕЗУЛЬТАТЫ ПРОВЕРКИ")
    print("="*50)
    print(f"Найдены проблемы: {'ДА' if problems_exist else 'НЕТ'}\n")

    if problem_list:
        print("Ошибка:")
        for item_text, (page_num, line_num) in problem_list:
            print(f"Страница {page_num} - строка {line_num}: {item_text}")
    else:
        print("Документ соответствует требованиям.")
    print("="*50)
