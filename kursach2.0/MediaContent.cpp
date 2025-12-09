#include "MediaContent.h"

// ==================== Реализация MediaContent ====================

MediaContent::MediaContent(const string& title, int year, const string& director,
    int duration, double rating)
    : title(title), year(year), director(director),
    duration(duration), rating(rating) {
}

MediaContent::~MediaContent() = default;

void MediaContent::displayInfo() const {
    cout << "Название: " << title << endl;
    cout << "Год: " << year << endl;
    cout << "Режиссер: " << director << endl;
    cout << "Длительность: " << duration << " мин." << endl;
    cout << "Рейтинг: " << rating << "/10" << endl;
}

string MediaContent::getType() const {
    return "Медиаконтент";
}

map<string, string> MediaContent::getDetails() const {
    return { {"Тип", "Медиаконтент"} };
}

string MediaContent::getTitle() const { return title; }
int MediaContent::getYear() const { return year; }
string MediaContent::getDirector() const { return director; }
int MediaContent::getDuration() const { return duration; }
double MediaContent::getRating() const { return rating; }

string MediaContent::getFormattedDuration() const {
    int hours = duration / 60;
    int minutes = duration % 60;
    stringstream ss;
    ss << hours << ":" << setw(2) << setfill('0') << minutes;
    return ss.str();
}

// РЕАЛИЗАЦИЯ СЕТТЕРОВ MediaContent
void MediaContent::setTitle(const string& newTitle) {
    if (!newTitle.empty()) title = newTitle;
}

void MediaContent::setYear(int newYear) {
    if (newYear > 1888 && newYear <= 2024) year = newYear;
}

void MediaContent::setDirector(const string& newDirector) {
    if (!newDirector.empty()) director = newDirector;
}

void MediaContent::setDuration(int newDuration) {
    if (newDuration > 0 && newDuration < 1000) duration = newDuration;
}

void MediaContent::setRating(double newRating) {
    if (newRating >= 0 && newRating <= 10) rating = newRating;
}

ostream& operator<<(ostream& os, const MediaContent& content) {
    os << content.title << " (" << content.year << ") - " << content.director;
    return os;
}

// ==================== Реализация Film ====================

Film::Film(const string& title, int year, const string& director,
    int duration, const string& country, const string& language,
    double rating)
    : MediaContent(title, year, director, duration, rating),
    country(country), language(language) {
}

Film::~Film() = default;

void Film::displayInfo() const {
    MediaContent::displayInfo();
    cout << "Страна: " << country << endl;
    cout << "Язык: " << language << endl;
}

string Film::getType() const {
    return "Фильм";
}

map<string, string> Film::getDetails() const {
    auto details = MediaContent::getDetails();
    details["Тип"] = "Фильм";
    details["Страна"] = country;
    details["Язык"] = language;
    return details;
}

string Film::getCountry() const { return country; }
string Film::getLanguage() const { return language; }

// РЕАЛИЗАЦИЯ СЕТТЕРОВ Film
void Film::setCountry(const string& newCountry) {
    if (!newCountry.empty()) country = newCountry;
}

void Film::setLanguage(const string& newLanguage) {
    if (!newLanguage.empty()) language = newLanguage;
}

ostream& operator<<(ostream& os, const Film& film) {
    os << film.title << " (" << film.year << ") - " << film.director
        << " [" << film.getType() << "]";
    return os;
}

// ==================== Реализация DramaFilm ====================

DramaFilm::DramaFilm(const string& title, int year, const string& director,
    int duration, const string& country, const string& language,
    const string& mainTheme, bool isBasedOnBook, double rating)
    : Film(title, year, director, duration, country, language, rating),
    mainTheme(mainTheme), isBasedOnBook(isBasedOnBook) {
}

void DramaFilm::displayInfo() const {
    Film::displayInfo();
    cout << "Жанр: Драма" << endl;
    cout << "Основная тема: " << mainTheme << endl;
    cout << "Экранизация книги: " << (isBasedOnBook ? "Да" : "Нет") << endl;
}

string DramaFilm::getType() const {
    return "Драма";
}

map<string, string> DramaFilm::getDetails() const {
    auto details = Film::getDetails();
    details["Жанр"] = "Драма";
    details["Тема"] = mainTheme;
    details["Экранизация"] = isBasedOnBook ? "Да" : "Нет";
    return details;
}

string DramaFilm::getMainTheme() const { return mainTheme; }
bool DramaFilm::getIsBasedOnBook() const { return isBasedOnBook; }

// РЕАЛИЗАЦИЯ СЕТТЕРОВ DramaFilm
void DramaFilm::setMainTheme(const string& newTheme) {
    if (!newTheme.empty()) mainTheme = newTheme;
}

