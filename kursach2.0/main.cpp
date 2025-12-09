#include "FilmLibrary.h"
#include "MediaContent.h"
#include "Queue.h"
#include <Windows.h>
#include <locale.h>

// ==================== Пример использования ====================
int main() {
    setlocale(LC_ALL, "rus");
    system("chcp 1251>nul");
    HomeFilmLibrary myLibrary;

    // Добавление тестовых фильмов
    myLibrary.addFilm(make_shared<DramaFilm>(
        "Зеленая миля", 1999, "Фрэнк Дарабонт", 189, "США", "Английский",
        "Тюремная драма", true, 8.6
    ));

    myLibrary.addFilm(make_shared<ComedyFilm>(
        "Мальчишник в Вегасе", 2009, "Тодд Филлипс", 100, "США", "Английский",
        "Черная комедия", false, 7.7
    ));

    myLibrary.addFilm(make_shared<SciFiFilm>(
        "Бегущий по лезвию 2049", 2017, "Дени Вильнёв", 164, "США", "Английский",
        "Искусственный интеллект", 2049, 8.0
    ));

    myLibrary.addFilm(make_shared<ActionFilm>(
        "Безумный Макс: Дорога ярости", 2015, "Джордж Миллер", 120, "Австралия", "Английский",
        "Погони на автомобилях", 15, 8.1
    ));

    myLibrary.addFilm(make_shared<DramaFilm>(
        "Побег из Шоушенка", 1994, "Фрэнк Дарабонт", 142, "США", "Английский",
        "Тюремная драма", true, 9.3
    ));

    // Основное меню
    int choice;
    do {
        displayMainMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            myLibrary.displayAllFilmsTable();
            break;

        case 2: {
            int genreChoice;
            cout << "\nВыберите жанр фильма:" << endl;
            cout << "1. Драма" << endl;
            cout << "2. Комедия" << endl;
            cout << "3. Научная фантастика" << endl;
            cout << "4. Боевик" << endl;
            cout << "Выберите: ";
            cin >> genreChoice;
            cin.ignore();

            shared_ptr<Film> newFilm;
            switch (genreChoice) {
            case 1:
                newFilm = createDramaFilm();
                break;
            case 2:
                newFilm = createComedyFilm();
                break;
            case 3:
                newFilm = createSciFiFilm();
                break;
            case 4:
                newFilm = createActionFilm();
                break;
            default:
                cout << "Неверный выбор жанра!" << endl;
                continue;
            }

            if (newFilm) {
                myLibrary.addFilm(newFilm);
            }
            break;
        }
        case 3: { // Редактировать фильм
            int editChoice;
            do {
                displayEditMenu();
                cin >> editChoice;
                cin.ignore();

                switch (editChoice) {
                case 1: { // Выбрать из списка
                    myLibrary.editFilmFromList();
                    break;
                }
                case 2: { // Ввести название
                    string title;
                    cout << "\nВведите название фильма для редактирования: ";
                    getline(cin, title);
                    myLibrary.editFilm(title);
                    break;
                }
                case 3: { // Быстро изменить рейтинг
                    myLibrary.quickEditRating();
                    break;
                }
                case 4: { // Поиск и редактирование (новый вариант)
                    myLibrary.editFilmWithSearch();
                    break;
                }
                case 0:
                    cout << "Возврат в главное меню." << endl;
                    break;
                default:
                    cout << "Неверный выбор." << endl;
                }
            } while (editChoice != 0);
            break;
        }

        case 4: {
            string title;
            cout << "\nВведите название или часть названия: ";
            getline(cin, title);
            myLibrary.searchByTitle(title);
            break;
        }

        case 5: {
            string director;
            cout << "\nВведите имя режиссера: ";
            getline(cin, director);
            myLibrary.searchByDirector(director);
            break;
        }

        case 6: {
            int year;
            cout << "\nВведите год: ";
            cin >> year;
            myLibrary.filterByYear(year);
            break;
        }

        case 7: {
            string genre;
            cout << "\nДоступные жанры: Драма, Комедия, Научная фантастика, Боевик" << endl;
            cout << "Введите жанр: ";
            getline(cin, genre);
            myLibrary.filterByGenre(genre);
            break;
        }

        case 8:
            myLibrary.showStatistics();
            break;

        case 9: {
            int filmNumber;
            myLibrary.displayAllFilmsTable();
            cout << "\nВведите номер фильма для детального просмотра: ";
            cin >> filmNumber;
            cin.ignore();
            myLibrary.displayFilmDetails(filmNumber);
            break;
        }

        case 10: {
            string title;
            myLibrary.displayAllFilmsTable();
            cout << "\nВведите название фильма для удаления: ";
            getline(cin, title);
            myLibrary.removeFilm(title);
            break;
        }

        case 11: {
            int sortChoice;
            do {
                displaySortMenu();
                cin >> sortChoice;
                cin.ignore();

                if (sortChoice >= 1 && sortChoice <= 6) {
                    SortMode mode;
                    switch (sortChoice) {
                    case 1: mode = SortMode::TITLE; break;
                    case 2: mode = SortMode::YEAR; break;
                    case 3: mode = SortMode::DIRECTOR; break;
                    case 4: mode = SortMode::DURATION; break;
                    case 5: mode = SortMode::RATING; break;
                    case 6: mode = SortMode::GENRE; break;
                    }
                    myLibrary.sortFilms(mode);
                    myLibrary.displayAllFilmsTable();
                    break;
                }
                else if (sortChoice != 0) {
                    cout << "\nНеверный выбор. Попробуйте снова." << endl;
                }
            } while (sortChoice != 0);
            break;
        }

        case 0:
            cout << "\n==========================================================" << endl;
            cout << "          Спасибо за использование фильмотеки!          " << endl;
            cout << "                    До свидания!                        " << endl;
            cout << "==========================================================\n" << endl;
            break;

        default:
            cout << "\nНеверный выбор. Попробуйте снова." << endl;
        }
    } while (choice != 0);

    return 0;
}