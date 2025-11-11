#include "Command.h"

void AddRecipeCommand::execute(){
    repo.AddRecipe(recipe);
}

void AddRecipeCommand::undo(){
    repo.RemoveRecipe(recipe.GetName());  // assuming name is unique
}

void RemoveRecipeCommand::execute() {
    repo.RemoveRecipe(recipe.GetName());
}

void RemoveRecipeCommand::undo() {
    repo.AddRecipe(recipe);
}

void UpdateRecipeNameCommand::execute() {
    repo.UpdateRecipeName(recipe.GetName(), newName);
}

void UpdateRecipeNameCommand::undo() {
    repo.UpdateRecipeName(newName, recipe.GetName());
}

void UpdateRecipeIngredientsCommand::execute() {
    repo.UpdateRecipeIngredients(recipe.GetName(), newIngredients);
}

void UpdateRecipeIngredientsCommand::undo() {
    repo.UpdateRecipeIngredients(recipe.GetName(), recipe.GetIngredients());
}

void UpdateRecipePortionsCommand::execute() {
    repo.UpdateRecipePortions(recipe.GetName(), newPortions);
}

void UpdateRecipePortionsCommand::undo() {
    repo.UpdateRecipePortions(recipe.GetName(), recipe.GetNumberOfPortions());
}

void UpdateRecipeTagsCommand::execute() {
    repo.UpdateRecipeTags(recipe.GetName(), newTags);
}

void UpdateRecipeTagsCommand::undo() {
    repo.UpdateRecipeTags(recipe.GetName(), recipe.GetTags());
}

void UpdateRecipeInstructionsCommand::execute() {
    repo.UpdateRecipeInstructions(recipe.GetName(), newInstructions);
}

void UpdateRecipeInstructionsCommand::undo() {
    repo.UpdateRecipeInstructions(recipe.GetName(), recipe.GetInstructions());
}

void UpdateRecipeDescriptionCommand::execute() {
    repo.UpdateRecipeDescription(recipe.GetName(), newDescription);
}

void UpdateRecipeDescriptionCommand::undo() {
    repo.UpdateRecipeDescription(recipe.GetName(), recipe.GetDescription());
}