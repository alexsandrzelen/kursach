#pragma once

#include "Queue.h"
#include "MediaContent.h"
#include <memory>
#include <map>
#include <vector>
#include <functional>

using namespace std;

// Специализация сортировки для shared_ptr<Film>
template<>
void Queue<shared_ptr<Film>>::sort(SortMode mode, bool ascending);

// ==================== Класс для управления фильмотекой ====================
class HomeFilmLibrary {
private:
    Queue<shared_ptr<Film>> films;

    // Методы для отрисовки таблиц
    void printTableLine(int widths[], int numCols, char corner = '+', char line = '-') const;
    void printTableRow(const vector<string>& values, int widths[], int numCols) const;

public:
    HomeFilmLibrary();
    HomeFilmLibrary(const HomeFilmLibrary& other);

    // Основные операции
    void addFilm(shared_ptr<Film> film);
    void displayAllFilmsTable() const;
    void displayFilmDetails(int index) const;

    // Поиск и фильтрация
    void searchByTitle(const string& title) const;
    void searchByDirector(const string& director) const;
    void filterByYear(int year) const;
    void filterByGenre(const string& genre) const;

    // Управление
    bool removeFilm(const string& title);
    void sortFilms(SortMode mode);

    // НОВЫЙ МЕТОД ДЛЯ РЕДАКТИРОВАНИЯ
    bool editFilm(const string& title);

    // НОВЫЙ МЕТОД: Выбор фильма из списка для редактирования
    bool editFilmFromList();

    // НОВЫЙ МЕТОД: Быстрое редактирование рейтинга
    bool quickEditRating();

    void editFilmWithSearch();

    // Информация
    int getFilmCount() const;
    void showStatistics() const;

    // Доступ к данным
    const Queue<shared_ptr<Film>>& getFilms() const;

    // Вспомогательный метод для поиска фильма по названию
    shared_ptr<Film> findFilm(const string& title) const;
    void displayFilmsForSelection() const;
};

// Функции для создания фильмов
shared_ptr<Film> createDramaFilm();
shared_ptr<Film> createComedyFilm();
shared_ptr<Film> createSciFiFilm();
shared_ptr<Film> createActionFilm();

// Функции отображения меню
void displayMainMenu();
void displaySortMenu();
// НОВАЯ ФУНКЦИЯ ДЛЯ МЕНЮ РЕДАКТИРОВАНИЯ
void displayEditMenu();