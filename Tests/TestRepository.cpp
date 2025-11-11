#include "../Tests/TestRepository.h"
#include <QDebug>

TestRepository::TestRepository(QObject* parent) : QObject(parent) {}

Recipe TestRepository::CreateSampleRecipe() const {
    QVector<ingredient> ingredients = { qMakePair(QString("Flour"), 100), qMakePair(QString("Sugar"), 50) };
    QVector<QString> tags = { "Dessert", "Vegetarian" };
    return Recipe("Test Recipe", ingredients, 4, tags, "Mix ingredients", "A sample recipe");
}

void TestRepository::VerifyRepositoriesEqual(const RecipeRepository& repo1, const RecipeRepository& repo2) const {
    QVector<Recipe> recipes1 = repo1.GetAllRecipes();
    QVector<Recipe> recipes2 = repo2.GetAllRecipes();
    
    QCOMPARE(recipes1.size(), recipes2.size());
    for (int i = 0; i < recipes1.size(); i++) {
        const Recipe& r1 = recipes1[i];
        const Recipe& r2 = recipes2[i];
        
        QCOMPARE(r1.GetName(), r2.GetName());
        QCOMPARE(r1.GetDescription(), r2.GetDescription());
        QCOMPARE(r1.GetInstructions(), r2.GetInstructions());
        QCOMPARE(r1.GetNumberOfPortions(), r2.GetNumberOfPortions());
        QCOMPARE(r1.GetTags(), r2.GetTags());
        QCOMPARE(r1.GetIngredients(), r2.GetIngredients());
    }
}

void TestRepository::TestAddRecipe() {
    Recipe sample = CreateSampleRecipe();
    
    // Test CSV repository
    {
        QTemporaryFile csvFile;
        csvFile.open();
        QString csvLocation = csvFile.fileName();
        CSVRepository csvRepo(csvLocation);
        csvRepo.AddRecipe(sample);
        
        QVector<Recipe> recipes = csvRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 1);
        QCOMPARE(recipes[0].GetName(), sample.GetName());
    }
    
    // Test JSON repository
    {
        QTemporaryFile jsonFile;
        jsonFile.open();
        QString jsonLocation = jsonFile.fileName();
        JSONRepository jsonRepo(jsonLocation);
        jsonRepo.AddRecipe(sample);
        
        QVector<Recipe> recipes = jsonRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 1);
        QCOMPARE(recipes[0].GetName(), sample.GetName());
    }
}

void TestRepository::TestRemoveRecipe() {
    Recipe sample = CreateSampleRecipe();
    
    // Test CSV repository
    {
        QTemporaryFile csvFile;
        csvFile.open();
        QString csvLocation = csvFile.fileName();
        CSVRepository csvRepo(csvLocation);
        csvRepo.AddRecipe(sample);
        csvRepo.RemoveRecipe(sample.GetName());
        
        QVector<Recipe> recipes = csvRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 0);
    }
    
    // Test JSON repository
    {
        QTemporaryFile jsonFile;
        jsonFile.open();
        QString jsonLocation = jsonFile.fileName();
        JSONRepository jsonRepo(jsonLocation);
        jsonRepo.AddRecipe(sample);
        jsonRepo.RemoveRecipe(sample.GetName());
        
        QVector<Recipe> recipes = jsonRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 0);
    }
}

void TestRepository::TestUpdateRecipe() {
    Recipe sample = CreateSampleRecipe();
    
    // Test CSV repository
    {
        QTemporaryFile csvFile;
        csvFile.open();
        QString csvLocation = csvFile.fileName();
        CSVRepository csvRepo(csvLocation);
        csvRepo.AddRecipe(sample);
        
        // Update name
        csvRepo.UpdateRecipeName(sample.GetName(), "Updated Recipe");
        
        // Update portions
        csvRepo.UpdateRecipePortions("Updated Recipe", 6);
        
        QVector<Recipe> recipes = csvRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 1);
        QCOMPARE(recipes[0].GetName(), QString("Updated Recipe"));
        QCOMPARE(recipes[0].GetNumberOfPortions(), 6u);
    }
    
    // Test JSON repository
    {
        QTemporaryFile jsonFile;
        jsonFile.open();
        QString jsonLocation = jsonFile.fileName();
        JSONRepository jsonRepo(jsonLocation);
        jsonRepo.AddRecipe(sample);
        
        // Update name
        jsonRepo.UpdateRecipeName(sample.GetName(), "Updated Recipe");
        
        // Update portions
        jsonRepo.UpdateRecipePortions("Updated Recipe", 6);
        
        QVector<Recipe> recipes = jsonRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 1);
        QCOMPARE(recipes[0].GetName(), QString("Updated Recipe"));
        QCOMPARE(recipes[0].GetNumberOfPortions(), 6u);
    }
}

void TestRepository::TestSaveAndLoadCsv() {
    Recipe sample = CreateSampleRecipe();
    
    QTemporaryFile csvFile;
    csvFile.open();
    QString fileName = csvFile.fileName();
    csvFile.close();
    
    {
        CSVRepository csvRepo(fileName);
        csvRepo.AddRecipe(sample);
        csvRepo.AddRecipe(Recipe("Second Recipe",{},0,{},"",""));
        csvRepo.SaveToFile();
    }
    
    {
        CSVRepository csvRepo(fileName);
        csvRepo.ReadFromFile();
        
        QVector<Recipe> recipes = csvRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 2);
        QCOMPARE(recipes[0].GetName(), sample.GetName());
        QCOMPARE(recipes[1].GetName(), QString("Second Recipe"));
    }
}

void TestRepository::TestSaveAndLoadJson() {
    Recipe sample = CreateSampleRecipe();
    
    QTemporaryFile jsonFile;
    jsonFile.open();
    QString fileName = jsonFile.fileName();
    jsonFile.close();
    
    {
        JSONRepository jsonRepo(fileName);
        jsonRepo.AddRecipe(sample);
        jsonRepo.AddRecipe(Recipe("Second Recipe",{},0,{},"",""));
        jsonRepo.SaveToFile();
    }
    
    {
        JSONRepository jsonRepo(fileName);
        jsonRepo.ReadFromFile();
        
        QVector<Recipe> recipes = jsonRepo.GetAllRecipes();
        QCOMPARE(recipes.size(), 2);
        QCOMPARE(recipes[0].GetName(), sample.GetName());
        QCOMPARE(recipes[1].GetName(), QString("Second Recipe"));
    }
}