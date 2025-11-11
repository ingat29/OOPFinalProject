#include <iostream>
#include "MainWindow.h"
#include "../Service/RecipeFilter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

MainWindow::MainWindow(const std::shared_ptr<RecipeController>& controller, QWidget* parent)
    : QMainWindow(parent), controller(std::move(controller)) {

    if (controller == nullptr) {
        std::cerr << "Controller pointer is null" << std::endl;
        std::exit(EXIT_FAILURE);
    }

    auto* central = new QWidget;
    auto* layout = new QVBoxLayout;

    recipeList = new QListWidget;
    layout->addWidget(new QLabel("All Recipes:"));
    layout->addWidget(recipeList);

    auto* form = new QFormLayout;
    nameEdit = new QLineEdit;
    portionsEdit = new QLineEdit;
    tagsEdit = new QLineEdit;
    ingredientsEdit = new QLineEdit;
    descriptionEdit = new QTextEdit;
    instructionsEdit = new QTextEdit;

    form->addRow("Name:", nameEdit);
    form->addRow("Portions:", portionsEdit);
    form->addRow("Tags (e.g. dessert;vegan):", tagsEdit);
    form->addRow("Ingredients \n name:amount(in grams)\n (e.g. flour:100;sugar:50):", ingredientsEdit);
    form->addRow("Description:", descriptionEdit);
    form->addRow("Instructions:", instructionsEdit);
    layout->addLayout(form);

    auto* buttons = new QHBoxLayout;
    addBtn = new QPushButton("Add Recipe");
    removeBtn = new QPushButton("Remove Recipe");
    updateBtn = new QPushButton("Update Selected");
    buttons->addWidget(addBtn);
    buttons->addWidget(removeBtn);
    buttons->addWidget(updateBtn);
    layout->addLayout(buttons);

    auto* filterRow = new QHBoxLayout;
    filterInput = new QLineEdit;
    filterType = new QComboBox;
    filterType->addItems({"Name", "Tag", "Ingredient", "Portions <"});
    filterBtn = new QPushButton("Filter");
    clearFilterBtn = new QPushButton("Clear Filter");
    filterRow->addWidget(new QLabel("Filter by:"));
    filterRow->addWidget(clearFilterBtn);
    filterRow->addWidget(filterInput);
    filterRow->addWidget(filterType);
    filterRow->addWidget(filterBtn);
    layout->addLayout(filterRow);

    auto* undoShortcut = new QShortcut(QKeySequence("Ctrl+Z"), this);
    auto* redoShortcut = new QShortcut(QKeySequence("Ctrl+Y"), this);

    connect(recipeList, &QListWidget::itemSelectionChanged, this, &MainWindow::OnRecipeSelected);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::OnAddRecipe);
    connect(updateBtn, &QPushButton::clicked, this, &MainWindow::OnUpdateRecipe);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::OnRemoveRecipe);
    connect(filterBtn, &QPushButton::clicked, this, &MainWindow::OnFilter);
    connect(clearFilterBtn, &QPushButton::clicked, this, &MainWindow::OnClearFilter);

    connect(undoShortcut, &QShortcut::activated, this, &MainWindow::OnUndo);
    connect(redoShortcut, &QShortcut::activated, this, &MainWindow::OnRedo);

    central->setLayout(layout);
    setCentralWidget(central);
    setWindowTitle("Recipe Manager");
    resize(800, 700);

    controller->Load();
    PopulateRecipeList(controller->GetAllRecipes());
}

void MainWindow::PopulateRecipeList(const QVector<Recipe>& recipes) {
    recipeList->clear();
    for (const auto& r : recipes) {
        QString display = QString("%1 | %2 | ").arg(r.GetName(), r.GetTags().join(";"));
        QStringList ingNames;
        for (const auto& ing : r.GetIngredients())
            ingNames.append(ing.first);
        display += ingNames.join(", ");
        recipeList->addItem(display);
    }
}

void MainWindow::ClearForm() {
    nameEdit->clear();
    portionsEdit->clear();
    tagsEdit->clear();
    ingredientsEdit->clear();
    descriptionEdit->clear();
    instructionsEdit->clear();
}

Recipe MainWindow::ReadRecipeFromForm() {
    QString name = nameEdit->text();
    QVector<QString> tags = tagsEdit->text().split(";", Qt::SkipEmptyParts);
    unsigned int portions = portionsEdit->text().toUInt();
    QVector<ingredient> ingredients;
    for (const auto& entry : ingredientsEdit->text().split(";", Qt::SkipEmptyParts)) {
        auto parts = entry.split(":");
        if (parts.size() == 2)
            ingredients.append(qMakePair(parts[0], parts[1].toUInt()));
    }
    return Recipe(name, ingredients, portions, tags, instructionsEdit->toPlainText(), descriptionEdit->toPlainText());
}

