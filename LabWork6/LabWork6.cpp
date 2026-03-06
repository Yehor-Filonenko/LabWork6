#include <iostream>
#include <random>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <cwctype>
#include <iterator>
#include <sstream>

#if _WIN32
#define NOMINMAX
#include <windows.h>
#endif // _WIN32

constexpr int STUDENT_COUNT = 20;
constexpr int BOOK_COUNT = 10;

// DataSet
const std::string languageSample[10] = {
    "Англійська", "Китайська", "Іспанська", "Польська", "Французька",
    "Бенгальська", "Португальська", "Індонезійська", "Японска", "Українська"
};

const std::string lastNameSample[50] = {
    "Білоус", "Бойко", "Бондар", "Василенко", "Вовк",
    "Гаврилюк", "Гончар", "Гордієнко", "Дяченко", "Жук",
    "Іщенко", "Карпенко", "Кириченко", "Клименко", "Коваль",
    "Козак", "Колесник", "Корнієнко", "Костенко", "Кравець",
    "Кравченко", "Кулик", "Лисенко", "Швець", "Мазур",
    "Мартинюк", "Мельник", "Мороз", "Яковенко", "Онищенко",
    "Павленко", "Петренко", "Пилипчук", "Поліщук", "Романюк",
    "Савченко", "Сергієнко", "Сидоренко", "Скрипник", "Ткаченко",
    "Тимошенко", "Хоменко", "Шаповал", "Шевченко", "Юрченко",
    "Яценко", "Захарченко", "Дорошенко", "Ковальчук", "Марченко"
};

const std::string firstNameSample[20] = {
    "Андрій", "Олександр", "Максим", "Вікторія", "Артем",
    "Іван", "Михайло", "Владислав", "Богдан", "Данило",
    "Роман", "Анна", "Марія", "Ілля", "Назар",
    "Арсен", "Віктор", "Павло", "Степан", "Софія"
};

//struct
struct TeachingExperience {
    bool isWorked;
    int yearsOfExp;
    std::string language;
};

struct StudentInfo {
    std::string lastName;
    bool isNeedDormitory;
    TeachingExperience exp;
};

struct Book {
    std::string fam;
    std::string nazv; // ._.
    unsigned int year;
};

//func
int randInt(int start, int end) {
    static std::random_device rand_dev;
    static std::mt19937       generator(rand_dev());
    std::uniform_int_distribution<int>  distr(start, end);
    return distr(generator);
}

std::vector<StudentInfo> genStudDataBase(int count) {
    std::vector<StudentInfo> data;
    data.resize(count);

    for (size_t i = 0; i < count; i++) {
        data[i].lastName = lastNameSample[randInt(0, std::size(lastNameSample) - 1)];
        data[i].isNeedDormitory = randInt(0, 1);
        data[i].exp.isWorked = randInt(0, 1);
        data[i].exp.yearsOfExp = data[i].exp.isWorked ? randInt(0, 10) : 0;
        data[i].exp.language = languageSample[randInt(0, std::size(languageSample) - 1)];
    }
    return data;
}

void printStudDataBase(const std::vector<StudentInfo>& dataBase) {
    std::cout << std::left
        << std::setw(12) << "Прізв."
        << std::setw(15) << "Гуртожиток"
        << std::setw(15) << "Стаж"
        << std::setw(8) << "Роки"
        << std::setw(12) << "Мова"
        << std::endl;

    for (const auto& s : dataBase) {
        std::cout
            << std::setw(12) << s.lastName
            << std::setw(15) << (s.isNeedDormitory ? "потребує" : "не потребує")
            << std::setw(15) << (s.exp.isWorked ? "працював" : "не працював")
            << std::setw(8) << s.exp.yearsOfExp
            << std::setw(12) << s.exp.language
            << std::endl;
    }
}

void printStudDetails(const std::vector<StudentInfo>& dataBase) {
    int dormCount = 0;
    int exp2plus = 0;

    for (const auto& s : dataBase) {
        dormCount += s.isNeedDormitory;
        exp2plus += (s.exp.isWorked && s.exp.yearsOfExp >= 2);
    }

    std::cout << "\nПотребують гуртожитку: "
        << dormCount << std::endl;
    std::cout << "\nДосвід викладання 2+ роки: "
        << exp2plus << std::endl;

    constexpr size_t langCount = std::size(languageSample);
    std::vector<int> languageCount(langCount, 0); 

    for (const auto& student : dataBase) {
        for (size_t j = 0; j < langCount; j++) {
            if (student.exp.language == languageSample[j]) {
                languageCount[j]++;
                break;
            }
        }
    }

    std::cout << "\nМовні групи:\n";
    std::cout << std::left
        << std::setw(20) << "Мова"
        << std::setw(10) << "Кількість"
        << std::endl;

    for (size_t i = 0; i < langCount; i++) {
        std::cout << std::setw(20) << languageSample[i]
            << std::setw(10) << languageCount[i]
            << std::endl;
    }
}

template <typename T>
T readInput(const char* prompt) {
    while (true) {
        try {
            T value;
            std::cout << prompt;
            std::cin >> value;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::runtime_error("Введено некоректне значення!");
            }

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        catch (std::exception& e) {
            std::cerr << e.what() << "\n";
        }
    }
}

