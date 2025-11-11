#ifndef RECIPEREPOSITORY_H
#define RECIPEREPOSITORY_H
#include "../Domain/Recipe.h"
#include <QFile>
#include <QJsonObject>
#include <QJsonArray>
#pragma once

class RecipeRepository {
protected:
	QVector<Recipe> recipes;
public:
	virtual void AddRecipe(const Recipe& r) = 0;
	virtual void RemoveRecipe(const QString& title) = 0;
	virtual void UpdateRecipeName(const QString& title , QString name) = 0;
	virtual void UpdateRecipeIngredients(const QString& title ,QVector<ingredient>ingredients ) = 0;
	virtual void UpdateRecipePortions(const QString& title , unsigned int numberOfPortions) = 0;
	virtual void UpdateRecipeTags(const QString& title,QVector<QString>tags) = 0;
	virtual void UpdateRecipeInstructions(const QString& title,QString instructions) = 0;
	virtual void UpdateRecipeDescription(const QString& title,QString description) = 0;
	virtual QVector<Recipe> GetAllRecipes()const = 0;
	virtual void SaveToFile() = 0;
	virtual void ReadFromFile() = 0;
	virtual ~RecipeRepository() = default;
};

class CSVRepository : public RecipeRepository {
private:
	QString fileName;
public:
	CSVRepository() = default;
	CSVRepository(QString& fileName){this->fileName = fileName;}
	void AddRecipe(const Recipe& r) override;
	void RemoveRecipe(const QString& title) override;
	void UpdateRecipeName(const QString& title , QString name) override;
	void UpdateRecipeIngredients(const QString& title ,QVector<ingredient>ingredients ) override;
	void UpdateRecipePortions(const QString& title , unsigned int numberOfPortions) override;
	void UpdateRecipeTags(const QString& title,QVector<QString>tags) override;
	void UpdateRecipeInstructions(const QString& title,QString instructions) override;
	void UpdateRecipeDescription(const QString& title,QString description) override;
	void SaveToFile() override;
	void ReadFromFile() override;
	QVector<Recipe> GetAllRecipes() const override;
};

class JSONRepository : public RecipeRepository {
private:
	QString fileName;
public:
	JSONRepository()=default;
	JSONRepository(QString& fileName){this->fileName = fileName;}
	void AddRecipe(const Recipe& r) override;
	void RemoveRecipe(const QString& title) override;
	void UpdateRecipeName(const QString& title , QString name) override;
	void UpdateRecipeIngredients(const QString& title ,QVector<ingredient>ingredients ) override;
	void UpdateRecipePortions(const QString& title , unsigned int numberOfPortions) override;
	void UpdateRecipeTags(const QString& title,QVector<QString>tags) override;
	void UpdateRecipeInstructions(const QString& title,QString instructions) override;
	void UpdateRecipeDescription(const QString& title,QString description) override;
	void SaveToFile() override;
	void ReadFromFile() override;
	QVector<Recipe> GetAllRecipes() const override;
};

#endif //RECIPEREPOSITORY_H
