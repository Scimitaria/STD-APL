#include <sys/wait.h>
#include <iostream>
#include <unistd.h>
#include <fstream>
#include <stdio.h>
#include <ctype.h>
#include <spawn.h>
#include <vector>
#include <string>
using namespace std;

bool isSpace(char c){
    return (isspace(c)||c=='\n'||c==EOF);
}
char peek(FILE* file){
    char c = getc(file);
    ungetc(c,file);
    return c;
}

extern char **environ;
int exec(const std::string& code) {
    int pipefd[2];

    if (pipe(pipefd) == -1) return -1;

    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);

    posix_spawn_file_actions_adddup2(&actions, pipefd[0], STDIN_FILENO);

    posix_spawn_file_actions_addclose(&actions, pipefd[0]);
    posix_spawn_file_actions_addclose(&actions, pipefd[1]);

    char* args[] = {
        const_cast<char*>("apl"),
        const_cast<char*>("-s"),
        const_cast<char*>("--safe"),
        const_cast<char*>("--OFF"),
        nullptr
    };

    pid_t pid;

    int status = posix_spawnp(&pid, "apl", &actions, nullptr, args, environ);

    posix_spawn_file_actions_destroy(&actions);

    close(pipefd[0]);

    if (status != 0) {
        close(pipefd[1]);
        return status;
    }

    size_t written = 0;
    while (written < code.size()) {
        ssize_t n = write(pipefd[1], code.data() + written, code.size() - written);

        if (n <= 0) {
            close(pipefd[1]);
            waitpid(pid, nullptr, 0);
            return -1;
        }

        written += n;
    }

    close(pipefd[1]);

    int child_status;
    waitpid(pid, &child_status, 0);

    cout << "\033[F";

    return WIFEXITED(child_status) ? WEXITSTATUS(child_status) : -1;
}