template <>
std::string readInput<std::string>(const char* prompt) {
    while (true) {
        try {
            std::string value;
            std::cout << prompt; 
            if (!std::getline(std::cin, value)) {

                std::cin.clear();
                throw std::runtime_error("Введення недоступне!");
            }
            return value;
        }
        catch (std::exception& e) {
            std::cerr << e.what() << "\n";
        }
    }
}

std::vector<Book> genLibDataBase(int count) {
    std::vector<Book> library(count);
    bool autoMode = false;

    std::cout << "\nВведіть 0 для автоматичного заповнення залишку\n";

    for (size_t i = 0; i < count; i++) {

        auto getVal = [&](auto prompt, auto generator, auto sentinel) {
            if (autoMode) return generator();

            auto input = readInput<decltype(sentinel)>(prompt);
            if (input == sentinel) {
                autoMode = true;
                return generator();
            }
            return input;
            };

        library[i].fam = getVal("Введіть прізвище та імя автора: ", [&]() {
            return lastNameSample[randInt(0, std::size(lastNameSample) - 1)] + " " +
                firstNameSample[randInt(0, std::size(firstNameSample) - 1)];
            }, std::string("0"));

        library[i].nazv = getVal("Введіть назву книги: ", [&]() {
            return "Книга " + std::to_string(i + 1);
            }, std::string("0"));

        while (true) {
            int tempYear = getVal("Введіть рік видання: ", [&]() {
                return randInt(1980, 2026);
                }, 0);

            if (tempYear < 0) {
                std::cout << "Помилка: рік не може бути від'ємним!\n";
            }
            else {
                library[i].year = static_cast<unsigned int>(tempYear);
                break;
            }
        }

        std::cout << "Запис " << i + 1 << " додано\n";
    }
    return library;
}

void printLibDataBase(const std::vector<Book>& lib) {
    std::cout << std::left
        << std::setw(25) << "Автор"
        << std::setw(20) << "Назва"
        << std::setw(8) << "Рік видання"
        << std::endl;

    for (const auto& b : lib) {
        std::cout
            << std::setw(25) << b.fam
            << std::setw(20) << b.nazv
            << std::setw(8) << b.year << '\n';
    }
}

int levenshtein(const std::string& a, const std::string& b) {
    size_t n = a.size();
    size_t m = b.size();

    if (n == 0) return (int)m;
    if (m == 0) return (int)n;

    std::vector<std::vector<int>> d(n + 1, std::vector<int>(m + 1));

    for (size_t i = 0; i <= n; i++) d[i][0] = (int)i;
    for (size_t j = 0; j <= m; j++) d[0][j] = (int)j;

    for (size_t i = 1; i <= n; i++)
    {
        for (size_t j = 1; j <= m; j++)
        {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;

            d[i][j] = std::min({
                d[i - 1][j] + 1,
                d[i][j - 1] + 1,
                d[i - 1][j - 1] + cost
                });
        }
    }

    return d[n][m];
}

// _WIN32 specific
std::string normalize(std::string s) {
    for (char& ch : s) {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (uc >= 192 && uc <= 223) {
            ch = static_cast<char>(uc + 32);
        } else {
            ch = static_cast<char>(std::tolower(uc));
        }
    }
    return s;
}
std::vector<std::string> splitToWords(const std::string& s) {
    std::vector<std::string> words;
    std::stringstream ss(s);
    std::string word;
    while (ss >> word) {
        words.push_back(word);
    }
    return words;
}

std::vector<Book> searchBooks(const std::vector<Book>& data, const std::string& query) {
    std::vector<Book> result;
    if (query.empty()) return result;

    std::string lowerQuery = normalize(query);
    std::vector<std::string> queryWords = splitToWords(lowerQuery);

    for (const auto& book : data) {
        std::string famNorm = normalize(book.fam);
        std::string nazvNorm = normalize(book.nazv);
        std::string yearStr = std::to_string(book.year);

        bool isMatch = (famNorm.find(lowerQuery) != std::string::npos) ||
            (nazvNorm.find(lowerQuery) != std::string::npos) ||
            (yearStr.find(query) != std::string::npos);

        if (!isMatch) {
            std::vector<std::string> bookWords = splitToWords(famNorm + " " + nazvNorm);

            for (const auto& qWord : queryWords) {
                for (const auto& bWord : bookWords) {
                    int threshold = std::max(1, (int)(bWord.size() * 40 / 100));

                    if (levenshtein(bWord, qWord) <= threshold) {
                        isMatch = true;
                        break;
                    }
                }
                if (isMatch) break;
            }
        }

        if (isMatch) result.push_back(book);
    }
    return result;
}

void libSearcher(const std::vector<Book>& data)
{
    std::cout << "\nВведіть 0 для виходу з программи";

    while (true)
    {
        std::string query = readInput<std::string>("\nПошук: ");
        if (query == "0") break;

        auto results = searchBooks(data, query);

        if (results.empty()) {
            std::cout << "Нічого не знайдено\n";
        } else {
            std::cout << "\nЗнайдені результати:\n";
            printLibDataBase(results);
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    std::cout << "\nЗавдання 1 варіант 10\n";
    auto dataBase = genStudDataBase(STUDENT_COUNT);
    // output 
    printStudDataBase(dataBase);
    printStudDetails(dataBase);

    std::cout << "\nЗавдання 2 варіант 10\n";
    try {
        auto library = genLibDataBase(BOOK_COUNT);
        printLibDataBase(library);
        libSearcher(library);
    }
    catch (std::exception& e) {
        std::cerr << e.what() << "\n";
    }
    return 0;
}