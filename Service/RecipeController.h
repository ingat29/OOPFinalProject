#ifndef RECIPECONTROLLER_H
#define RECIPECONTROLLER_H

#include "../Repository/RecipeRepository.h"
#include "Command.h"
#include "RecipeFilter.h"
#include <stack>
#include <memory>

class RecipeController {
private:
	std::shared_ptr<RecipeRepository> repo;

	std::stack<std::unique_ptr<Command>> undoStack;
	std::stack<std::unique_ptr<Command>> redoStack;

public:
	RecipeController(std::shared_ptr<RecipeRepository> repo) : repo(std::move(repo)) {}

	void AddRecipe(const Recipe& recipe);
	void RemoveRecipe(const QString& title);

	void UpdateRecipeName(const QString& title, const QString& newName);
	void UpdateRecipeIngredients(const QString& title, const QVector<ingredient>& newIngredients);
	void UpdateRecipePortions(const QString& title, unsigned int newPortions);
	void UpdateRecipeTags(const QString& title, const QVector<QString>& newTags);
	void UpdateRecipeInstructions(const QString& title, const QString& newInstructions);
	void UpdateRecipeDescription(const QString& title, const QString& newDescription);

	void Undo();
	void Redo();

	QVector<Recipe> FilterRecipes(const RecipeFilterStrategy& strategy) const;
	QVector<Recipe> GetAllRecipes() const { return repo->GetAllRecipes(); }

	//File saving
	void Save();
	void Load();
};

#endif // RECIPECONTROLLER_H
