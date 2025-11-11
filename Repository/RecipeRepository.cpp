#include "RecipeRepository.h"
#include <stdexcept>

// Shared helper for both repositories
int findRecipeIndexByName(const QVector<Recipe>& recipes, const QString& title) {
    for (int i = 0; i < recipes.size(); ++i) {
        if (recipes[i].GetName().toLower() == title.toLower())
            return i;
    }
    throw std::runtime_error("Recipe with the given name was not found.");
}

// -------------------- CSVRepository --------------------

void CSVRepository::AddRecipe(const Recipe& r) {
    for (const Recipe& recipe : recipes) {
        if (recipe.GetName().toLower() == r.GetName().toLower())
            throw std::runtime_error("A recipe with the same name already exists.");
    }
    recipes.append(r);
}

void CSVRepository::RemoveRecipe(const QString& title) {
    int index = findRecipeIndexByName(recipes, title);
    recipes.removeAt(index);
}

void CSVRepository::UpdateRecipeName(const QString& title, QString name) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetName(name);
}

void CSVRepository::UpdateRecipeIngredients(const QString& title, QVector<ingredient> ingredients) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetIngredients(ingredients);
}

void CSVRepository::UpdateRecipePortions(const QString& title, unsigned int numberOfPortions) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetNumberOfPortions(numberOfPortions);
}

void CSVRepository::UpdateRecipeTags(const QString& title, QVector<QString> tags) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetTags(tags);
}

void CSVRepository::UpdateRecipeInstructions(const QString& title, QString instructions) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetInstructions(instructions);
}

void CSVRepository::UpdateRecipeDescription(const QString& title, QString description) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetDescription(description);
}

QVector<Recipe> CSVRepository::GetAllRecipes() const {
    return recipes;
}

void CSVRepository::SaveToFile() {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw std::runtime_error("Cannot open file for writing.");
    }

    QTextStream out(&file);

    for (const Recipe& r : recipes) {
        // Write name
        out << r.GetName() << ",";

        // Write tags
        const QVector<QString>& tags = r.GetTags();
        for (int i = 0; i < tags.size(); ++i) {
            out << tags[i];
            if (i < tags.size() - 1)
                out << ";";
        }
        out << ",";

        // Write number of portions
        out << r.GetNumberOfPortions() << ",";

        // Write ingredients as name:amount;name:amount
        const QVector<ingredient>& ingredients = r.GetIngredients();
        for (int i = 0; i < ingredients.size(); ++i) {
            out << ingredients[i].first << ":" << ingredients[i].second;
            if (i < ingredients.size() - 1)
                out << ";";
        }
        out << ",";

        // Write description
        QString description = r.GetDescription();
        description.replace("\n", "\\n");//Replacing newline character with an actual \n
        out << "\"" << description << "\"" << ",";//Putting " before and after the description so we safely wrap text

        // Write instructions
        QString instructions = r.GetInstructions();
        instructions.replace("\n", "\\n");
        out << "\"" << instructions << "\"";

        out << "\n";
    }

    file.close();
}

void CSVRepository::ReadFromFile() {
    recipes.clear();
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error("Cannot open file for reading.");
    }

    QTextStream in(&file);

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts;
        bool insideQuotes = false;
        QString current;

        for (QChar ch : line) {
            if (ch == '"') {
                insideQuotes = !insideQuotes;
                continue;
            }
            if (ch == ',' && !insideQuotes) {
                parts.append(current);
                current.clear();
            } else {
                current += ch;
            }
        }
        parts.append(current);  // last field

        if (parts.size() != 6)
            throw std::runtime_error("Invalid CSV format.");

        QString name = parts[0];

        // Tags
        QVector<QString> tags;
        for (const QString& tag : parts[1].split(";", Qt::SkipEmptyParts))
            tags.append(tag.trimmed());

        // Portions
        unsigned int portions = parts[2].toUInt();

        // Ingredients
        QVector<ingredient> ingredients;
        for (const QString& ingr : parts[3].split(";", Qt::SkipEmptyParts)) {
            QStringList kv = ingr.split(":");
            if (kv.size() != 2) continue;
            ingredients.append(qMakePair(kv[0], kv[1].toUInt()));
        }

        QString description = parts[4].replace("\\n", "\n");
        QString instructions = parts[5].replace("\\n", "\n");

        recipes.append(Recipe(name, ingredients, portions, tags, instructions, description));
    }

    file.close();
}

