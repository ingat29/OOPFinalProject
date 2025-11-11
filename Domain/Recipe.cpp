#include "Recipe.h"

Recipe::Recipe(const Recipe &recipe) {
	this->name = recipe.name;
	this->description = recipe.description;
	this->instructions = recipe.instructions;
	this->numberOfPortions = recipe.numberOfPortions;
	this->ingredients = recipe.ingredients;
	this->tags = recipe.tags;
}
