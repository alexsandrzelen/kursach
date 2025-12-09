#include "FilmLibrary.h"
#include <algorithm>
#include <iomanip>
#include <sstream>


using namespace std;

// ==================== Специализация сортировки для shared_ptr<Film> ====================
template<>
void Queue<shared_ptr<Film>>::sort(SortMode mode, bool ascending) {

    if (!head || !head->next) return;

    bool swapped;
    do {
        swapped = false;
        Node* cur = head;

        while (cur->next) {
            bool shouldSwap = false;

            // Используем разные критерии сравнения в зависимости от режима
            switch (mode) {
            case SortMode::TITLE: {
                string title1 = cur->data->getTitle();
                string title2 = cur->next->data->getTitle();
                shouldSwap = ascending ? (title1 > title2) : (title1 < title2);
                break;
            }
            case SortMode::YEAR: {
                int year1 = cur->data->getYear();
                int year2 = cur->next->data->getYear();
                shouldSwap = ascending ? (year1 > year2) : (year1 < year2);
                break;
            }
            case SortMode::DIRECTOR: {
                string dir1 = cur->data->getDirector();
                string dir2 = cur->next->data->getDirector();
                shouldSwap = ascending ? (dir1 > dir2) : (dir1 < dir2);
                break;
            }
            case SortMode::DURATION: {
                int dur1 = cur->data->getDuration();
                int dur2 = cur->next->data->getDuration();
                shouldSwap = ascending ? (dur1 > dur2) : (dur1 < dur2);
                break;
            }
            case SortMode::RATING: {
                double rating1 = cur->data->getRating();
                double rating2 = cur->next->data->getRating();
                shouldSwap = ascending ? (rating1 < rating2) : (rating1 > rating2); // По убыванию по умолчанию
                break;
            }
            case SortMode::GENRE: {
                string genre1 = cur->data->getType();
                string genre2 = cur->next->data->getType();
                shouldSwap = ascending ? (genre1 > genre2) : (genre1 < genre2);
                break;
            }
            }

            if (shouldSwap) {
                swap(cur->data, cur->next->data);
                swapped = true;
            }

            cur = cur->next;
        }
    } while (swapped);
}

// ==================== Реализация HomeFilmLibrary ====================

HomeFilmLibrary::HomeFilmLibrary() = default;

HomeFilmLibrary::HomeFilmLibrary(const HomeFilmLibrary& other) {
    // Создаем глубокую копию
    for (auto it = other.films.begin(); it != other.films.end(); ++it) {
        films.enqueue(*it);
    }
}

void HomeFilmLibrary::printTableLine(int widths[], int numCols, char corner, char line) const {
    cout << corner;
    for (int i = 0; i < numCols; i++) {
        for (int j = 0; j < widths[i] + 2; j++) {
            cout << line;
        }
        cout << corner;
    }
    cout << endl;
}

void HomeFilmLibrary::printTableRow(const vector<string>& values, int widths[], int numCols) const {
    cout << "|";
    for (int i = 0; i < numCols; i++) {
        cout << " " << left << setw(widths[i]) << values[i] << " |";
    }
    cout << endl;
}

void HomeFilmLibrary::addFilm(shared_ptr<Film> film) {
    films.enqueue(film);
    cout << "\nФильм \"" << film->getTitle() << "\" добавлен в фильмотеку." << endl;
}

void HomeFilmLibrary::displayAllFilmsTable() const {
    if (films.isEmpty()) {
        cout << "\n========================================" << endl;
        cout << "       Фильмотека пуста :(        " << endl;
        cout << "========================================\n" << endl;
        return;
    }

    // Определяем ширину колонок
    const int numCols = 7;
    int colWidths[numCols] = { 4, 35, 8, 20, 10, 12, 15 }; // №, Название, Год, Режиссер, Длит., Жанр, Рейтинг

    // Корректируем ширину в зависимости от количества фильмов
    colWidths[0] = to_string(films.size()).length() + 1;

    // Шапка таблицы
    cout << "\n";
    printTableLine(colWidths, numCols, '+', '=');

    vector<string> headers = { "№", "Название фильма", "Год", "Режиссер", "Длит.", "Жанр", "Рейтинг" };
    printTableRow(headers, colWidths, numCols);

    printTableLine(colWidths, numCols, '+', '=');

    // Данные фильмов
    int index = 1;
    for (auto it = films.begin(); it != films.end(); ++it, ++index) {
        vector<string> row = {
            to_string(index),
            (*it)->getTitle().substr(0, colWidths[1] - 3) + ((*it)->getTitle().length() > colWidths[1] - 3 ? "..." : ""),
            to_string((*it)->getYear()),
            (*it)->getDirector().substr(0, colWidths[3] - 3) + ((*it)->getDirector().length() > colWidths[3] - 3 ? "..." : ""),
            (*it)->getFormattedDuration(),
            (*it)->getType(),
            to_string((*it)->getRating()).substr(0, 4) + "/10"
        };
        printTableRow(row, colWidths, numCols);

        // Разделительная линия между строками (кроме последней)
        auto nextIt = it;
        ++nextIt;
        if (nextIt != films.end()) {
            printTableLine(colWidths, numCols, '+', '-');
        }
    }

    // Подвал таблицы
    printTableLine(colWidths, numCols, '+', '=');
    cout << "Всего фильмов: " << films.size() << endl;
}

