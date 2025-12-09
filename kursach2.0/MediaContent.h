#pragma once

#include <iostream>
#include <string>
#include <map>
#include <sstream>
#include <iomanip>
#include <memory>
#include <algorithm>
#include <cctype>

using namespace std;

// ==================== ”ровень 1: Ѕазовый класс ====================
class MediaContent {
protected:
    string title;
    int year;
    string director;
    int duration; // в минутах
    double rating;

public:
    MediaContent(const string& title, int year, const string& director,
        int duration, double rating = 0.0);
    virtual ~MediaContent();

    virtual void displayInfo() const;
    virtual string getType() const;
    virtual map<string, string> getDetails() const;

    // √еттеры
    string getTitle() const;
    int getYear() const;
    string getDirector() const;
    int getDuration() const;
    double getRating() const;
    string getFormattedDuration() const;

    // —≈““≈–џ (ƒќЅј¬Ћя≈ћ)
    void setTitle(const string& newTitle);
    void setYear(int newYear);
    void setDirector(const string& newDirector);
    void setDuration(int newDuration);
    void setRating(double newRating);

    // ƒл€ вывода в поток
    friend ostream& operator<<(ostream& os, const MediaContent& content);
};

// ==================== ”ровень 2: ѕромежуточный класс ====================
class Film : public MediaContent {
protected:
    string country;
    string language;

public:
    Film(const string& title, int year, const string& director,
        int duration, const string& country, const string& language,
        double rating = 0.0);
    virtual ~Film();

    void displayInfo() const override;
    string getType() const override;
    map<string, string> getDetails() const override;

    // √еттеры
    string getCountry() const;
    string getLanguage() const;

    // —≈““≈–џ (ƒќЅј¬Ћя≈ћ)
    void setCountry(const string& newCountry);
    void setLanguage(const string& newLanguage);

    // ƒл€ вывода в поток
    friend ostream& operator<<(ostream& os, const Film& film);
};

// ==================== ”ровень 3:  онкретные жанры фильмов ====================

//  ласс дл€ драмы
class DramaFilm : public Film {
private:
    string mainTheme;
    bool isBasedOnBook;

public:
    DramaFilm(const string& title, int year, const string& director,
        int duration, const string& country, const string& language,
        const string& mainTheme, bool isBasedOnBook, double rating = 0.0);

    void displayInfo() const override;
    string getType() const override;
    map<string, string> getDetails() const override;

    // √еттеры
    string getMainTheme() const;
    bool getIsBasedOnBook() const;

    // —≈““≈–џ (ƒќЅј¬Ћя≈ћ)
    void setMainTheme(const string& newTheme);
    void setIsBasedOnBook(bool newValue);
};

//  ласс дл€ комедии
class ComedyFilm : public Film {
private:
    string comedyStyle;
    bool hasRomanticPlot;

public:
    ComedyFilm(const string& title, int year, const string& director,
        int duration, const string& country, const string& language,
        const string& comedyStyle, bool hasRomanticPlot, double rating = 0.0);

    void displayInfo() const override;
    string getType() const override;
    map<string, string> getDetails() const override;

    // √еттеры
    string getComedyStyle() const;
    bool getHasRomanticPlot() const;

    // —≈““≈–џ (ƒќЅј¬Ћя≈ћ)
    void setComedyStyle(const string& newStyle);
    void setHasRomanticPlot(bool newValue);
};

//  ласс дл€ научной фантастики
class SciFiFilm : public Film {
private:
    string technologyTheme;
    int futuristicYear;

public:
    SciFiFilm(const string& title, int year, const string& director,
        int duration, const string& country, const string& language,
        const string& technologyTheme, int futuristicYear, double rating = 0.0);

    void displayInfo() const override;
    string getType() const override;
    map<string, string> getDetails() const override;

    // √еттеры
    string getTechnologyTheme() const;
    int getFuturisticYear() const;

    // —≈““≈–џ (ƒќЅј¬Ћя≈ћ)
    void setTechnologyTheme(const string& newTheme);
    void setFuturisticYear(int newYear);
};

//  ласс дл€ боевика
class ActionFilm : public Film {
private:
    string mainActionType;
    int stuntScenesCount;

public:
    ActionFilm(const string& title, int year, const string& director,
        int duration, const string& country, const string& language,
        const string& mainActionType, int stuntScenesCount, double rating = 0.0);

    void displayInfo() const override;
    string getType() const override;
    map<string, string> getDetails() const override;

    // √еттеры
    string getMainActionType() const;
    int getStuntScenesCount() const;

    // —≈““≈–џ (ƒќЅј¬Ћя≈ћ)
    void setMainActionType(const string& newType);
    void setStuntScenesCount(int newCount);
};