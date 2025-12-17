import PyPDF2 as pypdf  # or PyPDF2
import sys
import re
from typing import List, Tuple, Dict, Optional


# ================== HELPER FUNCTIONS FOR TABLE OF CONTENTS ==================


def extract_toc(pdf_path: str) -> Optional[List[str]]:
    """
    Old version: extracts text from PDF table of contents as a list of lines
    (without coordinates).
    Needed for parse_toc_structure to not break already written logic.
    """
    try:
        with open(pdf_path, 'rb') as file:
            reader = pypdf.PdfReader(file)

            # Take first 5 pages for table of contents
            toc_lines = []

            for page_num in range(min(5, len(reader.pages))):
                page = reader.pages[page_num]
                text = page.extract_text()
                if not text:
                    continue
                toc_lines.extend(text.split('\n'))

                # If found TOC, start collecting
                if any('ОГЛАВЛЕНИ' in line.upper() for line in toc_lines[-20:]):
                    break

            return toc_lines
    except Exception as e:
        print(f"Error reading PDF: {e}")
        return None


def extract_toc_with_coords(pdf_path: str) -> Optional[List[Tuple[str, int, int]]]:
    """
    New version: extracts text from table of contents as a list of tuples
    (line, page_number, line_number_on_page).
    """
    try:
        with open(pdf_path, 'rb') as file:
            reader = pypdf.PdfReader(file)

            toc_lines: List[Tuple[str, int, int]] = []
            found_toc = False

            # Take first 10 pages for table of contents
            for page_num in range(min(10, len(reader.pages))):
                page = reader.pages[page_num]
                text = page.extract_text()
                if not text:
                    continue

                lines = text.split('\n')

                for line_idx, line in enumerate(lines):
                    line_stripped = line.strip()
                    if not line_stripped:
                        continue

                    # Looking for TOC
                    if 'ОГЛАВЛЕНИ' in line_stripped.upper():
                        found_toc = True
                        continue

                    # After finding TOC collect lines
                    if found_toc:
                        toc_lines.append((line_stripped, page_num + 1, line_idx + 1))

                # If TOC started and page is not first after start:
                # exit to avoid capturing extra
                if found_toc and page_num > 0:
                    break

            return toc_lines if toc_lines else None
    except Exception as e:
        print(f"Error reading PDF (coords): {e}")
        return None


def parse_toc_structure(toc_lines: List[str]) -> Dict[str, List[str]]:
    """
     .
    Parses table of contents structure, extracting chapters and sections.

    Returns a dictionary like:
    {
        'INTRODUCTION': [...subsections...],
        'CHAPTER 1': [...subsections...],
        'CONCLUSION': [...subsections...]
    }
    """
    structure: Dict[str, List[str]] = {}
    current_chapter: Optional[str] = None
    current_chapter_num: Optional[int] = None

    # Clean empty and keep non-empty lines
    toc_lines = [line.strip() for line in toc_lines if line.strip()]

    for i, line in enumerate(toc_lines):
        # Skip TOC line
        if 'ОГЛАВЛЕНИ' in line.upper():
            continue

        # ========== CHECK FOR INTRODUCTION AND CONCLUSION ==========
        # Look for lines like "1 Introduction" or "Introduction"
        if re.search(r'\b(Введение|Заключение|ВВЕДЕНИ|ЗАКЛ)\b', line, re.IGNORECASE):
            # Try to extract chapter number before name
            num_match = re.match(r'^(\d+)\s+', line)
            chapter_name = None

            if 'ВВЕДЕНИ' in line.upper():
                chapter_name = "ВВЕДЕНИЕ"
                if num_match:
                    current_chapter_num = int(num_match.group(1))
            elif 'ЗАКЛ' in line.upper():
                chapter_name = "ЗАКЛЮЧЕНИЕ"
                if num_match:
                    current_chapter_num = int(num_match.group(1))

            if chapter_name:
                current_chapter = chapter_name
                structure[current_chapter] = []
                continue

        # ========== CHECK FOR NUMBERED CHAPTERS (except INTRODUCTION and CONCLUSION) ==========
        main_chapter_match = re.match(r'^(\d+)\s+', line)
        if main_chapter_match:
            chapter_num = int(main_chapter_match.group(1))

            # Check that this is not INTRODUCTION and not CONCLUSION
            is_special = False
            for special_word in ['ВВЕДЕН', 'ЗАКЛ']:
                if special_word in line.upper():
                    is_special = True
                    break

            if not is_special:
                current_chapter = f"ГЛАВА {chapter_num}"
                current_chapter_num = chapter_num
                structure[current_chapter] = []
                continue

        # ========== CHECK FOR SUBSECTIONS (X.Y.Z) ==========
        # First check third-level subsections (X.Y.Z)
        subsection_level3_match = re.match(r'^(\d+\.\d+\.\d+)', line)
        # Then second-level subsections (X.Y)
        subsection_level2_match = re.match(r'^(\d+\.\d+)', line)

        if subsection_level3_match or subsection_level2_match:
            if subsection_level3_match:
                subsection = subsection_level3_match.group(1)
            else:
                subsection = subsection_level2_match.group(1)

            # Add subsection to current chapter
            if current_chapter:
                structure[current_chapter].append(subsection)

    return structure