// -------------------- JSONRepository --------------------

void JSONRepository::AddRecipe(const Recipe& r) {
    for (const Recipe& recipe : recipes) {
        if (recipe.GetName().toLower() == r.GetName().toLower())
            throw std::runtime_error("A recipe with the same name already exists.");
    }
    recipes.append(r);
}

void JSONRepository::RemoveRecipe(const QString& title) {
    int index = findRecipeIndexByName(recipes, title);
    recipes.removeAt(index);
}

void JSONRepository::UpdateRecipeName(const QString& title, QString name) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetName(name);
}

void JSONRepository::UpdateRecipeIngredients(const QString& title, QVector<ingredient> ingredients) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetIngredients(ingredients);
}

void JSONRepository::UpdateRecipePortions(const QString& title, unsigned int numberOfPortions) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetNumberOfPortions(numberOfPortions);
}

void JSONRepository::UpdateRecipeTags(const QString& title, QVector<QString> tags) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetTags(tags);
}

void JSONRepository::UpdateRecipeInstructions(const QString& title, QString instructions) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetInstructions(instructions);
}

void JSONRepository::UpdateRecipeDescription(const QString& title, QString description) {
    int index = findRecipeIndexByName(recipes, title);
    recipes[index].SetDescription(description);
}

QVector<Recipe> JSONRepository::GetAllRecipes() const {
    return recipes;
}
void JSONRepository::SaveToFile() {
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        throw std::runtime_error("Cannot open file for writing.");
    }

    QJsonArray jsonArray;

    for (const Recipe& r : recipes) {
        QJsonObject obj;

        obj["name"] = r.GetName();
        obj["numberOfPortions"] = static_cast<int>(r.GetNumberOfPortions());
        obj["description"] = r.GetDescription();
        obj["instructions"] = r.GetInstructions();

        QJsonArray tagArray;
        for (const QString& tag : r.GetTags())
            tagArray.append(tag);
        obj["tags"] = tagArray;

        QJsonArray ingredientArray;
        for (const ingredient& ing : r.GetIngredients()) {
            QJsonObject ingObj;
            ingObj["name"] = ing.first;
            ingObj["amount"] = static_cast<int>(ing.second);
            ingredientArray.append(ingObj);
        }
        obj["ingredients"] = ingredientArray;

        jsonArray.append(obj);
    }

    QJsonDocument doc(jsonArray);
    file.write(doc.toJson());
    file.close();
}

void JSONRepository::ReadFromFile() {
    recipes.clear();

    QFile file(fileName);
    if (!file.exists()) {
        qDebug() << "JSON file doesn't exist. Skipping read.";
        return;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        throw std::runtime_error("Cannot open file for reading.");
    }

    QByteArray data = file.readAll();
    file.close();

    if (data.trimmed().isEmpty()) {
        qDebug() << "JSON file is empty. No recipes loaded.";
        return;
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    //honestly don't really get the need for this much syntax over here
    if (parseError.error != QJsonParseError::NoError) {
        throw std::runtime_error("Failed to parse JSON: " + parseError.errorString().toStdString());
    }

    if (!doc.isArray()) {
        throw std::runtime_error("JSON document is not an array.");
    }

    QJsonArray arr = doc.array();

    for (const QJsonValue& val : arr) {
        if (!val.isObject()) continue;

        QJsonObject obj = val.toObject();

        QString name = obj["name"].toString();
        unsigned int portions = obj["numberOfPortions"].toInt();

        QString description = obj["description"].toString();
        QString instructions = obj["instructions"].toString();

        QVector<QString> tags;
        QJsonArray tagArray = obj["tags"].toArray();
        for (const QJsonValue& tagVal : tagArray)
            tags.append(tagVal.toString());

        QVector<ingredient> ingredients;
        QJsonArray ingArray = obj["ingredients"].toArray();
        for (const QJsonValue& ingVal : ingArray) {
            QJsonObject ingObj = ingVal.toObject();
            QString ingName = ingObj["name"].toString();
            unsigned int amount = ingObj["amount"].toInt();
            ingredients.append(qMakePair(ingName, amount));
        }

        recipes.append(Recipe(name, ingredients, portions, tags, instructions, description));
    }
}