void HomeFilmLibrary::displayFilmDetails(int index) const {
    if (index < 1 || index > films.size()) {
        cout << "Неверный номер фильма!" << endl;
        return;
    }

    auto film = films.get(index - 1);

    cout << "\n";
    cout << "==========================================================" << endl;
    cout << "               ДЕТАЛЬНАЯ ИНФОРМАЦИЯ                     " << endl;
    cout << "==========================================================" << endl;

    auto details = film->getDetails();
    vector<pair<string, string>> filmInfo = {
        {"Название", film->getTitle()},
        {"Год", to_string(film->getYear())},
        {"Режиссер", film->getDirector()},
        {"Длительность", film->getFormattedDuration() + " (" + to_string(film->getDuration()) + " мин.)"},
        {"Рейтинг", to_string(film->getRating()).substr(0, 4) + "/10"},
        {"Страна", film->getCountry()},
        {"Язык", film->getLanguage()}
    };

    // Добавляем специфичные для жанра детали
    for (const auto& detail : details) {
        if (detail.first != "Тип" && detail.first != "Страна" && detail.first != "Язык") {
            filmInfo.push_back(detail);
        }
    }

    // Выводим информацию
    for (const auto& info : filmInfo) {
        cout << "  " << left << setw(20) << info.first
            << ": " << info.second << endl;
    }

    cout << "==========================================================" << endl;
}

void HomeFilmLibrary::searchByTitle(const string& title) const {
    auto result = films.find([&title](shared_ptr<Film> film) {
        string filmTitle = film->getTitle();
        transform(filmTitle.begin(), filmTitle.end(), filmTitle.begin(), ::tolower);
        string searchTitle = title;
        transform(searchTitle.begin(), searchTitle.end(), searchTitle.begin(), ::tolower);
        return filmTitle.find(searchTitle) != string::npos;
        });

    if (result.isEmpty()) {
        cout << "\nФильмы с названием \"" << title << "\" не найдены." << endl;
        return;
    }

    cout << "\n==========================================================" << endl;
    cout << " Найдено " << result.size() << " фильмов по запросу: \"" << title << "\"" << endl;
    cout << "==========================================================\n" << endl;

    const int numCols = 6;
    int colWidths[numCols] = { 4, 30, 8, 20, 12, 15 }; // №, Название, Год, Режиссер, Жанр, Рейтинг

    printTableLine(colWidths, numCols, '+', '-');

    vector<string> headers = { "№", "Название", "Год", "Режиссер", "Жанр", "Рейтинг" };
    printTableRow(headers, colWidths, numCols);

    printTableLine(colWidths, numCols, '+', '-');

    int index = 1;
    for (auto it = result.begin(); it != result.end(); ++it, ++index) {
        vector<string> row = {
            to_string(index),
            (*it)->getTitle(),
            to_string((*it)->getYear()),
            (*it)->getDirector(),
            (*it)->getType(),
            to_string((*it)->getRating()).substr(0, 4) + "/10"
        };
        printTableRow(row, colWidths, numCols);
    }

    printTableLine(colWidths, numCols, '+', '-');
}

void HomeFilmLibrary::searchByDirector(const string& director) const {
    auto result = films.find([&director](shared_ptr<Film> film) {
        return film->getDirector() == director;
        });

    if (result.isEmpty()) {
        cout << "\nФильмы режиссера \"" << director << "\" не найдены." << endl;
        return;
    }

    cout << "\n==========================================================" << endl;
    cout << " Фильмы режиссера: " << director << " (" << result.size() << " шт.)" << endl;
    cout << "==========================================================\n" << endl;

    int index = 1;
    for (auto it = result.begin(); it != result.end(); ++it, ++index) {
        cout << "[" << index << "] " << (*it)->getTitle()
            << " (" << (*it)->getYear() << ") "
            << " | Рейтинг: " << (*it)->getRating() << "/10"
            << " | Жанр: " << (*it)->getType() << endl;
    }
}

void HomeFilmLibrary::filterByYear(int year) const {
    auto result = films.find([year](shared_ptr<Film> film) {
        return film->getYear() == year;
        });

    if (result.isEmpty()) {
        cout << "\nФильмы " << year << " года не найдены." << endl;
        return;
    }

    cout << "\n==========================================================" << endl;
    cout << " Фильмы " << year << " года (" << result.size() << " шт.)" << endl;
    cout << "==========================================================\n" << endl;

    const int numCols = 5;
    int colWidths[numCols] = { 4, 35, 25, 15, 15 }; // №, Название, Режиссер, Жанр, Рейтинг

    printTableLine(colWidths, numCols, '+', '-');

    vector<string> headers = { "№", "Название", "Режиссер", "Жанр", "Рейтинг" };
    printTableRow(headers, colWidths, numCols);

    printTableLine(colWidths, numCols, '+', '-');

    int index = 1;
    for (auto it = result.begin(); it != result.end(); ++it, ++index) {
        vector<string> row = {
            to_string(index),
            (*it)->getTitle(),
            (*it)->getDirector(),
            (*it)->getType(),
            to_string((*it)->getRating()).substr(0, 4) + "/10"
        };
        printTableRow(row, colWidths, numCols);
    }

    printTableLine(colWidths, numCols, '+', '-');
}