def check_intro_conclusion_errors(toc_structure: Dict[str, List[str]]) -> Tuple[bool, str, List[str], List[str]]:
    """
    YOUR LOGIC + return list of erroneous subnumbers.

    :
    - has_error: bool
    - message: str
    - intro_subs: List[str]     
    - concl_subs: List[str]     
    """
    errors = []
    intro_subs: List[str] = []
    concl_subs: List[str] = []

    # Check INTRODUCTION
    for chapter_key in toc_structure.keys():
        if 'ВВЕДЕНИЕ' in chapter_key.upper():
            if toc_structure[chapter_key]:  # If there are subsections
                subsections = toc_structure[chapter_key]
                intro_subs = subsections[:]
                errors.append(
                    " ERROR: INTRODUCTION contains numbered sections: "
                    + ", ".join(subsections)
                )
            else:
                print(" INTRODUCTION is correct (no subsections)")

    # Check CONCLUSION
    for chapter_key in toc_structure.keys():
        if 'ЗАКЛЮЧЕНИЕ' in chapter_key.upper():
            if toc_structure[chapter_key]:  # If there are subsections
                subsections = toc_structure[chapter_key]
                concl_subs = subsections[:]
                errors.append(
                    " ERROR: CONCLUSION contains numbered sections: "
                    + ", ".join(subsections)
                )
            else:
                print(" CONCLUSION is correct (no subsections)")

    if errors:
        return True, "\n".join(errors), intro_subs, concl_subs
    else:
        return (
            False,
            " No errors found. INTRODUCTION and CONCLUSION are not divided into subsections.",
            intro_subs,
            concl_subs,
        )


# ================== NEW PART: COORDINATE SEARCH ==================


def find_error_lines_with_coords(
    pdf_path: str,
    intro_subs: List[str],
    concl_subs: List[str],
) -> List[Tuple[str, Tuple[int, int]]]:
    """
    By found subnumbers in INTRODUCTION/CONCLUSION searches for real lines
    in table of contents (with page and line coordinates).

    :
    List[(toc_line, (page, line))]
    """
    if not intro_subs and not concl_subs:
        return []

    toc_with_coords = extract_toc_with_coords(pdf_path)
    if not toc_with_coords:
        return []

    # Compile single set of subnumbers considered erroneous
    bad_subs = set(intro_subs + concl_subs)

    # Regex for line start with subnumber: "1.1 ..." or "1.2.3 ..."
    sub_pattern = re.compile(r'^(\d+\.\d+(?:\.\d+)?)\b')

    matches: List[Tuple[str, Tuple[int, int]]] = []

    for line_text, page_num, line_num in toc_with_coords:
        m = sub_pattern.match(line_text)
        if not m:
            continue
        sub = m.group(1)
        if sub in bad_subs:
            matches.append(
                (
                    line_text,
                    (page_num, line_num),
                )
            )

    return matches


# ================== MAIN FUNCTION ==================


def verify_pdf(path: str) -> Tuple[bool, List[Tuple[str, Tuple[int, int]]]]:
    """
    Main function according to assignment.

    Takes file path and returns tuple:
    - value determining presence of error (True/False);
    - list of tuples (if False, then empty list) with line and coordinates
      (page, line), where erroneous numbered sections are found
      in INTRODUCTION or CONCLUSION.
    """
    # 1) Get TOC without coordinates for old parser
    toc_lines = extract_toc(path)
    if not toc_lines:
        # Per requirements: if cannot check, assume no error and empty list
        return False, []

    # 2) Parse structure
    structure = parse_toc_structure(toc_lines)
    if not structure:
        return False, []

    # 3) Check INTRODUCTION/CONCLUSION and remember subnumbers
    has_error, msg, intro_subs, concl_subs = check_intro_conclusion_errors(structure)

    # 4) If no errors - return False and empty list
    if not has_error:
        return False, []

    # 5) If yes - search for real lines in TOC with coordinates
    matches = find_error_lines_with_coords(path, intro_subs, concl_subs)

    return True, matches


# ================== SCRIPT WRAPPER ==================


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python perp.py <path_to_pdf>")
        sys.exit(1)

    pdf_path = sys.argv[1]

    has_error, entries = verify_pdf(pdf_path)

    print("CHECK RESULT:")
    print(f"Error found: {has_error}")
    print()

    if entries:
        print("Found problematic lines in TOC:")
        for text, (page, line) in entries:
            print(f"Page {page}, line {line}: {text}")
    else:
        print("No numbered sections in INTRODUCTION/CONCLUSION detected.")
