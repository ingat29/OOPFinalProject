#ifndef TESTCONTROLLER_H
#define TESTCONTROLLER_H

#include <QObject>
#include <memory>
#include "../Service/RecipeController.h"

class TestController : public QObject {
	Q_OBJECT
public:
	explicit TestController(QObject* parent = nullptr);

public slots:
	void TestAddAndRemoveRecipe();
	void TestUpdateRecipe();
	void TestUndoRedo();
	void TestFilterRecipes();

private:
	std::unique_ptr<Recipe> CreateSampleRecipe() const;
};

#endif // TESTCONTROLLER_H