void HomeFilmLibrary::filterByGenre(const string& genre) const {
    auto result = films.find([&genre](shared_ptr<Film> film) {
        return film->getType() == genre;
        });

    if (result.isEmpty()) {
        cout << "\nФильмы жанра \"" << genre << "\" не найдены." << endl;
        return;
    }

    cout << "\n==========================================================" << endl;
    cout << " Фильмы жанра: " << genre << " (" << result.size() << " шт.)" << endl;
    cout << "==========================================================\n" << endl;

    int index = 1;
    for (auto it = result.begin(); it != result.end(); ++it, ++index) {
        cout << "[" << index << "] " << (*it)->getTitle()
            << " (" << (*it)->getYear() << ") "
            << " | Режиссер: " << (*it)->getDirector()
            << " | Рейтинг: " << (*it)->getRating() << "/10" << endl;
    }
}

bool HomeFilmLibrary::removeFilm(const string& title) {
    int index = 0;
    bool found = false;

    // Ищем фильм по названию
    for (auto it = films.begin(); it != films.end(); ++it, ++index) {
        if ((*it)->getTitle() == title) {
            found = true;
            break;
        }
    }

    if (found) {
        films.removeAt(index);
        cout << "\nФильм \"" << title << "\" успешно удален." << endl;
        return true;
    }

    cout << "\nФильм \"" << title << "\" не найден." << endl;
    return false;
}

void HomeFilmLibrary::sortFilms(SortMode mode) {
    films.sort(mode);
    cout << "\nФильмы отсортированы!" << endl;
}

int HomeFilmLibrary::getFilmCount() const {
    return films.size();
}

void HomeFilmLibrary::showStatistics() const {
    if (films.isEmpty()) {
        cout << "\n========================================" << endl;
        cout << "   Нет данных для статистики     " << endl;
        cout << "========================================\n" << endl;
        return;
    }

    int totalDuration = 0;
    double totalRating = 0;
    int oldestYear = films.front()->getYear();
    int newestYear = films.front()->getYear();
    map<string, int> genreCount;
    map<int, int> yearCount;
    map<string, int> directorCount;

    for (auto it = films.begin(); it != films.end(); ++it) {
        auto film = *it;
        totalDuration += film->getDuration();
        totalRating += film->getRating();

        if (film->getYear() < oldestYear) oldestYear = film->getYear();
        if (film->getYear() > newestYear) newestYear = film->getYear();

        genreCount[film->getType()]++;
        yearCount[film->getYear()]++;
        directorCount[film->getDirector()]++;
    }

    // Находим самый популярный жанр
    string mostPopularGenre;
    int maxGenreCount = 0;
    for (const auto& genre : genreCount) {
        if (genre.second > maxGenreCount) {
            maxGenreCount = genre.second;
            mostPopularGenre = genre.first;
        }
    }

    // Находим самого продуктивного режиссера
    string mostProductiveDirector;
    int maxDirectorCount = 0;
    for (const auto& director : directorCount) {
        if (director.second > maxDirectorCount) {
            maxDirectorCount = director.second;
            mostProductiveDirector = director.first;
        }
    }

    // Красивый вывод статистики
    cout << "\n";
    cout << "==========================================================" << endl;
    cout << "               СТАТИСТИКА ФИЛЬМОТЕКИ                    " << endl;
    cout << "==========================================================" << endl;

    vector<pair<string, string>> stats = {
        {"Всего фильмов:", to_string(films.size())},
        {"Общая длительность:", to_string(totalDuration / 60) + " ч. " + to_string(totalDuration % 60) + " мин."},
        {"Средний рейтинг:", to_string(totalRating / films.size()).substr(0, 4) + "/10"},
        {"Самый старый фильм:", to_string(oldestYear) + " год"},
        {"Самый новый фильм:", to_string(newestYear) + " год"},
        {"Самый популярный жанр:", mostPopularGenre + " (" + to_string(maxGenreCount) + " шт.)"},
        {"Самый продуктивный режиссер:", mostProductiveDirector + " (" + to_string(maxDirectorCount) + " фильмов)"}
    };

    for (const auto& stat : stats) {
        cout << "  " << left << setw(30) << stat.first
            << stat.second << endl;
    }

    cout << "\n  Распределение по жанрам:" << endl;

    for (const auto& genre : genreCount) {
        int percent = static_cast<int>((genre.second * 100.0) / films.size());
        cout << "    * " << left << setw(25) << genre.first
            << right << setw(3) << genre.second
            << " шт. (" << setw(2) << percent << "%)" << endl;
    }

    cout << "==========================================================" << endl;
}