void MainWindow::OnRecipeSelected() {
    auto items = recipeList->selectedItems();
    if (items.isEmpty()) {
        ClearForm();
        return;
    }

    QString name = items[0]->text().split("|")[0].trimmed();
    for (const auto& r : controller->GetAllRecipes()) {
        if (r.GetName() == name) {
            nameEdit->setText(r.GetName());
            portionsEdit->setText(QString::number(r.GetNumberOfPortions()));
            tagsEdit->setText(r.GetTags().join(";"));
            QStringList ingList;
            for (const auto& ing : r.GetIngredients())
                ingList.append(QString("%1:%2").arg(ing.first).arg(ing.second));
            ingredientsEdit->setText(ingList.join(";"));
            descriptionEdit->setText(r.GetDescription());
            instructionsEdit->setText(r.GetInstructions());
            break;
        }
    }
}

void MainWindow::OnAddRecipe() {
    try {
        if (nameEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Validation Error", "Name cannot be empty.");
            return;
        }

        if (portionsEdit->text().trimmed().isEmpty() || portionsEdit->text().toUInt() == 0) {
            QMessageBox::warning(this, "Validation Error", "Portions must be a number greater than 0.");
            return;
        }

        Recipe r = ReadRecipeFromForm();
        controller->AddRecipe(r);
        PopulateRecipeList(controller->GetAllRecipes());
        ClearForm();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Error Adding Recipe", e.what());
    }
}

void MainWindow::OnUpdateRecipe() {
    try {
        if (nameEdit->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Validation Error", "Name cannot be empty.");
            return;
        }

        if (portionsEdit->text().trimmed().isEmpty() || portionsEdit->text().toUInt() == 0) {
            QMessageBox::warning(this, "Validation Error", "Portions must be a number greater than 0.");
            return;
        }

        auto items = recipeList->selectedItems();
        if (items.isEmpty()) return;
        QString originalName = items[0]->text().split("|")[0].trimmed();
        Recipe newRecipe = ReadRecipeFromForm();
        controller->UpdateRecipeName(originalName, newRecipe.GetName());
        controller->UpdateRecipeIngredients(newRecipe.GetName(), newRecipe.GetIngredients());
        controller->UpdateRecipePortions(newRecipe.GetName(), newRecipe.GetNumberOfPortions());
        controller->UpdateRecipeTags(newRecipe.GetName(), newRecipe.GetTags());
        controller->UpdateRecipeInstructions(newRecipe.GetName(), newRecipe.GetInstructions());
        controller->UpdateRecipeDescription(newRecipe.GetName(), newRecipe.GetDescription());
        PopulateRecipeList(controller->GetAllRecipes());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Error Updating Recipe", e.what());
    }
}

void MainWindow::OnRemoveRecipe() {
    try {
        auto items = recipeList->selectedItems();
        if (items.isEmpty()) return;
        QString name = items[0]->text().split("|")[0].trimmed();
        controller->RemoveRecipe(name);
        PopulateRecipeList(controller->GetAllRecipes());
        ClearForm();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Error Removing Recipe", e.what());
    }
}

void MainWindow::OnUndo() {
    try {
        controller->Undo();
        PopulateRecipeList(controller->GetAllRecipes());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Undo Error", e.what());
    }
}

void MainWindow::OnRedo() {
    try {
        controller->Redo();
        PopulateRecipeList(controller->GetAllRecipes());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Redo Error", e.what());
    }
}

void MainWindow::OnFilter() {
    try {
        QString value = filterInput->text();
        std::unique_ptr<RecipeFilterStrategy> strategy;

        if (filterType->currentText() == "Name")
            strategy = std::make_unique<NameContainsFilter>(value);
        else if (filterType->currentText() == "Tag")
            strategy = std::make_unique<TagFilter>(value);
        else if (filterType->currentText() == "Ingredient")
            strategy = std::make_unique<IngredientFilter>(value);
        else if (filterType->currentText() == "Portions <")
            strategy = std::make_unique<PortionLessThanFilter>(value.toUInt());

        auto results = controller->FilterRecipes(*strategy);
        PopulateRecipeList(results);
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Filter Error", e.what());
    }
}

void MainWindow::OnClearFilter() {
    filterInput->clear();
    filterType->setCurrentIndex(0);
    PopulateRecipeList(controller->GetAllRecipes());
}

void MainWindow::closeEvent(QCloseEvent* event) {
    try {
        controller->Save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Save Error", e.what());
    }
    event->accept();
}