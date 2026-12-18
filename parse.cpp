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
        if(isspace(c)||c=='\n'){
            apl+=c;
            continue;
        }
        parse(apl,c);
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