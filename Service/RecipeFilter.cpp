#include "RecipeFilter.h"

bool TagFilter::matches(const Recipe &recipe) const {
	for (const auto& t : recipe.GetTags()) {
		if (t.toLower() == tag)
			return true;
	}
	return false;
}

bool NameContainsFilter::matches(const Recipe &recipe) const {
	return recipe.GetName().toLower().contains(text);
}

bool IngredientFilter::matches(const Recipe &recipe) const {
	for (const auto& ing : recipe.GetIngredients()) {
		if (ing.first.toLower().contains(ingredientName))
			return true;
	}
	return false;
}

bool PortionLessThanFilter::matches(const Recipe &recipe) const {
	return recipe.GetNumberOfPortions() <= maxPortions;
}