const Queue<shared_ptr<Film>>& HomeFilmLibrary::getFilms() const {
    return films;
}

// Функции создания фильмов
shared_ptr<Film> createDramaFilm() {
    string title, director, country, language, mainTheme;
    int year, duration;
    double rating;
    bool isBasedOnBook;
    char basedOnBook;

    cout << "\nСоздание драматического фильма:" << endl;
    cout << "Название: ";
    getline(cin, title);
    cout << "Год: ";
    cin >> year;
    cin.ignore();
    cout << "Режиссер: ";
    getline(cin, director);
    cout << "Длительность (в минутах): ";
    cin >> duration;
    cin.ignore();
    cout << "Страна: ";
    getline(cin, country);
    cout << "Язык: ";
    getline(cin, language);
    cout << "Основная тема: ";
    getline(cin, mainTheme);
    cout << "Экранизация книги? (y/n): ";
    cin >> basedOnBook;
    isBasedOnBook = (basedOnBook == 'y' || basedOnBook == 'Y');
    cout << "Рейтинг (0-10): ";
    cin >> rating;
    cin.ignore();

    return make_shared<DramaFilm>(title, year, director, duration, country,
        language, mainTheme, isBasedOnBook, rating);
}

shared_ptr<Film> createComedyFilm() {
    string title, director, country, language, comedyStyle;
    int year, duration;
    double rating;
    bool hasRomanticPlot;
    char romanticPlot;

    cout << "\nСоздание комедийного фильма:" << endl;
    cout << "Название: ";
    getline(cin, title);
    cout << "Год: ";
    cin >> year;
    cin.ignore();
    cout << "Режиссер: ";
    getline(cin, director);
    cout << "Длительность (в минутах): ";
    cin >> duration;
    cin.ignore();
    cout << "Страна: ";
    getline(cin, country);
    cout << "Язык: ";
    getline(cin, language);
    cout << "Стиль комедии: ";
    getline(cin, comedyStyle);
    cout << "Есть романтический сюжет? (y/n): ";
    cin >> romanticPlot;
    hasRomanticPlot = (romanticPlot == 'y' || romanticPlot == 'Y');
    cout << "Рейтинг (0-10): ";
    cin >> rating;
    cin.ignore();

    return make_shared<ComedyFilm>(title, year, director, duration, country,
        language, comedyStyle, hasRomanticPlot, rating);
}

shared_ptr<Film> createSciFiFilm() {
    string title, director, country, language, technologyTheme;
    int year, duration, futuristicYear;
    double rating;

    cout << "\nСоздание научно-фантастического фильма:" << endl;
    cout << "Название: ";
    getline(cin, title);
    cout << "Год: ";
    cin >> year;
    cin.ignore();
    cout << "Режиссер: ";
    getline(cin, director);
    cout << "Длительность (в минутах): ";
    cin >> duration;
    cin.ignore();
    cout << "Страна: ";
    getline(cin, country);
    cout << "Язык: ";
    getline(cin, language);
    cout << "Технологическая тема: ";
    getline(cin, technologyTheme);
    cout << "Год, в котором происходит действие: ";
    cin >> futuristicYear;
    cout << "Рейтинг (0-10): ";
    cin >> rating;
    cin.ignore();

    return make_shared<SciFiFilm>(title, year, director, duration,
        country, language, technologyTheme,
        futuristicYear, rating);
}

shared_ptr<Film> createActionFilm() {
    string title, director, country, language, mainActionType;
    int year, duration, stuntScenesCount;
    double rating;

    cout << "\nСоздание боевика:" << endl;
    cout << "Название: ";
    getline(cin, title);
    cout << "Год: ";
    cin >> year;
    cin.ignore();
    cout << "Режиссер: ";
    getline(cin, director);
    cout << "Длительность (в минутах): ";
    cin >> duration;
    cin.ignore();
    cout << "Страна: ";
    getline(cin, country);
    cout << "Язык: ";
    getline(cin, language);
    cout << "Тип экшена: ";
    getline(cin, mainActionType);
    cout << "Количество трюковых сцен: ";
    cin >> stuntScenesCount;
    cout << "Рейтинг (0-10): ";
    cin >> rating;
    cin.ignore();

    return make_shared<ActionFilm>(title, year, director, duration,
        country, language, mainActionType,
        stuntScenesCount, rating);
}


shared_ptr<Film> HomeFilmLibrary::findFilm(const string& title) const {
    for (auto it = films.begin(); it != films.end(); ++it) {
        if ((*it)->getTitle() == title) {
            return *it;
        }
    }
    return nullptr;
}

// ==================== Реализация редактирования ====================

