#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QComboBox>
#include <QShortcut>
#include <QCloseEvent>
#include <QLabel>
#include "../Service/RecipeController.h"

class MainWindow : public QMainWindow {
	Q_OBJECT

public:
	explicit MainWindow(const std::shared_ptr<RecipeController>& controller, QWidget* parent = nullptr);
	~MainWindow() = default;

private slots:
	void OnRecipeSelected();
	void OnAddRecipe();
	void OnUpdateRecipe();
	void OnRemoveRecipe();
	void OnUndo();
	void OnRedo();
	void OnFilter();
	void OnClearFilter();

private:
	void PopulateRecipeList(const QVector<Recipe>& recipes);
	void ClearForm();
	Recipe ReadRecipeFromForm();
	void closeEvent(QCloseEvent* event) override;

	std::shared_ptr<RecipeController> controller;

	QListWidget* recipeList;
	QLineEdit* nameEdit;
	QLineEdit* portionsEdit;
	QLineEdit* tagsEdit;
	QLineEdit* ingredientsEdit;
	QTextEdit* descriptionEdit;
	QTextEdit* instructionsEdit;
	QPushButton* addBtn;
	QPushButton* removeBtn;
	QPushButton* updateBtn;
	QPushButton* filterBtn;
	QPushButton* clearFilterBtn;
	QLineEdit* filterInput;
	QComboBox* filterType;
};

#endif // MAINWINDOW_H