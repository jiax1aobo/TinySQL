#!/usr/bin/env python3
import sys
import re

def check_sql_keyword_sorted(header_file_path):
    keyword_pattern = re.compile(r'^\s*SQL_KEYWORD_DESC\(\s*"([^"]+)"', re.IGNORECASE)

    prev_keyword = None
    prev_line_no = None
    keyword_count = 0

    try:
        with open(header_file_path, 'r', encoding='utf-8') as f:
            for line_no, line_content in enumerate(f, start=1):
                line_without_comment = line_content.split('//')[0].strip()
                if not line_without_comment:
                    continue

                match = keyword_pattern.match(line_content)
                if not match:
                    continue

                current_keyword = match.group(1)
                keyword_count += 1

                if prev_keyword is None:
                    prev_keyword = current_keyword
                    prev_line_no = line_no
                    continue

                if current_keyword.lower() < prev_keyword.lower():
                    print(f"Error: found unordered SQL keyword!", file=sys.stderr)
                    print(f"  line {prev_line_no}:\"{prev_keyword}\" shoud be after to line {line_no}:\"{current_keyword}\"", file=sys.stderr)
                    return -1

                prev_keyword = current_keyword
                prev_line_no = line_no

    except FileNotFoundError:
        print(f"Error: file {header_file_path} not found", file=sys.stderr)
        return -1
    except Exception as e:
        print(f"Error: failed for reading - {e}", file=sys.stderr)
        return -1

    return keyword_count

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <sql_keyword_header_file>", file=sys.stderr)
        sys.exit(1)

    result = check_sql_keyword_sorted(sys.argv[1])

    if result == -1:
        sys.exit(1)
    else:
        print(f"SQL_KEYWORD_COUNT: {result}")
        sys.exit(0)