void DramaFilm::setIsBasedOnBook(bool newValue) {
    isBasedOnBook = newValue;
}

// ==================== Реализация ComedyFilm ====================

ComedyFilm::ComedyFilm(const string& title, int year, const string& director,
    int duration, const string& country, const string& language,
    const string& comedyStyle, bool hasRomanticPlot, double rating)
    : Film(title, year, director, duration, country, language, rating),
    comedyStyle(comedyStyle), hasRomanticPlot(hasRomanticPlot) {
}

void ComedyFilm::displayInfo() const {
    Film::displayInfo();
    cout << "Жанр: Комедия" << endl;
    cout << "Стиль комедии: " << comedyStyle << endl;
    cout << "Романтический сюжет: " << (hasRomanticPlot ? "Да" : "Нет") << endl;
}

string ComedyFilm::getType() const {
    return "Комедия";
}

map<string, string> ComedyFilm::getDetails() const {
    auto details = Film::getDetails();
    details["Жанр"] = "Комедия";
    details["Стиль"] = comedyStyle;
    details["Романтика"] = hasRomanticPlot ? "Да" : "Нет";
    return details;
}

string ComedyFilm::getComedyStyle() const { return comedyStyle; }
bool ComedyFilm::getHasRomanticPlot() const { return hasRomanticPlot; }

// РЕАЛИЗАЦИЯ СЕТТЕРОВ ComedyFilm
void ComedyFilm::setComedyStyle(const string& newStyle) {
    if (!newStyle.empty()) comedyStyle = newStyle;
}

void ComedyFilm::setHasRomanticPlot(bool newValue) {
    hasRomanticPlot = newValue;
}

// ==================== Реализация SciFiFilm ====================

SciFiFilm::SciFiFilm(const string& title, int year, const string& director,
    int duration, const string& country, const string& language,
    const string& technologyTheme, int futuristicYear, double rating)
    : Film(title, year, director, duration, country, language, rating),
    technologyTheme(technologyTheme), futuristicYear(futuristicYear) {
}

void SciFiFilm::displayInfo() const {
    Film::displayInfo();
    cout << "Жанр: Научная фантастика" << endl;
    cout << "Технологическая тема: " << technologyTheme << endl;
    cout << "Действие происходит в году: " << futuristicYear << endl;
}

string SciFiFilm::getType() const {
    return "Научная фантастика";
}

map<string, string> SciFiFilm::getDetails() const {
    auto details = Film::getDetails();
    details["Жанр"] = "Научная фантастика";
    details["Технологии"] = technologyTheme;
    details["Год действия"] = to_string(futuristicYear);
    return details;
}

string SciFiFilm::getTechnologyTheme() const { return technologyTheme; }
int SciFiFilm::getFuturisticYear() const { return futuristicYear; }

// РЕАЛИЗАЦИЯ СЕТТЕРОВ SciFiFilm
void SciFiFilm::setTechnologyTheme(const string& newTheme) {
    if (!newTheme.empty()) technologyTheme = newTheme;
}

void SciFiFilm::setFuturisticYear(int newYear) {
    if (newYear > 0) futuristicYear = newYear;
}

// ==================== Реализация ActionFilm ====================

ActionFilm::ActionFilm(const string& title, int year, const string& director,
    int duration, const string& country, const string& language,
    const string& mainActionType, int stuntScenesCount, double rating)
    : Film(title, year, director, duration, country, language, rating),
    mainActionType(mainActionType), stuntScenesCount(stuntScenesCount) {
}

void ActionFilm::displayInfo() const {
    Film::displayInfo();
    cout << "Жанр: Боевик" << endl;
    cout << "Тип экшена: " << mainActionType << endl;
    cout << "Количество трюковых сцен: " << stuntScenesCount << endl;
}

string ActionFilm::getType() const {
    return "Боевик";
}

map<string, string> ActionFilm::getDetails() const {
    auto details = Film::getDetails();
    details["Жанр"] = "Боевик";
    details["Тип экшена"] = mainActionType;
    details["Трюковые сцены"] = to_string(stuntScenesCount);
    return details;
}

string ActionFilm::getMainActionType() const { return mainActionType; }
int ActionFilm::getStuntScenesCount() const { return stuntScenesCount; }

// РЕАЛИЗАЦИЯ СЕТТЕРОВ ActionFilm
void ActionFilm::setMainActionType(const string& newType) {
    if (!newType.empty()) mainActionType = newType;
}

void ActionFilm::setStuntScenesCount(int newCount) {
    if (newCount >= 0) stuntScenesCount = newCount;
}