bool HomeFilmLibrary::editFilm(const string& title) {
    if (title.empty()) {
        return editFilmFromList();
    }

    // Ищем фильм по названию
    auto film = findFilm(title);
    if (!film) {
        cout << "\nФильм \"" << title << "\" не найден в фильмотеке." << endl;

        // Предлагаем выбрать из списка
        cout << "\nХотите выбрать фильм из списка? (y/n): ";
        char choice;
        cin >> choice;
        cin.ignore();

        if (choice == 'y' || choice == 'Y') {
            return editFilmFromList();
        }
        return false;
    }

    cout << "\n==========================================================" << endl;
    cout << "           РЕДАКТИРОВАНИЕ ФИЛЬМА: " << title << "          " << endl;
    cout << "==========================================================" << endl;

    // Показываем текущую информацию о фильме
    cout << "\nТЕКУЩАЯ ИНФОРМАЦИЯ О ФИЛЬМЕ:" << endl;
    cout << "-----------------------------" << endl;
    film->displayInfo();

    int choice;
    bool changesMade = false;

    do {
        cout << "\nЧто вы хотите отредактировать?" << endl;
        cout << "1. Название" << endl;
        cout << "2. Год выпуска" << endl;
        cout << "3. Режиссера" << endl;
        cout << "4. Длительность" << endl;
        cout << "5. Рейтинг" << endl;
        cout << "6. Страну" << endl;
        cout << "7. Язык" << endl;

        // Показываем специфичные опции в зависимости от типа фильма
        string filmType = film->getType();
        if (filmType == "Драма") {
            cout << "8. Основную тему" << endl;
            cout << "9. Признак экранизации книги" << endl;
        }
        else if (filmType == "Комедия") {
            cout << "8. Стиль комедии" << endl;
            cout << "9. Наличие романтического сюжета" << endl;
        }
        else if (filmType == "Научная фантастика") {
            cout << "8. Технологическую тему" << endl;
            cout << "9. Год действия в фильме" << endl;
        }
        else if (filmType == "Боевик") {
            cout << "8. Тип экшена" << endl;
            cout << "9. Количество трюковых сцен" << endl;
        }

        cout << "0. Завершить редактирование" << endl;
        cout << "Выберите опцию: ";
        cin >> choice;
        cin.ignore();

        bool validInput = false;

        switch (choice) {
        case 1: { // Изменить название
            string newTitle;
            cout << "Введите новое название: ";
            getline(cin, newTitle);
            if (!newTitle.empty()) {
                // Проверяем, нет ли уже фильма с таким названием
                if (findFilm(newTitle) && newTitle != title) {
                    cout << "Фильм с названием \"" << newTitle << "\" уже существует!" << endl;
                }
                else {
                    film->setTitle(newTitle);
                    cout << "Название изменено на \"" << newTitle << "\"" << endl;
                    changesMade = true;
                }
            }
            break;
        }
        case 2: { // Изменить год
            int newYear;
            cout << "Введите новый год выпуска: ";
            cin >> newYear;
            if (cin.good() && newYear > 1888 && newYear <= 2024) {
                film->setYear(newYear);
                cout << "Год выпуска изменен на " << newYear << endl;
                changesMade = true;
            }
            else {
                cout << "Некорректный год! Должен быть между 1889 и 2024." << endl;
                cin.clear();
            }
            cin.ignore();
            break;
        }
        case 3: { // Изменить режиссера
            string newDirector;
            cout << "Введите нового режиссера: ";
            getline(cin, newDirector);
            if (!newDirector.empty()) {
                film->setDirector(newDirector);
                cout << "Режиссер изменен на \"" << newDirector << "\"" << endl;
                changesMade = true;
            }
            break;
        }
        case 4: { // Изменить длительность
            int newDuration;
            cout << "Введите новую длительность (в минутах): ";
            cin >> newDuration;
            if (cin.good() && newDuration > 0 && newDuration < 1000) {
                film->setDuration(newDuration);
                cout << "Длительность изменена на " << newDuration << " минут" << endl;
                changesMade = true;
            }
            else {
                cout << "Некорректная длительность!" << endl;
                cin.clear();
            }
            cin.ignore();
            break;
        }
        case 5: { // Изменить рейтинг
            double newRating;
            cout << "Введите новый рейтинг (0.0 - 10.0): ";
            cin >> newRating;
            if (cin.good() && newRating >= 0 && newRating <= 10) {
                film->setRating(newRating);
                cout << "Рейтинг изменен на " << newRating << "/10" << endl;
                changesMade = true;
            }
            else {
                cout << "Некорректный рейтинг! Должен быть между 0 и 10." << endl;
                cin.clear();
            }
            cin.ignore();
            break;
        }
        case 6: { // Изменить страну
            string newCountry;
            cout << "Введите новую страну: ";
            getline(cin, newCountry);
            if (!newCountry.empty()) {
                film->setCountry(newCountry);
                cout << "Страна изменена на \"" << newCountry << "\"" << endl;
                changesMade = true;
            }
            break;
        }
        case 7: { // Изменить язык
            string newLanguage;
            cout << "Введите новый язык: ";
            getline(cin, newLanguage);
            if (!newLanguage.empty()) {
                film->setLanguage(newLanguage);
                cout << "Язык изменен на \"" << newLanguage << "\"" << endl;
                changesMade = true;
            }
            break;
        }
        case 8: { // Специфичные поля для разных жанров
            if (filmType == "Драма") {
                auto dramaFilm = dynamic_pointer_cast<DramaFilm>(film);
                if (dramaFilm) {
                    string newTheme;
                    cout << "Введите новую основную тему: ";
                    getline(cin, newTheme);
                    if (!newTheme.empty()) {
                        dramaFilm->setMainTheme(newTheme);
                        cout << "Основная тема изменена на \"" << newTheme << "\"" << endl;
                        changesMade = true;
                    }
                }
            }
            else if (filmType == "Комедия") {
                auto comedyFilm = dynamic_pointer_cast<ComedyFilm>(film);
                if (comedyFilm) {
                    string newStyle;
                    cout << "Введите новый стиль комедии: ";
                    getline(cin, newStyle);
                    if (!newStyle.empty()) {
                        comedyFilm->setComedyStyle(newStyle);
                        cout << "Стиль комедии изменен на \"" << newStyle << "\"" << endl;
                        changesMade = true;
                    }
                }
            }
            else if (filmType == "Научная фантастика") {
                auto sciFiFilm = dynamic_pointer_cast<SciFiFilm>(film);
                if (sciFiFilm) {
                    string newTheme;
                    cout << "Введите новую технологическую тему: ";
                    getline(cin, newTheme);
                    if (!newTheme.empty()) {
                        sciFiFilm->setTechnologyTheme(newTheme);
                        cout << "Технологическая тема изменена на \"" << newTheme << "\"" << endl;
                        changesMade = true;
                    }
                }
            }
            else if (filmType == "Боевик") {
                auto actionFilm = dynamic_pointer_cast<ActionFilm>(film);
                if (actionFilm) {
                    string newType;
                    cout << "Введите новый тип экшена: ";
                    getline(cin, newType);
                    if (!newType.empty()) {
                        actionFilm->setMainActionType(newType);
                        cout << "Тип экшена изменен на \"" << newType << "\"" << endl;
                        changesMade = true;
                    }
                }
            }
            break;
        }
        case 9: { // Другие специфичные поля
            if (filmType == "Драма") {
                auto dramaFilm = dynamic_pointer_cast<DramaFilm>(film);
                if (dramaFilm) {
                    char choice;
                    cout << "Это экранизация книги? (y/n): ";
                    cin >> choice;
                    cin.ignore();
                    bool isBasedOnBook = (choice == 'y' || choice == 'Y');
                    dramaFilm->setIsBasedOnBook(isBasedOnBook);
                    cout << "Признак экранизации книги установлен: "
                        << (isBasedOnBook ? "Да" : "Нет") << endl;
                    changesMade = true;
                }
            }
            else if (filmType == "Комедия") {
                auto comedyFilm = dynamic_pointer_cast<ComedyFilm>(film);
                if (comedyFilm) {
                    char choice;
                    cout << "Есть романтический сюжет? (y/n): ";
                    cin >> choice;
                    cin.ignore();
                    bool hasRomanticPlot = (choice == 'y' || choice == 'Y');
                    comedyFilm->setHasRomanticPlot(hasRomanticPlot);
                    cout << "Наличие романтического сюжета установлено: "
                        << (hasRomanticPlot ? "Да" : "Нет") << endl;
                    changesMade = true;
                }
            }
            else if (filmType == "Научная фантастика") {
                auto sciFiFilm = dynamic_pointer_cast<SciFiFilm>(film);
                if (sciFiFilm) {
                    int newYear;
                    cout << "Введите новый год действия в фильме: ";
                    cin >> newYear;
                    if (cin.good() && newYear > 0) {
                        sciFiFilm->setFuturisticYear(newYear);
                        cout << "Год действия изменен на " << newYear << endl;
                        changesMade = true;
                    }
                    else {
                        cout << "Некорректный год!" << endl;
                        cin.clear();
                    }
                    cin.ignore();
                }
            }
            else if (filmType == "Боевик") {
                auto actionFilm = dynamic_pointer_cast<ActionFilm>(film);
                if (actionFilm) {
                    int newCount;
                    cout << "Введите новое количество трюковых сцен: ";
                    cin >> newCount;
                    if (cin.good() && newCount >= 0) {
                        actionFilm->setStuntScenesCount(newCount);
                        cout << "Количество трюковых сцен изменено на " << newCount << endl;
                        changesMade = true;
                    }
                    else {
                        cout << "Некорректное количество!" << endl;
                        cin.clear();
                    }
                    cin.ignore();
                }
            }
            break;
        }
        case 0: // Завершить редактирование
            if (changesMade) {
                cout << "\n==========================================================" << endl;
                cout << "Изменения сохранены успешно!" << endl;
                cout << "Актуальная информация о фильме:" << endl;
                cout << "-----------------------------" << endl;
                film->displayInfo();
            }
            else {
                cout << "\nИзменения не были внесены." << endl;
            }
            break;
        default:
            cout << "Неверный выбор. Попробуйте снова." << endl;
        }

    } while (choice != 0);

    return changesMade;
}

