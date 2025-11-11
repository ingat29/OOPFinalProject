#include "RecipeController.h"

void RecipeController::AddRecipe(const Recipe& recipe) {
    try {
        auto cmd = std::make_unique<AddRecipeCommand>(*repo, recipe);
        cmd->execute();
        undoStack.push(std::move(cmd));
        while (!redoStack.empty()) redoStack.pop();
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to add recipe: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::RemoveRecipe(const QString& title) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<RemoveRecipeCommand>(*repo, r);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to remove recipe: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::UpdateRecipeName(const QString& title, const QString& newName) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<UpdateRecipeNameCommand>(*repo, r, newName);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to update recipe name: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::UpdateRecipeIngredients(const QString& title, const QVector<ingredient>& newIngredients) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<UpdateRecipeIngredientsCommand>(*repo, r, newIngredients);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to update ingredients: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::UpdateRecipePortions(const QString& title, unsigned int newPortions) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<UpdateRecipePortionsCommand>(*repo, r, newPortions);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to update portions: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::UpdateRecipeTags(const QString& title, const QVector<QString>& newTags) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<UpdateRecipeTagsCommand>(*repo, r, newTags);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to update tags: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::UpdateRecipeInstructions(const QString& title, const QString& newInstructions) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<UpdateRecipeInstructionsCommand>(*repo, r, newInstructions);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to update instructions: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::UpdateRecipeDescription(const QString& title, const QString& newDescription) {
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (r.GetName().toLower() == title.toLower()) {
                auto cmd = std::make_unique<UpdateRecipeDescriptionCommand>(*repo, r, newDescription);
                cmd->execute();
                undoStack.push(std::move(cmd));
                while (!redoStack.empty()) redoStack.pop();
                return;
            }
        }
        throw std::runtime_error("Recipe not found.");
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Failed to update description: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::Undo() {
    try {
        if (undoStack.empty()) return;
        auto cmd = std::move(undoStack.top());
        undoStack.pop();
        cmd->undo();
        redoStack.push(std::move(cmd));
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Undo failed: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::Redo() {
    try {
        if (redoStack.empty()) return;
        auto cmd = std::move(redoStack.top());
        redoStack.pop();
        cmd->execute();
        undoStack.push(std::move(cmd));
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Redo failed: %1").arg(e.what()).toStdString());
    }
}

QVector<Recipe> RecipeController::FilterRecipes(const RecipeFilterStrategy& strategy) const {
    QVector<Recipe> result;
    try {
        for (const auto& r : repo->GetAllRecipes()) {
            if (strategy.matches(r)) {
                result.append(r);
            }
        }
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Filtering failed: %1").arg(e.what()).toStdString());
    }
    return result;
}

void RecipeController::Save() {
    try {
        repo->SaveToFile();
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Save failed: %1").arg(e.what()).toStdString());
    }
}

void RecipeController::Load() {
    try {
        repo->ReadFromFile();
    } catch (const std::exception& e) {
        throw std::runtime_error(QString("Load failed: %1").arg(e.what()).toStdString());
    }
}
