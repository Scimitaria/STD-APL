#include <iostream>
#include <stdio.h>
#include <ctype.h>
#include <string>
using namespace std;

char peek(FILE* file){
    char c = getc(file);
    ungetc(c,file);
    return c;
}

void parse(string& apl, char c){
    switch(c){
        case 'V': apl.append("∇");break;
        case 'v': apl.append("∨");break;
        case 'A': apl.append("∧");break;
        case 'e': apl.append("⊖");break;
        case 'o': apl.append("○");break;
        case 'p': apl.append("⍴");break;
        case 'l': apl.append("⍳");break;
        case 'x': apl.append("×");break;
        case '%': apl.append("÷");break;
        case 'T': apl.append("⊤");break;
        case 't': apl.append("⊥");break;
        case 'E': apl.append("∈");break;
/*
        case '_': if(isdigit(peek(file))){apl.append("¯");break;}
        case "[]": apl.append("⎕");break;
        case "<=": apl.append("≤");break;
        case ">=": apl.append("≥");break;
        case "!=": apl.append("≠");break;
        case "->": apl.append("→");break;
        case "<-": apl.append("←");break;
        case "o*": apl.append("⍟");break;
        case "0:": apl.append("⌹");break;
        case "o\\":apl.append("⍉");break;
        case "o|": apl.append("⌽");break;
        case "no": apl.append("⍝");break;
        case "v~": apl.append("⍱");break;
        case "A~": apl.append("⍲");break;
        case "|^": apl.append("↑");break;
        case "|v": apl.append("↓");break;
        case "To": apl.append("⍕");break;
        case "to": apl.append("⍎");break;
        case ":*": apl.append("⍣");break;
        case ":o": apl.append("⍤");break;
        case "|A": apl.append("⍋");break;
        case "|V": apl.append("⍒");break;*/
        default: apl+=c;
    }
}

int main(int argc, char *argv[]){
    FILE *file = fopen(argv[1], "r");

    string apl = "";
    char c = '\0';

    while((c=getc(file)) != EOF){
        if(isspace(c)||c=='\n'){
            apl+=c;
            continue;
        }
        parse(apl,c);
    }

    cout << apl;

    fclose(file);
}