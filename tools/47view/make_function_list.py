#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors
"""make_function_list.py: writes 47view-functions.js, the list of the items of src/c47/items.c for the Functions window of 47view.py and 47view.html.

Each item of the table indexOfItems that has a catalogue name is written with: its number; its catalogue and softkey names as text; its catalogue
name in hexadecimal digits of the calculator character encoding; k, its position among the items with the same catalogue name, counted from 1 in item
order; its parameter; the range of a TAM argument; its category; and its programming parameter type.
The request X from the PC sends the hexadecimal name, k and a parameter. The calculator searches the items in the same order (requestRunItem() in
src/c47/c47Extensions/serialConsole.c), so the list and the request match when both come from the same items.c.
The file sets one JavaScript constant to a JSON object. That way 47view.html can load it with a script tag, also from file://, and 47view.py takes the
JSON after the first '='.

    python3 tools/47view/make_function_list.py         # from the repository root, after a change to src/c47/items.c
"""

import json
import os
import re
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
ITEMS_C = os.path.join(ROOT, 'src', 'c47', 'items.c')
ITEMS_H = os.path.join(ROOT, 'src', 'c47', 'items.h')
FONTS_H = os.path.join(ROOT, 'src', 'c47', 'fonts.h')
OUTPUT = os.path.join(ROOT, 'tools', '47view', '47view-functions.js')
NAME_SLOTS = {0x0100: 0x017F, 0x1D00: 0x045A, 0x2200: 0x2C6F}  # As in 47view.py: code points whose low byte is 0, and the slots utf8ToString() maps them to
SLOT_POINTS = {slot: point for point, slot in NAME_SLOTS.items()}
ROW = re.compile(r'^/\*\s*(\d+)\s*\*/\s*\{(.*)\},?\s*(?://.*)?$')
STRING = re.compile(r'"((?:[^"\\]|\\.)*)"')


def cString(body):
    """Returns the bytes of the text of a C string literal, with the escapes \\xhh, \\ooo, \\", \\\\, \\n and \\t converted."""
    data = bytearray()
    i = 0
    while i < len(body):
        if body[i] != '\\':
            data += body[i].encode('utf-8')
            i += 1
            continue
        escape = body[i + 1]
        if escape == 'x':
            digits = re.match(r'[0-9a-fA-F]{1,2}', body[i + 2:]).group(0)
            data.append(int(digits, 16))
            i += 2 + len(digits)
        elif escape in '01234567':
            digits = re.match(r'[0-7]{1,3}', body[i + 1:]).group(0)
            data.append(int(digits, 8))
            i += 1 + len(digits)
        else:
            data += {'n': b'\n', 't': b'\t'}.get(escape, escape.encode('utf-8'))
            i += 2
    return bytes(data)


def stringMacros():
    """Returns the macros of fonts.h and items.c whose body is made of string literals and names, such as STD_RIGHT_ARROW, DT and S_RAR_S, as a
    dictionary from name to body. The first definition of a name is used; nameBytes() expands a body when a name field uses it."""
    macros = {}
    for path in (FONTS_H, ITEMS_C):
        with open(path, encoding='utf-8') as source:
            for line in source:
                found = re.match(r'\s*#define\s+(\w+)\s+((?:"(?:[^"\\]|\\.)*"|\w+)(?:\s+(?:"(?:[^"\\]|\\.)*"|\w+))*)\s*(?://.*)?$', line)
                if found:
                    macros.setdefault(found.group(1), found.group(2))
    return macros


def splitFields(text):
    """Splits one row of the table into its fields, at the commas outside string literals and parentheses."""
    fields, depth, inString, start = [], 0, False, 0
    i = 0
    while i < len(text):
        character = text[i]
        if inString:
            if character == '\\':
                i += 1
            elif character == '"':
                inString = False
        elif character == '"':
            inString = True
        elif character == '(':
            depth += 1
        elif character == ')':
            depth -= 1
        elif character == ',' and depth == 0:
            fields.append(text[start:i].strip())
            start = i + 1
        i += 1
    fields.append(text[start:].strip())
    return fields


def nameBytes(field, macros):
    """Returns the bytes of a name field: its string literals and stringMacros() macros joined together, without its comments."""
    data = bytearray()
    for token in re.findall(r'"(?:[^"\\]|\\.)*"|\w+', re.sub(r'/\*.*?\*/', '', field)):
        if token.startswith('"'):
            data += cString(token[1:-1])
        elif token in macros:
            data += nameBytes(macros[token], macros)
        else:
            raise ValueError('unknown token %s in the name %s' % (token, field))
    return bytes(data)


def nameText(data):
    """Converts a name in the calculator character encoding to text: a byte below 0x80 is that character, and two bytes starting at 0x80 are a code
    point, high byte first, with the top bit cleared. This is the reverse of calculatorName() in 47view.py."""
    text = []
    i = 0
    while i < len(data):
        if data[i] < 0x80:
            text.append(chr(data[i]))
            i += 1
        else:
            point = ((data[i] & 0x7F) << 8) | data[i + 1]
            text.append(chr(SLOT_POINTS.get(point, point)))
            i += 2
    return ''.join(text)


def lastItem():
    with open(ITEMS_H, encoding='utf-8') as source:
        return int(re.search(r'#define\s+LAST_ITEM\s+(\d+)', source.read()).group(1))


def main():
    macros = stringMacros()
    functions = []
    occurrences = {}
    with open(ITEMS_C, encoding='utf-8') as source:
        for line in source:
            row = ROW.match(line.strip())
            if not row:
                continue
            item = int(row.group(1))
            fields = splitFields(row.group(2))
            if len(fields) != 6:
                raise ValueError('item %d: %d fields' % (item, len(fields)))
            function, parameter, catalogName, softkeyName, tam, flags = fields
            name = nameBytes(catalogName, macros)
            if not name:
                continue
            occurrences[name] = occurrences.get(name, 0) + 1
            tamRange = re.match(r'\(\s*(\d+)\s*<<\s*TAM_MAX_BITS\s*\)\s*\|\s*(\d+)', tam)
            flagWords = [word.strip() for word in flags.split('|')]
            functions.append({
                'item': item,
                'name': nameText(name),
                'hex': name.hex(),
                'k': occurrences[name],
                'softkey': nameText(nameBytes(softkeyName, macros)),
                'parameter': parameter,
                'min': int(tamRange.group(1)) if tamRange else 0,
                'max': int(tamRange.group(2)) if tamRange else 0,
                'category': flagWords[0],
                'ptp': next((word for word in flagWords if word.startswith('PTP_')), ''),
                'coded': function != 'itemToBeCoded',
            })
    content = {'source': 'src/c47/items.c', 'lastItem': lastItem(), 'functions': functions}
    with open(OUTPUT, 'w', encoding='utf-8', newline='\n') as output:
        output.write('// Written by tools/47view/make_function_list.py from src/c47/items.c: run it again after a change to the item table, never edit this file.\n')
        output.write('const C47_FUNCTIONS = ')
        json.dump(content, output, ensure_ascii=False, separators=(',', ':'))
        output.write(';\n')
    print('%s: %d items with a catalogue name, LAST_ITEM %d' % (os.path.relpath(OUTPUT, ROOT), len(functions), content['lastItem']))
    return 0


if __name__ == '__main__':
    sys.exit(main())