bool parse(string& apl, FILE* file){
    char c = getc(file);
    if(c == EOF) return true;
    char c2 = peek(file);

    switch(c){
        case 'c': apl.append("⊂");break;
        case 'e': apl.append("⊖");break;
        case 'F': apl.append("⌈");break;
        case 'I': apl.append("⌶");break;
        case 'L': apl.append("⌊");break;
        case 'n': apl.append("∩");break;
        case 'p': apl.append("⍴");break;
        case 'u': apl.append("∪");break;
        case 'x': apl.append("×");break;
        case '$': apl.append("$");break;
        case '%': apl.append("÷");break;

        case '!': if(c2=='=') {apl.append("≠");getc(file);break;}
        case '^': if(c2=='>') {apl.append("⍏");getc(file);break;}
        case '/': if(c2=='-') {apl.append("⌿");getc(file);break;}
        case '\\':if(c2=='-') {apl.append("⍀");getc(file);break;}
        case '\'':if(c2=='_') {apl.append("⍘");getc(file);break;}
        case ',': if(c2=='-') {apl.append("⍪");getc(file);break;}
        case '-': if(c2=='>') {apl.append("→");getc(file);break;}
        case '_': if(isdigit(c2)){apl.append("¯");break;}

        case 'a':
            switch(c2){
                case '_': apl.append("⍶");getc(file);break;
                default: apl.append("⍺");
            }
            break;
        case 'A':
            switch(c2){
                case '~': apl.append("⍲");getc(file);break;
                case '=': apl.append("⍙");getc(file);break;
                case '_': apl.append("∆");getc(file);break;
                default: apl.append("∧");
            }
            break;
        case 'E':
            switch(c2){
                case '_': apl.append("⍷");getc(file);break;
                default: apl.append("∈");
            }
            break;
        case 'l':
            switch(c2){
                case '_': apl.append("⍷");getc(file);break;
                default: apl.append("⍳");
            }
            break;
        case 'o':
            switch(peek(file)){
                case 'n': apl.append("⍝");getc(file);break;
                case '_': apl.append("⍛");getc(file);break;
                default: apl.append("∘");
            }
            break;
        case 'O':
            switch(peek(file)){
                case  '*': apl.append("⍟");getc(file);break;
                case '\\': apl.append("⍉");getc(file);break;
                case  '|': apl.append("⌽");getc(file);break;
                case  'o': apl.append("⌾");getc(file);break;
                case  '~': apl.append("⍬");getc(file);break;
                case  '_': apl.append("⍜");getc(file);break;
                default: apl.append("○");
            }
            break;
        case 't':
            switch(peek(file)){
                case 'o': apl.append("⍎");getc(file);break;
                case '_': apl.append("⍊");getc(file);break;
                default: apl.append("⊥");
            }
            break;
        case 'T': 
            switch(peek(file)){
                case 'o': apl.append("⍕");getc(file);break;
                case '_': apl.append("⍑");getc(file);break;
                default: apl.append("⊤");
            }
            break;
        case 'v':
            switch(c2){
                case '~': apl.append("⍱");getc(file);break;
                case '-': apl.append("⍖");getc(file);break;
                default: apl.append("∨");
            }
            break;
        case 'V':
            switch(c2){
                case '~': apl.append("⍫");getc(file);break;
                default: apl.append("∇");
            }
            break;
        case 'w':
            switch(c2){
                case '_': apl.append("⍹");getc(file);break;
                default: apl.append("⍵");
            }
            break;
        case '<':
            switch(c2){
                case '=': apl.append("≤");getc(file);break;
                case '-': apl.append("←");getc(file);break;
                case '_': apl.append("⍚");getc(file);break;
            }
            break;
        case '>':
            switch(c2){
                case '=': apl.append("≥");getc(file);break;
                case '-': apl.append("←");getc(file);break;
                case '_': apl.append("⍚");getc(file);break;
                default: apl.append("⊃");
            }
            break;
        case '|':
            switch(c2){
                case '^': apl.append("↑");getc(file);break;
                case 'v': apl.append("↓");getc(file);break;
                case 'A': apl.append("⍋");getc(file);break;
                case 'V': apl.append("⍒");getc(file);break;
                case 'u': apl.append("⍦");getc(file);break;
                case 'c': apl.append("⍧");getc(file);break;
                case 'o': apl.append("≬");getc(file);break;
                case '>': apl.append("⍆");getc(file);break;
                case '<': apl.append("⍅");getc(file);break;
                case '~': apl.append("⍭");getc(file);break;
            }
            break;
        case '[': 
            switch(c2){
                case '=': apl.append("⌸");getc(file);break;
                case '\'':apl.append("⍞");getc(file);break;
                case ':': apl.append("⍠");getc(file);break;
                case ';': apl.append("⌺");getc(file);break;
                case '!': apl.append("⍯");getc(file);break;
                case '?': apl.append("⍰");getc(file);break;
                case '<': apl.append("⍃");getc(file);break;
                case '>': apl.append("⍄");getc(file);break;
                case 'A': apl.append("⍍");getc(file);break;
                case 'V': apl.append("⍔");getc(file);break;
                case '^': apl.append("⍓");getc(file);break;
                case 'v': apl.append("⍌");getc(file);break;
                case ']': apl.append("⌷");getc(file);break;
                case '/': apl.append("⍁");getc(file);break;
                case '\\':apl.append("⍂");getc(file);break;
                case 'u': apl.append("⍐");getc(file);break;
                case 'd': apl.append("⍗");getc(file);break;
                case 'l': apl.append("⍇");getc(file);break;
                case 'r': apl.append("⍈");getc(file);break;
                case 'o': apl.append("⌻");getc(file);break;
                case 'O': apl.append("⌼");getc(file);break;
                default: apl.append("⎕");
            }
            break;
        case ':':
            switch(c2){
                case '0': apl.append("⌹");getc(file);break;
                case '*': apl.append("⍣");getc(file);break;
                case 'o': apl.append("⍤");getc(file);break;
                case 'O': apl.append("⍥");getc(file);break;
                case '~': apl.append("⍨");getc(file);break;
                case '>': apl.append("⍩");getc(file);break;
                case 'T': apl.append("⍡");getc(file);break;
                case 'V': apl.append("⍢");getc(file);break;
                default: apl.append("¨");
            }
            break;
        case ';':
            switch(c2){
                case '_': apl.append("⍮");getc(file);break;
                default: apl.append("⋄");
            }
            break;
        default: apl+=c;
    }

    return false;
}

int main(int argc, char *argv[]){
    bool run = false;
    string out_filename = "out";

    int opt;
    while ((opt = ::getopt(argc, argv, ":eo:")) != -1) {
        switch (opt) {
            case 'e':
                run = true;
                break;
            case 'o':
                out_filename = optarg;
                break;
            case ':':
                std::cerr << "Error: Option -" << static_cast<char>(optopt) << " requires an argument.\n";
                return 1;
            case '?':
            default:
                std::cerr << "Error: Unknown option -" << static_cast<char>(optopt) << "\n";
                return 1;
        }
    }

    FILE *file = fopen(argv[optind], "r");
    string apl = "";
    char c = '\0';

    while((c=getc(file)) != EOF){
        if(c=='$'){ 
            if(parse(apl,file)) break;
            else continue;
        }
        else apl+=c;
    }

    fclose(file);
    apl.append("\n)OFF\n");

    if(run) exec(apl);
    else{
        std::ofstream outFile(out_filename.append(".apl"));

        if (!outFile.is_open()) {
            std::cerr << "Error: Could not open or create the file.\n";
            return 1;
        }

        outFile << apl;

        outFile.close();
    }

    return 0;
}