#ifndef RECIPEFILTERSTRATEGY_H
#define RECIPEFILTERSTRATEGY_H
#include "../Repository/RecipeRepository.h"
#pragma once

class RecipeFilterStrategy {
public:
	virtual bool matches(const Recipe& recipe) const = 0;
	virtual ~RecipeFilterStrategy() = default;
};

class TagFilter : public RecipeFilterStrategy {
private:
	QString tag;
public:
	TagFilter(const QString& tag) : tag(tag.toLower()) {}

	bool matches(const Recipe& recipe) const override ;
};

class NameContainsFilter : public RecipeFilterStrategy {
private:
	QString text;
public:
	NameContainsFilter(const QString& text) : text(text.toLower()) {}

	bool matches(const Recipe& recipe) const override ;
};

class IngredientFilter : public RecipeFilterStrategy {
private:
	QString ingredientName;
public:
	IngredientFilter(const QString& ingredientName) : ingredientName(ingredientName.toLower()) {}

	bool matches(const Recipe& recipe) const override ;
};

class PortionLessThanFilter : public RecipeFilterStrategy {
private:
	unsigned int maxPortions;
public:
	PortionLessThanFilter(unsigned int max) : maxPortions(max) {}

	bool matches(const Recipe& recipe) const override ;
};


#endif //RECIPEFILTERSTRATEGY_H
