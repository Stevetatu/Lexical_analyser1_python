/*
Lexical analyser for:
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
*/

#include <stdio.h>
#include <ctype.h>
#include <string.h>

int is_keyword(char *word) {
    char *keywords[] = {"pub", "fn", "main", "if", "while", "return", "i32"};
    int n = sizeof(keywords)/sizeof(keywords[0]);
    for (int i = 0; i < n; i++)
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    return 0;
}

int main() {
    char code[] = "pub fn main(){ i32 ret = 90 if ret < 100; return 0 : while re < 1000: ret = ret + 30 : return ret }";
    int i = 0;
    char word[64];
    int w_index = 0;

    while (code[i] != '\0') {
        char c = code[i];

        if (isspace(c)) { i++; continue; }

        // Symbols
        if (c == '{' || c == '}' || c == '(' || c == ')' || c == ':' || c == ';') {
            printf("SYMBOL: %c\n", c);
            i++;
            continue;
        }

        // Operators
        if (c == '<' || c == '=' || c == '+') {
            printf("OPERATOR: %c\n", c);
            i++;
            continue;
        }

        // Identifiers, keywords, numbers
        w_index = 0;
        while (code[i] != '\0' && !isspace(code[i]) &&
               !(code[i]=='{'||code[i]=='}'||code[i]=='('||code[i]==')'||code[i]==':'||code[i]==';') &&
               !(code[i]=='<'||code[i]=='='||code[i]=='+')) {
            word[w_index++] = code[i++];
        }
        word[w_index] = '\0';

        if (is_keyword(word))
            printf("KEYWORD: %s\n", word);
        else {
            int is_number = 1;
            for(int j=0;j<w_index;j++)
                if(!isdigit(word[j])) { is_number=0; break; }

            if(is_number)
                printf("NUMBER: %s\n", word);
            else
                printf("IDENTIFIER: %s\n", word);
        }
    }

    return 0;
}