#include "TestController.h"
#include <QtTest/QtTest>
#include <memory>
#include "../Service/RecipeFilter.h"

TestController::TestController(QObject* parent) : QObject(parent) {}

std::unique_ptr<Recipe> TestController::CreateSampleRecipe() const {
    QVector<ingredient> ingredients = { qMakePair(QString("Flour"), 100), qMakePair(QString("Sugar"), 50) };
    QVector<QString> tags = { "Dessert", "Vegetarian" };
    return std::make_unique<Recipe>("Test Recipe", ingredients, 4, tags, "Mix ingredients", "A sample recipe");
}

void TestController::TestAddAndRemoveRecipe() {
    auto repo = std::make_shared<JSONRepository>();
    RecipeController controller(repo);
    auto recipe = CreateSampleRecipe();
    
    // Add recipe
    controller.AddRecipe(*recipe);
    QCOMPARE(controller.GetAllRecipes().size(), 1);
    
    // Remove recipe
    controller.RemoveRecipe(recipe->GetName());
    QCOMPARE(controller.GetAllRecipes().size(), 0);
}

void TestController::TestUpdateRecipe() {
    auto repo = std::make_shared<JSONRepository>();
    RecipeController controller(repo);
    auto recipe = CreateSampleRecipe();
    
    controller.AddRecipe(*recipe);
    
    // Update name
    controller.UpdateRecipeName(recipe->GetName(), "Updated Recipe");
    QCOMPARE(controller.GetAllRecipes()[0].GetName(), QString("Updated Recipe"));
    
    // Update portions
    controller.UpdateRecipePortions("Updated Recipe", 6);
    QCOMPARE(controller.GetAllRecipes()[0].GetNumberOfPortions(), 6u);
}

void TestController::TestUndoRedo() {
    auto repo = std::make_shared<JSONRepository>();
    RecipeController controller(repo);
    auto recipe = CreateSampleRecipe();
    
    // Add recipe
    controller.AddRecipe(*recipe);
    QCOMPARE(controller.GetAllRecipes().size(), 1);
    
    // Undo add
    controller.Undo();
    QCOMPARE(controller.GetAllRecipes().size(), 0);
    
    // Redo add
    controller.Redo();
    QCOMPARE(controller.GetAllRecipes().size(), 1);
    
    // Remove recipe
    controller.RemoveRecipe(recipe->GetName());
    QCOMPARE(controller.GetAllRecipes().size(), 0);
    
    // Undo remove
    controller.Undo();
    QCOMPARE(controller.GetAllRecipes().size(), 1);
    
    // Redo remove
    controller.Redo();
    QCOMPARE(controller.GetAllRecipes().size(), 0);
}

void TestController::TestFilterRecipes() {
    auto repo = std::make_shared<JSONRepository>();
    RecipeController controller(repo);
    
    // Add sample recipes
    controller.AddRecipe(Recipe("Chocolate Cake", {}, 8, {"Dessert"}, "", ""));
    controller.AddRecipe(Recipe("Vegetable Soup", {}, 4, {"Main", "Vegetarian"}, "", ""));
    controller.AddRecipe(Recipe("Fruit Salad", {}, 2, {"Dessert", "Healthy"}, "", ""));
    
    // Test tag filter
    TagFilter dessertFilter("Dessert");
    auto dessertRecipes = controller.FilterRecipes(dessertFilter);
    QCOMPARE(dessertRecipes.size(), 2);
    
    // Test name filter
    NameContainsFilter nameFilter("soup");
    auto soupRecipes = controller.FilterRecipes(nameFilter);
    QCOMPARE(soupRecipes.size(), 1);
    QCOMPARE(soupRecipes[0].GetName(), QString("Vegetable Soup"));
    
    // Test portion filter
    PortionLessThanFilter portionFilter(4);
    auto portionRecipes = controller.FilterRecipes(portionFilter);
    QCOMPARE(portionRecipes.size(), 2); // Fruit Salad (2) and Vegetable Soup (4) match
}