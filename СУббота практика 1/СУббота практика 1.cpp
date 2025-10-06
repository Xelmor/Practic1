// commit
#include <algorithm>
#include <iostream>
#include <sstream>
#include <clocale>
#include <string>
#include <vector>
#include <set>
#include <fstream>
using namespace std;

// Команды
const set<string> MainCommandsFirst = {
    "start",
    "exit",
    "menu"
};

const set<string> PostStartCommands = {
    "cd",
    "ls",
    "exit",
    "menu",
    "history",
    "head",
    "du",
    "rmdir"
};
vector<string> historyList;

//VFS
struct Node {
    string name;
    bool isDir;
    vector<Node*> children;
    vector<string> content;
    Node* parent;

    Node(string n, bool d, Node* p = nullptr) : name(n), isDir(d), parent(p) {}
};

Node* root = new Node("root", true);
Node* currentDir = root;

// Найти узел
Node* findChild(Node* dir, const string& name) {
    for (auto c : dir->children) {
        if (c->name == name) return c;
    }
    return nullptr;
}

//Команды
void MainMenu() {
    cout << "> Запустить работу программы\n"
        << "> Завершить работу программы\n\n";
}

void CommandStart() {
    cout << "[stub] start executed\n";
}

void CommandExit() {
    cout << "[stub] exit executed\n";
}

void CommandMenu() {
    cout << "[stub] menu executed\n";
}

// cd
void CommandCD(const vector<string>& args) {
    if (args.empty()) {
        currentDir = root;
        cout << "Переход в домашнюю директорию\n";
    }
    else {
        string dirName = args[0];
        if (dirName == ".." && currentDir->parent != nullptr) {
            currentDir = currentDir->parent;
            cout << "Переход в ..\n";
            return;
        }
        Node* next = findChild(currentDir, dirName);
        if (next && next->isDir) {
            currentDir = next;
            cout << "Переход в:" << dirName << endl;
        }
        else {
            cout << "Ошибка: директории " << dirName << " нет\n";
        }
    }
}

// ls
void CommandLS(const vector<string>& args) {
    cout << "Файлы в текущей директории:\n";
    for (auto c : currentDir->children) {
        cout << (c->isDir ? "[D] " : "[F] ") << c->name << "\n";
    }
}

// history
void CommandHistory() {
    cout << "История команд:\n";
    for (size_t i = 0; i < historyList.size(); i++) {
        cout << i + 1 << ": " << historyList[i] << "\n";
    }
}

// head
void CommandHead(const vector<string>& args) {
    if (args.empty()) {
        cout << "Ошибка: укажите файл\n";
        return;
    }
    Node* f = findChild(currentDir, args[0]);
    if (!f || f->isDir) {
        cout << "Ошибка: это не файл\n";
        return;
    }
    cout << "Первые строки файла " << f->name << ":\n";
    for (int i = 0; i < (int)f->content.size() && i < 10; i++) {
        cout << f->content[i] << "\n";
    }
}

// du
int calcSize(Node* d) {
    if (!d->isDir) return (int)d->content.size();
    int sum = 0;
    for (auto c : d->children) sum += calcSize(c);
    return sum;
}

void CommandDU() {
    cout << "Размер текущей директории (в строках): " << calcSize(currentDir) << "\n";
}

// rmdir
void CommandRmdir(const vector<string>& args) {
    if (args.empty()) {
        cout << "Ошибка: укажите папку\n";
        return;
    }
    Node* d = findChild(currentDir, args[0]);
    if (!d || !d->isDir) {
        cout << "Ошибка: нет такой папки\n";
        return;
    }
    if (!d->children.empty()) {
        cout << "Ошибка: папка не пустая\n";
        return;
    }
    auto& ch = currentDir->children;
    ch.erase(remove(ch.begin(), ch.end(), d), ch.end());
    delete d;
    cout << "Папка удалена\n";
}

//Парсер
string UserCommand(const set<string>& ValidCommands, vector<string>& args) {
    string input;
    cout << "C:\\Users\\$LEXMAX: ";
    getline(cin, input);
    cout << "\n";

    if (input.empty()) return "";

    historyList.push_back(input);

    stringstream ss(input);
    string command;
    ss >> command;

    transform(command.begin(), command.end(), command.begin(),
        [](unsigned char c) { return static_cast<char>(tolower(c)); });

    args.clear();
    string arg;
    while (ss >> arg) args.push_back(arg);

    if (ValidCommands.count(command)) {
        return command;
    }
    else {
        cout << "    --------------------\n"
            << "Неверная команда.\n"
            << "    --------------------\n\n";
        return "";
    }
}

//MAIN
int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "RU");
    cout << "Welcome to console application.\n"
        << "Visual Studio Community [Version 1].\n\n";

    // Создаем тестовую VFS
    Node* etc = new Node("etc", true, root);
    Node* home = new Node("home", true, root);
    Node* f1 = new Node("readme.txt", false, root);
    f1->content = { "line1", "line2", "line3" };
    root->children = { etc, home, f1 };

    Node* log = new Node("log.txt", false, etc);
    log->content = { "log1", "log2", "log3", "log4", "log5" };
    etc->children.push_back(log);

    bool IsStarted = false;
    vector<string> args;

    MainMenu();
    string cmd = UserCommand(MainCommandsFirst, args);

    if (cmd == "start") {
        CommandStart();
        IsStarted = true;
    }
    else if (cmd == "exit") {
        CommandExit();
        return 0;
    }
    else if (cmd == "menu") {
        CommandMenu();
    }

    if (IsStarted) {
        cout << "Теперь доступны команды cd, ls, exit, menu, history, head, du, rmdir\n";
        while (true) {
            string next = UserCommand(PostStartCommands, args);

            if (next == "cd") CommandCD(args);
            else if (next == "ls") CommandLS(args);
            else if (next == "exit") { CommandExit(); break; }
            else if (next == "menu") CommandMenu();
            else if (next == "history") CommandHistory();
            else if (next == "head") CommandHead(args);
            else if (next == "du") CommandDU();
            else if (next == "rmdir") CommandRmdir(args);
        }
    }
    system("pause");
    return 0;
}
