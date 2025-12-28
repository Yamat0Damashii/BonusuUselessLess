#ifndef GRAMMAR_UTILS_H
#define GRAMMAR_UTILS_H

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

// Определение типа для Грамматики.
// Ключ (string) - это нетерминал (левая часть правила).
// Значение (vector<string>) - список правых частей (продукций).
// std::map автоматически сортирует ключи по алфавиту.
using Grammar = std::map<std::string, std::vector<std::string>>;


/**
 * Считывает грамматику из текстового файла.
 * Формат файла: S -> A B (разделитель "->", продукции через пробел).
 *
 * @param filePath Путь к файлу с грамматикой.
 * @param startSymbol Ссылка на строку, куда будет записан стартовый символ (первый встреченный нетерминал в файле).
 * @return Считанная грамматика в виде словаря.
 */
Grammar ReadGrammar(const std::string& filePath, std::string& startSymbol);

/**
 * Выводит грамматику в консоль.
 * Печатает список всех нетерминалов, найденных терминалов и список правил.
 *
 * @param grammar Грамматика для вывода.
 */
void PrintGrammar(const Grammar& grammar);

/**
 * Главная функция очистки: удаляет бесполезные символы.
 * Сначала удаляет непорождающие символы, затем недостижимые.
 *
 * @param grammar Грамматика, которая будет модифицирована (передача по ссылке).
 * @param startSymbol Стартовый символ грамматики (необходим для поиска достижимых).
 */
void RemoveUselessSymbols(Grammar& grammar, const std::string& startSymbol);

/**
 * Алгоритм поиска достижимых символов (BFS/Волна).
 * Удаляет из грамматики все символы, до которых нельзя добраться из startSymbol.
 *
 * @param grammar Грамматика для очистки.
 * @param startSymbol Стартовый символ, от которого начинается обход графа.
 */
void GetReachableSymbols(Grammar& grammar, const std::string& startSymbol);

/**
 * Алгоритм поиска порождающих символов (Bottom-Up).
 * Удаляет символы, которые не могут быть преобразованы в строку, состоящую только из терминалов.
 * Также удаляет продукции, содержащие удаленные ("мертвые") символы.
 *
 * @param grammar Грамматика для очистки.
 */
void GetGeneratingSymbols(Grammar& grammar);

#endif // GRAMMAR_UTILS_H