bool HomeFilmLibrary::editFilmFromList() {
    if (films.isEmpty()) {
        cout << "\nФильмотека пуста. Нечего редактировать." << endl;
        return false;
    }

    cout << "\n==========================================================" << endl;
    cout << "          ВЫБЕРИТЕ ФИЛЬМ ДЛЯ РЕДАКТИРОВАНИЯ             " << endl;
    cout << "==========================================================" << endl;

    // Показываем все фильмы в компактном формате
    displayAllFilmsTable();

    int filmNumber;
    cout << "\nВведите номер фильма для редактирования (0 для отмены): ";
    cin >> filmNumber;
    cin.ignore();

    if (filmNumber == 0) {
        cout << "Редактирование отменено." << endl;
        return false;
    }

    if (filmNumber < 1 || filmNumber > films.size()) {
        cout << "Неверный номер фильма!" << endl;
        return false;
    }

    // Получаем фильм по индексу
    shared_ptr<Film> film = films.get(filmNumber - 1);
    if (!film) {
        cout << "Ошибка: фильм не найден!" << endl;
        return false;
    }

    // Вызываем редактирование для этого фильма
    return editFilm(film->getTitle());
}

bool HomeFilmLibrary::quickEditRating() {
    if (films.isEmpty()) {
        cout << "\nФильмотека пуста. Нечего редактировать." << endl;
        return false;
    }

    cout << "\n==========================================================" << endl;
    cout << "          БЫСТРОЕ ИЗМЕНЕНИЕ РЕЙТИНГА                    " << endl;
    cout << "==========================================================" << endl;

    // Показываем все фильмы
    displayAllFilmsTable();

    int filmNumber;
    cout << "\nВведите номер фильма для изменения рейтинга (0 для отмены): ";
    cin >> filmNumber;
    cin.ignore();

    if (filmNumber == 0) {
        cout << "Изменение рейтинга отменено." << endl;
        return false;
    }

    if (filmNumber < 1 || filmNumber > films.size()) {
        cout << "Неверный номер фильма!" << endl;
        return false;
    }

    // Получаем фильм
    shared_ptr<Film> film = films.get(filmNumber - 1);

    // Показываем текущий рейтинг
    cout << "\nФильм: " << film->getTitle() << endl;
    cout << "Текущий рейтинг: " << film->getRating() << "/10" << endl;

    // Запрашиваем новый рейтинг
    double newRating;
    cout << "Введите новый рейтинг (0.0 - 10.0): ";
    cin >> newRating;
    cin.ignore();

    if (newRating >= 0 && newRating <= 10) {
        film->setRating(newRating);
        cout << "Рейтинг фильма \"" << film->getTitle()
            << "\" успешно изменен на " << newRating << "/10" << endl;
        return true;
    }
    else {
        cout << "Некорректный рейтинг! Должен быть между 0 и 10." << endl;
        return false;
    }
}

