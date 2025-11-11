#ifndef COMMAND_H
#define COMMAND_H
#include "../Repository/RecipeRepository.h"
#pragma once

class Command {
protected:
    Recipe recipe;
    RecipeRepository& repo;
public:
    Command() = default;
    Command(const Recipe& recipe , RecipeRepository& repo): recipe(recipe), repo(repo) {};
    virtual void execute() = 0;  // redo
    virtual void undo() = 0;
    virtual ~Command() = default;
};

class AddRecipeCommand : public Command {
public:
    AddRecipeCommand(RecipeRepository& repo ,const Recipe& recipe) : Command(recipe , repo){};

    void execute()override;
    void undo()override;
};

class RemoveRecipeCommand : public Command {
public:
    RemoveRecipeCommand(RecipeRepository& repo , const Recipe& recipe) : Command(recipe , repo){};

    void execute()override;
    void undo()override;
};

class UpdateRecipeNameCommand : public Command {
private:
    QString newName;
public:
    UpdateRecipeNameCommand(RecipeRepository& repo, const Recipe& recipe, const QString& newName)
        : Command(recipe, repo), newName(newName) {}
    void execute() override;
    void undo() override;
};

class UpdateRecipeIngredientsCommand : public Command {
private:
    QVector<ingredient> newIngredients;
public:
    UpdateRecipeIngredientsCommand(RecipeRepository& repo, const Recipe& recipe, const QVector<ingredient>& newIngredients)
        : Command(recipe, repo), newIngredients(newIngredients) {}
    void execute() override;
    void undo() override;
};

class UpdateRecipePortionsCommand : public Command {
private:
    unsigned int newPortions;
public:
    UpdateRecipePortionsCommand(RecipeRepository& repo, const Recipe& recipe, unsigned int newPortions)
        : Command(recipe, repo), newPortions(newPortions) {}
    void execute() override;
    void undo() override;
};

class UpdateRecipeTagsCommand : public Command {
private:
    QVector<QString> newTags;
public:
    UpdateRecipeTagsCommand(RecipeRepository& repo, const Recipe& recipe, const QVector<QString>& newTags)
        : Command(recipe, repo), newTags(newTags) {}
    void execute() override;
    void undo() override;
};

class UpdateRecipeInstructionsCommand : public Command {
private:
    QString newInstructions;
public:
    UpdateRecipeInstructionsCommand(RecipeRepository& repo, const Recipe& recipe, const QString& newInstructions)
        : Command(recipe, repo), newInstructions(newInstructions) {}
    void execute() override;
    void undo() override;
};

class UpdateRecipeDescriptionCommand : public Command {
private:
    QString newDescription;
public:
    UpdateRecipeDescriptionCommand(RecipeRepository& repo, const Recipe& recipe, const QString& newDescription)
        : Command(recipe, repo), newDescription(newDescription) {}
    void execute() override;
    void undo() override;
};

#endif //COMMAND_H