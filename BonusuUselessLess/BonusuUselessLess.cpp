#include "grammar_utils.h"

std::string Trim(const std::string& str)
{
    const std::string space = " \t\r\n";
    const auto strBegin = str.find_first_not_of(space);
    if (strBegin == std::string::npos) return "";
    const auto strEnd = str.find_last_not_of(space);
    const auto range = strEnd - strBegin + 1;
    return str.substr(strBegin, range);
}

std::vector<std::string> SplitBySpace(const std::string& str)
{
    std::istringstream iss(str);
    std::vector<std::string> result;
    std::string word;
    while (iss >> word)
        result.push_back(word);
    return result;
}

int main()
{
    std::setlocale(LC_ALL, "");

    for (int i = 1; i < 4; i++)
    {
        std::cout << "Пример №" << i << std::endl;

        std::string filename = "grammar" + std::to_string(i) + ".txt";

        std::string startSymbol;
        Grammar grammar = ReadGrammar(filename, startSymbol);

        if (grammar.empty())
        {
            std::cout << "Ошибка: Грамматика пуста или некорректна." << std::endl;
            if (i == 3) return 0;
            continue;
        }

        std::cout << "Исходная грамматика (Стартовый символ: " << startSymbol << "):" << std::endl;
        PrintGrammar(grammar);

        // Передаем стартовый символ в функцию очистки
        RemoveUselessSymbols(grammar, startSymbol);

        std::cout << "Обновлённая грамматика:\n" << std::endl;
        if (grammar.empty()) 
            std::cout << "(Грамматика пуста)" << std::endl;
        else 
            PrintGrammar(grammar);
        
        std::cout << "---------------------------------" << std::endl;
    }
    return 0;
}


Grammar ReadGrammar(const std::string& filePath, std::string& startSymbol)
{
    Grammar grammar;
    startSymbol = ""; // Сброс
    std::ifstream file(filePath);

    if (!file.is_open()) return grammar;

    std::string line;
    bool isFirstRule = true; // Флаг для поиска первого правила

    while (std::getline(file, line))
    {
        size_t delimPos = line.find("->");
        if (delimPos == std::string::npos) continue;

        std::string nonTerm = line.substr(0, delimPos);
        std::string Prod = line.substr(delimPos + 2);

        std::string left = Trim(nonTerm);
        std::vector<std::string> right = SplitBySpace(Prod);

        if (left.empty() || right.empty()) continue;

        // Если это первое считанное правило - запоминаем левую часть как стартовый символ
        if (isFirstRule) 
        {
            startSymbol = left;
            isFirstRule = false;
        }

        if (grammar.find(left) == grammar.end())
            grammar[left] = std::vector<std::string>();

        grammar[left].insert(grammar[left].end(), right.begin(), right.end());
    }

    return grammar;
}

void PrintGrammar(const Grammar& grammar)
{
    std::cout << "Множество нетерминальных символов:" << std::endl;
    for (const auto& pair : grammar)
        std::cout << pair.first << " ";
    std::cout << "\n\n";

    std::set<char> terminals;
    for (const auto& productions : grammar)
        for (const auto& production : productions.second)
            for (char c : production)
                if (!(c >= 'A' && c <= 'Z'))
                    terminals.insert(c);

    std::cout << "Множество терминальных символов:" << std::endl;
    for (char terminal : terminals)
        std::cout << terminal << " ";
    std::cout << "\n\n";

    std::cout << "Правила грамматики:" << std::endl;
    for (const auto& rule : grammar)
    {
        std::cout << rule.first << " -> ";
        for (size_t k = 0; k < rule.second.size(); ++k)
        {
            std::cout << rule.second[k];
            if (k < rule.second.size() - 1) std::cout << " | ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void RemoveUselessSymbols(Grammar& grammar, const std::string& startSymbol) 
{
    // 1. Сначала удаляем непорождающие символы (Generating)
    GetGeneratingSymbols(grammar);

    // 2. Затем удаляем недостижимые символы (Reachable)
    GetReachableSymbols(grammar, startSymbol);
}

void GetReachableSymbols(Grammar& grammar, const std::string& startSymbol)
{
    if (grammar.empty()) return; // Выход, если грамматика уже пуста

    // Если стартовый символ сам был удален как непорождающий, грамматика становится пустой
    if (grammar.find(startSymbol) == grammar.end()) {
        grammar.clear();
        return;
    }

    std::set<std::string> reachable;
    reachable.insert(startSymbol);

    bool updated = true;
    while (updated)
    {
        updated = false;
        for (const auto& rule : grammar)
        {
            if (reachable.count(rule.first))
            {
                for (const auto& production : rule.second)
                {
                    for (char c : production)
                    {
                        std::string s(1, c);
                        if (reachable.find(s) == reachable.end() && grammar.find(s) != grammar.end())
                        {
                            reachable.insert(s);
                            updated = true;
                        }
                    }
                }
            }
        }
    }

    std::vector<std::string> keysToRemove;
    for (const auto& pair : grammar)
        if (reachable.find(pair.first) == reachable.end())
            keysToRemove.push_back(pair.first);

    for (const auto& key : keysToRemove)
        grammar.erase(key);
}

void GetGeneratingSymbols(Grammar& grammar)
{
    std::set<std::string> generating;

    bool updated = true;
    while (updated)
    {
        updated = false;
        for (const auto& rule : grammar)
        {
            if (generating.count(rule.first)) continue;

            for (const auto& production : rule.second)
            {
                bool suitable = true;
                for (char c : production)
                {
                    std::string s(1, c);
                    bool isGenerating = generating.count(s);
                    bool isNotNonTerminal = !(c >= 'A' && c <= 'Z');

                    // Исправлена логика скобок
                    if (!isGenerating && !isNotNonTerminal)
                    {
                        suitable = false;
                        break;
                    }
                }

                if (suitable)
                {
                    generating.insert(rule.first);
                    updated = true;
                    break;
                }
            }
        }
    };

    std::vector<std::string> keysToRemove;
    for (const auto& pair : grammar)
        if (generating.find(pair.first) == generating.end())
            keysToRemove.push_back(pair.first);

    for (const auto& key : keysToRemove)
        grammar.erase(key);

    // Удаление продукций, содержащих удаленные символы
    for (auto& pair : grammar)
    {
        std::vector<std::string> newProductions;
        for (const auto& prod : pair.second)
        {
            bool keep = true;
            for (char c : prod)
            {
                std::string s(1, c);
                // Проверяем, если символ - нетерминал и его нет в списке generating
                if (!generating.count(s) && (c >= 'A' && c <= 'Z'))
                {
                    keep = false;
                    break;
                }
            }
            if (keep)
                newProductions.push_back(prod);
        }
        pair.second = newProductions;
    }
}