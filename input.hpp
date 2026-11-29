#ifndef INPUT_HPP
#define INPUT_HPP

#include <iostream>
#include <string>
#include <cstdlib>
#include "structures.hpp"

namespace input {

    inline std::string ReadLine() {
        std::string line;
        if (!std::getline(std::cin, line)) {
            std::cout <<std::endl<< "Ввід завершено. Вихід." << std::endl;
            std::exit(0);
        }
        if (!line.empty() && line.back() == '\r') line.pop_back();
        return line;
    }

    inline std::string trim(const std::string& s) {
        size_t b = 0, e = s.size();
        while (b < e && (s[b] == ' ' || s[b] == '\t')) ++b;
        while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t')) --e;
        return s.substr(b, e - b);
    }

    inline std::string lower(std::string s) {
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] >= 'A' && s[i] <= 'Z') {
                s[i] = (s[i] - 'A' + 'a');
            }
        }
        return s;
    }

    inline int ReadInt(const std::string& prompt, int min, int max) {
        while (true) {
            std::cout << prompt;
            std::string s = trim(ReadLine());
            if (s.empty()) {
                std::cout << "Помилка: ви нічого не ввели" << std::endl;
                continue;
            }
            size_t i = 0;
            bool negative = false;
            if (s[0] == '-' || s[0] == '+') {
                negative = (s[0] == '-');
                i = 1;
            }
            if (i == s.size()) {
                std::cout << "Помилка: після знака немає цифр" << std::endl;
                continue;
            }
            long long value = 0;
            bool ok = true;
            for (; i < s.size(); i++) {
                if (s[i] < '0' || s[i] > '9') { ok = false; break; }
                value = value * 10 + (s[i] - '0');
                if (value > 1000000000LL) value = 1000000001LL;  // захист від переповнення
            }
            if (!ok) {
                std::cout << "Помилка: потрібне ціле число (без літер і крапки)" << std::endl;
                continue;
            }
            if (negative) value = -value;
            if (value < min || value > max) {
                std::cout << "Помилка: число має бути від " << min << " до " << max << std::endl;
                continue;
            }
            return (int)value;
        }
    }

    inline int ReadQuantity(const std::string& prompt) {
        return ReadInt(prompt, 1, 1000000);
    }

    inline int ReadPercent(const std::string& prompt) {
        return ReadInt(prompt, 1, 90);
    }

    inline double ReadPrice(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string s = trim(ReadLine());

            if (s.empty()) {
                std::cout << "Помилка: ви нічого не ввели" << std::endl;
                continue;
            }
            int digits = 0, frac = 0;
            int DigitsCount = 0, FracCount = 0;
            bool separated = false, ok = true;
            for (size_t i = 0; i < s.size(); i++) {
                char c = s[i];
                if (c == '.' || c == ',') {
                    if (separated) { ok = false; break; }
                    separated = true;
                }
                else if (c >= '0' && c <= '9') {
                    if (!separated) {
                        digits = digits * 10 + (c - '0');
                        DigitsCount++;
                        if (DigitsCount > 9) { ok = false; break; }
                    }
                    else {
                        if (FracCount >= 2) { ok = false; break; }
                        frac = frac * 10 + (c - '0');
                        FracCount++;
                    }
                }
                else {
                    ok = false;
                    break;
                }
            }
            if (!ok || DigitsCount == 0 || (separated && FracCount == 0)) {
                std::cout << "Помилка: введіть ціну як число.число (додатне число, до 2 знаків після крапки)" << std::endl;
                continue;
            }
            double price = digits + (FracCount == 1 ? frac * 10 : frac) / 100.0;
            if (price <= 0.0) {
                std::cout << "Помилка: ціна має бути більшою за 0" << std::endl;
                continue;
            }
            return price;
        }
    }

    inline std::string ReadName(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string s = trim(ReadLine());

            if (s.empty()) {
                std::cout << "Помилка: назва не може бути порожньою" << std::endl;
                continue;
            }
            if (s.size() > 50) {
                std::cout << "Помилка: назва задовга (максимум 50 символів)" << std::endl;
                continue;
            }
            bool bad = false;
            for (size_t i = 0; i < s.size(); ++i) {
                char c = (s[i]);
                if (c < 32 || c == 127) { bad = true; break; }
            }
            if (bad) {
                std::cout << "Помилка: у назві є недопустимі символи" << std::endl;
                continue;
            }
            return s;
        }
    }

    inline Category ReadCategory(const std::string& prompt) {
        while (true) {
            std::cout << prompt << "\n  1. PAPER\n  2. WRITING\n  3. OTHER\n> ";
            std::string s = trim(ReadLine());
            std::string up = lower(s);

            if (up == "1" || up == "paper")   return Category::PAPER;
            if (up == "2" || up == "writing") return Category::WRITING;
            if (up == "3" || up == "other")   return Category::OTHER;

            if (s.empty()) std::cout << "Помилка: ви нічого не ввели" << std::endl;
            else std::cout << "Помилка: оберіть 1, 2 або 3 (або PAPER, WRITING, OTHER)" << std::endl;
        }
    }

}  // namespace input

#endif