void HomeFilmLibrary::displayFilmsForSelection() const {
    if (films.isEmpty()) {
        cout << "\nФильмотека пуста." << endl;
        return;
    }

    const int numCols = 6;
    int colWidths[numCols] = { 4, 30, 8, 20, 12, 15 }; // №, Название, Год, Режиссер, Жанр, Рейтинг

    cout << "\n";
    printTableLine(colWidths, numCols, '+', '=');

    vector<string> headers = { "№", "Название", "Год", "Режиссер", "Жанр", "Рейтинг" };
    printTableRow(headers, colWidths, numCols);

    printTableLine(colWidths, numCols, '+', '=');

    int index = 1;
    for (auto it = films.begin(); it != films.end(); ++it, ++index) {
        vector<string> row = {
            to_string(index),
            (*it)->getTitle().substr(0, 28) + ((*it)->getTitle().length() > 28 ? "..." : ""),
            to_string((*it)->getYear()),
            (*it)->getDirector().substr(0, 18) + ((*it)->getDirector().length() > 18 ? "..." : ""),
            (*it)->getType(),
            to_string((*it)->getRating()).substr(0, 4) + "/10"
        };
        printTableRow(row, colWidths, numCols);
    }

    printTableLine(colWidths, numCols, '+', '=');
    cout << "Всего фильмов: " << films.size() << endl;
}

