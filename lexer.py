# List of token types
keywords = ["pub", "fn", "main", "if", "while", "return", "i32"]
symbols = ["{", "}", "(", ")", ":", ";"]
operators = ["<", "=", "+"]

# Sample code snippet
code = """
pub fn main(){
    i32 ret = 90
    
    if ret < 100;
        return 0
    :
    
    while re < 1000:
        ret = ret + 30

    :
    return ret    
}
"""

# Split code into lines, then words
tokens = []

for line in code.splitlines():
    # Remove leading/trailing spaces
    line = line.strip()
    if not line:
        continue
    i = 0
    while i < len(line):
        char = line[i]

        # Skip whitespace
        if char.isspace():
            i += 1
            continue

        # Check symbols
        if char in symbols:
            tokens.append(("SYMBOL", char))
            i += 1
            continue

        # Check operators
        if char in operators:
            # For multi-char operators (like <=), you can extend here
            tokens.append(("OPERATOR", char))
            i += 1
            continue

        # Check identifiers / keywords / numbers
        word = ""
        while i < len(line) and not line[i].isspace() and line[i] not in symbols + operators:
            word += line[i]
            i += 1

        if word in keywords:
            tokens.append(("KEYWORD", word))
        elif word.isdigit():
            tokens.append(("NUMBER", word))
        else:
            tokens.append(("IDENTIFIER", word))

# Print all tokens
for t in tokens:
    print(t)