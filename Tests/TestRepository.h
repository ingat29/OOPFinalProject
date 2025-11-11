#ifndef TESTREPOSITORY_H
#define TESTREPOSITORY_H

#include <QObject>
#include <QtTest/QtTest>
#include <QTemporaryFile>
#include "../Repository/RecipeRepository.h"

class TestRepository : public QObject {
	Q_OBJECT
public:
	explicit TestRepository(QObject* parent = nullptr);

public slots:
	void TestAddRecipe();
	void TestRemoveRecipe();
	void TestUpdateRecipe();
	void TestSaveAndLoadCsv();
	void TestSaveAndLoadJson();

private:
	Recipe CreateSampleRecipe() const;
	void VerifyRepositoriesEqual(const RecipeRepository& repo1, const RecipeRepository& repo2) const;
};

#endif // TESTREPOSITORY_H