#include <QApplication>
#include <QMessageBox>

#include "UI/MainWindow.h"
#include "Repository/RecipeRepository.h"
#include "Service/RecipeController.h"
#include "Tests/TestController.h"
#include "Tests/TestRepository.h"
#include <iostream>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    TestController testController;
    TestRepository testRepository;

    testController.TestAddAndRemoveRecipe();
    testController.TestFilterRecipes();
    testController.TestUndoRedo();
    testController.TestUpdateRecipe();

    testRepository.TestUpdateRecipe();
    testRepository.TestAddRecipe();
    testRepository.TestRemoveRecipe();
    testRepository.TestSaveAndLoadCsv();
    testRepository.TestSaveAndLoadJson();

    std::cout<<"Tests passed!"<<std::endl;

    QString csvPath = "recipes.csv";
    QString jsonPath = "recipes.json";
    // std::shared_ptr<RecipeRepository> repo = std::make_shared<CSVRepository>(csvPath);
    // OR:
    std::shared_ptr<RecipeRepository> repo = std::make_shared<JSONRepository>(jsonPath);

    auto controller = std::make_shared<RecipeController>(repo);

    MainWindow window(controller);
    window.show();

    return app.exec();
}
