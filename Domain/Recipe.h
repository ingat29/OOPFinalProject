#ifndef RECIPE_H
#define RECIPE_H

#include <QString>
#include <QVector>
#include <QPair>
#include <QWidget>
#pragma once

typedef QPair<QString, unsigned int> ingredient;

class Recipe{
private:
	QString name;
	QVector<ingredient> ingredients;
	unsigned int numberOfPortions;
	QVector<QString> tags;
	QString instructions;
	QString description;

public:
	Recipe() = default;
	Recipe(const QString &name, const QVector<ingredient> &ingredients, unsigned int numberOfPortions,
		   const QVector<QString> &tags, const QString &instructions, const QString &description) {
		this->name = name;
		this->ingredients = ingredients;
		this->numberOfPortions = numberOfPortions;
		this->tags = tags;
		this->instructions = instructions;
		this->description = description;
	};
	Recipe(const Recipe& recipe);
	QJsonObject ToJson();
	static Recipe FromJson(const QJsonObject& json);

	// Getters
	QString GetName() const { return name; }
	QVector<ingredient> GetIngredients() const { return ingredients; }
	unsigned int GetNumberOfPortions() const { return numberOfPortions; }
	QVector<QString> GetTags() const { return tags; }
	QString GetInstructions() const { return instructions; }
	QString GetDescription() const { return description; }

	// Setters
	void SetName(const QString &name) { this->name = name; }
	void SetIngredients(const QVector<ingredient> &ingredients) { this->ingredients = ingredients; }
	void SetNumberOfPortions(unsigned int numberOfPortions) { this->numberOfPortions = numberOfPortions; }
	void SetTags(const QVector<QString> &tags) { this->tags = tags; }
	void SetInstructions(const QString &instructions) { this->instructions = instructions; }
	void SetDescription(const QString &description) { this->description = description; }
};

#endif // RECIPE_H