void HomeFilmLibrary::editFilmWithSearch() {
    if (films.isEmpty()) {
        cout << "\nФильмотека пуста. Нечего редактировать." << endl;
        return;
    }

    int choice;
    cout << "\nКак найти фильм для редактирования?" << endl;
    cout << "1. Показать все фильмы и выбрать номер" << endl;
    cout << "2. Поиск по названию" << endl;
    cout << "3. Поиск по режиссеру" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите: ";
    cin >> choice;
    cin.ignore();

    switch (choice) {
    case 1: {
        editFilmFromList();
        break;
    }
    case 2: {
        string title;
        cout << "\nВведите название или часть названия: ";
        getline(cin, title);

        // Ищем фильмы
        auto result = films.find([&title](shared_ptr<Film> film) {
            string filmTitle = film->getTitle();
            transform(filmTitle.begin(), filmTitle.end(), filmTitle.begin(), ::tolower);
            string searchTitle = title;
            transform(searchTitle.begin(), searchTitle.end(), searchTitle.begin(), ::tolower);
            return filmTitle.find(searchTitle) != string::npos;
            });

        if (result.isEmpty()) {
            cout << "Фильмы не найдены." << endl;
        }
        else if (result.size() == 1) {
            // Если найден один фильм - редактируем его
            editFilm(result.front()->getTitle());
        }
        else {
            // Если найдено несколько - показываем список для выбора
            cout << "\nНайдено " << result.size() << " фильмов:" << endl;

            int index = 1;
            for (auto it = result.begin(); it != result.end(); ++it, ++index) {
                cout << index << ". " << (*it)->getTitle()
                    << " (" << (*it)->getYear() << ") - "
                    << (*it)->getDirector() << endl;
            }

            int filmChoice;
            cout << "\nВыберите номер фильма для редактирования (0 для отмены): ";
            cin >> filmChoice;
            cin.ignore();

            if (filmChoice > 0 && filmChoice <= result.size()) {
                // Получаем фильм по индексу из результата поиска
                auto film = result.get(filmChoice - 1);
                editFilm(film->getTitle());
            }
        }
        break;
    }
    case 3: {
        string director;
        cout << "\nВведите имя режиссера: ";
        getline(cin, director);

        // Ищем фильмы
        auto result = films.find([&director](shared_ptr<Film> film) {
            return film->getDirector() == director;
            });

        if (result.isEmpty()) {
            cout << "Фильмы не найдены." << endl;
        }
        else if (result.size() == 1) {
            editFilm(result.front()->getTitle());
        }
        else {
            cout << "\nНайдено " << result.size() << " фильмов режиссера " << director << ":" << endl;

            int index = 1;
            for (auto it = result.begin(); it != result.end(); ++it, ++index) {
                cout << index << ". " << (*it)->getTitle()
                    << " (" << (*it)->getYear() << ")" << endl;
            }

            int filmChoice;
            cout << "\nВыберите номер фильма для редактирования (0 для отмены): ";
            cin >> filmChoice;
            cin.ignore();

            if (filmChoice > 0 && filmChoice <= result.size()) {
                auto film = result.get(filmChoice - 1);
                editFilm(film->getTitle());
            }
        }
        break;
    }
    case 0:
        cout << "Отмена редактирования." << endl;
        break;
    default:
        cout << "Неверный выбор." << endl;
    }
}



void displayEditMenu() {
    cout << "\n==========================================================" << endl;
    cout << "               РЕДАКТИРОВАНИЕ ФИЛЬМОВ                     " << endl;
    cout << "==========================================================" << endl;
    cout << "  1. Выбрать фильм из полного списка                    " << endl;
    cout << "  2. Найти фильм для редактирования                     " << endl;
    cout << "  3. Быстро изменить рейтинг фильма                     " << endl;
    cout << "  4. Ввести точное название фильма                      " << endl;
    cout << "  0. Назад в главное меню                              " << endl;
    cout << "==========================================================" << endl;
    cout << "Выберите действие: ";
}

// Обновляем displayMainMenu:
void displayMainMenu() {
    cout << "\n==========================================================" << endl;
    cout << "               ДОМАШНЯЯ ФИЛЬМОТЕКА                      " << endl;
    cout << "==========================================================" << endl;
    cout << "  1. Показать все фильмы (таблица)                    " << endl;
    cout << "  2. Добавить новый фильм                             " << endl;
    cout << "  3. Редактировать фильм                              " << endl;  // НОВЫЙ ПУНКТ
    cout << "  4. Поиск по названию                                " << endl;
    cout << "  5. Поиск по режиссеру                               " << endl;
    cout << "  6. Фильтр по году                                   " << endl;
    cout << "  7. Фильтр по жанру                                  " << endl;
    cout << "  8. Показать статистику                              " << endl;
    cout << "  9. Просмотреть детали фильма                       " << endl;
    cout << " 10. Удалить фильм                                    " << endl;
    cout << " 11. Сортировать фильмы                               " << endl;
    cout << "  0. Выход                                            " << endl;
    cout << "==========================================================" << endl;
    cout << "Выберите действие: ";
}

void displaySortMenu() {
    cout << "\n==========================================================" << endl;
    cout << "               СОРТИРОВКА ФИЛЬМОВ                        " << endl;
    cout << "==========================================================" << endl;
    cout << "  1. По названию (А-Я)                                " << endl;
    cout << "  2. По году (от старых к новым)                      " << endl;
    cout << "  3. По режиссеру (А-Я)                               " << endl;
    cout << "  4. По длительности (от коротких к длинным)          " << endl;
    cout << "  5. По рейтингу (от высокого к низкому)              " << endl;
    cout << "  6. По жанру (А-Я)                                   " << endl;
    cout << "  0. Назад в главное меню                             " << endl;
    cout << "==========================================================" << endl;
    cout << "Выберите критерий сортировки: ";
}