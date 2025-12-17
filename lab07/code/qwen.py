import sys
import re
from pathlib import Path
from typing import Any, Dict, List, Optional, Set, Tuple, Union

import PyPDF2 as pdf_handler


def fetch_initial_text(document_path: Union[str, Path]) -> Optional[List[str]]:
    """Extracts text from initial pages of PDF document."""
    try:
        with open(document_path, 'rb') as source:
            document = pdf_handler.PdfReader(source)
            accumulated_lines = []
            
            for current_page in range(min(5, len(document.pages))):
                raw_text = document.pages[current_page].extract_text()
                if not raw_text:
                    continue
                
                accumulated_lines.extend(raw_text.splitlines())
                
                recent_segment = accumulated_lines[-20:] if len(accumulated_lines) > 20 else accumulated_lines
                if any(
                    'СОДЕРЖАНИЕ' in fragment.upper() or 'ОГЛАВЛЕНИЕ' in fragment.upper()
                    for fragment in recent_segment
                ):
                    break
                    
            return accumulated_lines
    except Exception as error_details:
        print(f"File processing error: {error_details}")
        return None


def extract_indexed_segments(document_path: Union[str, Path]) -> Optional[List[Tuple[str, int, int]]]:
    """Extracts table of contents lines with page and position information."""
    try:
        with open(document_path, 'rb') as source:
            document = pdf_handler.PdfReader(source)
            indexed_segments = []
            target_found = False
            
            for page_number in range(min(10, len(document.pages))):
                page_content = document.pages[page_number].extract_text()
                if not page_content:
                    continue
                
                lines = page_content.splitlines()
                
                for line_index, raw_line in enumerate(lines):
                    processed_line = raw_line.strip()
                    if not processed_line:
                        continue
                    
                    if 'СОДЕРЖАНИЕ' in processed_line.upper() or 'ОГЛАВЛЕНИЕ' in processed_line.upper():
                        target_found = True
                        continue
                    
                    if target_found:
                        indexed_segments.append((
                            processed_line,
                            page_number + 1,
                            line_index + 1
                        ))
                
                if target_found and page_number > 0:
                    break
            
            return indexed_segments or None
    except Exception as processing_error:
        print(f"Error obtaining coordinates: {processing_error}")
        return None


def parse_document_hierarchy(text_segments: List[str]) -> Dict[str, List[str]]:
    """Forms document structure based on table of contents lines."""
    hierarchy: Dict[str, List[str]] = {}
    active_section = None
    
    valid_segments = [segment.strip() for segment in text_segments if segment.strip()]
    
    for segment in valid_segments:
        if 'СОДЕРЖАНИЕ' in segment.upper() or 'ОГЛАВЛЕНИЕ' in segment.upper():
            continue
        
        special_match = re.search(r'\b(Введение|ВВЕДЕНИЕ|Заключение|Заключение)\b', segment, re.IGNORECASE)
        
        if special_match:
            section_identifier = "ВВЕДЕНИЕ" if 'ВВЕД' in segment.upper() else ""
            active_section = section_identifier
            hierarchy[active_section] = []
            continue
        
        chapter_match = re.match(r'^(\d+)\s+', segment)
        if chapter_match:
            if not any(keyword in segment.upper() for keyword in ['ВВЕД', 'ЗАКЛ']):
                chapter_id = chapter_match.group(1)
                active_section = f" {chapter_id}"
                hierarchy[active_section] = []
                continue
        
        if active_section:
            subsection_match = re.match(r'^(\d+\.\d+(?:\.\d+)?)', segment)
            if subsection_match:
                hierarchy[active_section].append(subsection_match.group(1))
    
    return hierarchy


def verify_special_sections(structure_map: Dict[str, List[str]]) -> Tuple[bool, str, List[str], List[str]]:
    """Checks for subsections in introduction and conclusion."""
    violations = []
    introduction_items = []
    conclusion_items = []
    
    for section_title, subsections in structure_map.items():
        normalized_title = section_title.upper()
        
        if 'ВВЕД' in normalized_title and subsections:
            introduction_items = subsections.copy()
            violations.append(f" Prohibited subsections in INTRODUCTION: {', '.join(subsections)}")
        
        if 'ЗАКЛ' in normalized_title and subsections:
            conclusion_items = subsections.copy()
            violations.append(f" Prohibited subsections in CONCLUSION: {', '.join(subsections)}")
    
    has_issues = bool(violations)
    report = "\n".join(violations) if violations else " All sections meet requirements"
    return has_issues, report, introduction_items, conclusion_items


def pinpoint_issues(
    document_path: Union[str, Path],
    intro_items: List[str],
    conclusion_items: List[str]
) -> List[Tuple[str, Tuple[int, int]]]:
    """Determines exact location of problematic elements in document."""
    if not (intro_items or conclusion_items):
        return []
    
    content_index = extract_indexed_segments(document_path)
    if not content_index:
        return []
    
    target_identifiers = set(intro_items + conclusion_items)
    pattern = re.compile(r'^(\d+\.\d+(?:\.\d+)?)\b')
    flagged_items = []
    
    for text_content, page, position in content_index:
        matched = pattern.match(text_content)
        if matched and matched.group(1) in target_identifiers:
            flagged_items.append((text_content, (page, position)))
    
    return flagged_items


def main_analysis(target_document: str) -> Tuple[bool, List[Tuple[str, Tuple[int, int]]]]:
    """Runs full analysis of document for structure compliance."""
    raw_content = fetch_initial_text(target_document)
    if not raw_content:
        return False, []
    
    document_map = parse_document_hierarchy(raw_content)
    if not document_map:
        return False, []
    
    issues_detected, _, intro_problems, concl_problems = verify_special_sections(document_map)
    if not issues_detected:
        return False, []
    
    problematic_locations = pinpoint_issues(target_document, intro_problems, concl_problems)
    return True, problematic_locations


if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Usage: python document_validator.py [path_to_pdf]")
        sys.exit(1)
    
    pdf_path = sys.argv[1]
    violations_exist, violation_list = main_analysis(pdf_path)
    
    separator = "=" * 55
    print(f"\n{separator}\nANALYSIS RESULTS\n{separator}")
    print(f"Check status: {'Violations detected' if violations_exist else 'No errors'}\n")
    
    if violation_list:
        print("Violation details:")
        for description, (page, line) in violation_list:
            print(f" {page},  {line}: {description}")
    else:
        print("Document structure complies with formatting standards.")
    
    print(separator)
