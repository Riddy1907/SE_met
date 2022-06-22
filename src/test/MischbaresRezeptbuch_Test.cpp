//
// Created by Marwan Alkateb on 10.12.20.
//

#include "gtest/gtest.h"

#define private public
#define protected public
#include "MischbaresRezeptbuch.h"
#include "Recipe.h"
#include <sstream>
#include <vector>
#undef private
#undef protected

class MischbaresRezeptbuchTest : public ::testing::Test {
protected:

    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;
    std::string input;

    MischbaresRezeptbuch *m1, *m2, *m3;
    Recipe *r0, *r1, *r2, *r3, *r4;
    VorhandeneZutaten* v;
    VorhandeneZutaten* vv;

    /** @brief Returns names of existing Recipes
* @return vector of existing Recipes
*/
    std::vector<std::string> getRecipesNames() const
    {
        std::vector<std::string> existingRecipesNames;

        for (auto recipe : m2->m_Recipe)
        {
            existingRecipesNames.push_back(recipe->getName());
        }
        return existingRecipesNames;
    }

    size_t countLines( const std::vector <char> & buff, int sz ) {
        int newlines = 0;
        const char * p = &buff[0];
        for ( int i = 0; i < sz; i++ ) {
            if ( p[i] == '\n' ) {
                newlines++;
            }
        }
        return newlines;
    }

    virtual void SetUp() {

        redirected_cout.clear();
        orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());

        v = new VorhandeneZutaten();
        vv = new VorhandeneZutaten();

        m1 = new MischbaresRezeptbuch(v);
        m2 = new MischbaresRezeptbuch();
        m2->setZutatenVerwalter(v);

        r3 = new Recipe;
        r3->setName("Martini James B");
        r3->appendStep("Gin", 6);
        r3->appendStep("Wodka", 2);
        r3->appendStep("Noilly Prat", 1);
        r3->appendStep("Schuetteln", 10);

        r4 = new Recipe;
        r4->setName("Energy Drink");
        r4->appendStep("Wasser", 6);
        r4->appendStep("Zucker", 2);
        r4->appendStep("Fruchsaft", 1);
        r4->appendStep("Taurin", 10);

        m3 = new MischbaresRezeptbuch();
        m3->setZutatenVerwalter(vv);
        r0 = m3->getRecipe(1);
        r1 = m3->getRecipe(2);
        r2 = m3->getRecipe(3);

        // if you need to redirect cin
        redirected_cin.clear();
        orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
        // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
        // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
    }





    virtual void TearDown() {


        // Code here will be called immediately after each test
        // (right before the destructor).
        std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
        std::cin.rdbuf(orig_cin); // redirect cin back to standard cin

        //delete r0;
        //delete r1;
        //delete r2;
        delete r3;
        delete r4;
        delete v;
        //delete vv;
        delete m1;
        delete m2;
        //delete m3;
    }

};



// ingredientExists Function Test
TEST_F(MischbaresRezeptbuchTest, ingredientExistsTest)
{
    EXPECT_TRUE(m1->ingredientExists("Limettenstuecke"));
    EXPECT_TRUE(m1->ingredientExists("Zucker"));
    EXPECT_TRUE(m1->ingredientExists("Cointreau"));
    EXPECT_TRUE(m1->ingredientExists("Cachaca"));
    EXPECT_TRUE(m1->ingredientExists("Eis"));
    EXPECT_TRUE(m1->ingredientExists("Wodka"));
    EXPECT_TRUE(m1->ingredientExists("Rum weiss"));
    EXPECT_TRUE(m1->ingredientExists("Zitronensaft"));
    EXPECT_TRUE(m1->ingredientExists("Grenadine"));
    EXPECT_TRUE(m1->ingredientExists("Limettensaft"));
    EXPECT_TRUE(m1->ingredientExists("Tequilla"));
    EXPECT_TRUE(m1->ingredientExists("Gin"));
    EXPECT_TRUE(m1->ingredientExists("Noilly Prat"));

    EXPECT_FALSE(m1->ingredientExists("Wasser"));
    EXPECT_FALSE(m1->ingredientExists("Cola"));
}



// areAllIngredientsAvailable Function Test
TEST_F(MischbaresRezeptbuchTest, searchForIngredientTest)
{
    EXPECT_TRUE(m1->areAllIngredientsAvailable(r3));
    EXPECT_FALSE(m1->areAllIngredientsAvailable(r4));
}



/**
 * @brief here we will test deleteNoExistingRecipe by assuming that
 * first & last elements are the ones to be deleted.
 */

TEST_F(MischbaresRezeptbuchTest, deleteNoExistingRecipeTest)
{
    auto existingRecipesCopy = getRecipesNames();
    int e1 = 1;                                     // 1st Element
    int e2 = existingRecipesCopy.size();        // nth Element
    std::vector<int> elementsToBeDeleted {e1,e2};
    // delete 1st & nth element in existingRecipesCopy
    existingRecipesCopy.erase(existingRecipesCopy.begin());
    existingRecipesCopy.erase(existingRecipesCopy.begin() + existingRecipesCopy.size() - 1);
    // delete 1st & nth element in recepesBook using our tested function deleteNoExistingRecipe
    m2->deleteNoExistingRecipe(elementsToBeDeleted);
    auto existingRecipes = getRecipesNames();
    EXPECT_TRUE (existingRecipes == existingRecipesCopy);
}



// Here we test our automatic delete Function deleteRecipes
TEST_F(MischbaresRezeptbuchTest, deleteRecipesTest) {
    EXPECT_EQ(r0->getName(), "Caipirinha");
    EXPECT_EQ(r1->getName(), "Margarita");
    EXPECT_EQ(r2->getName(), "Daiquiri");

    int before = m3->getNumberOfRecipes();
    m3->deleteRecipes();
    int after = m3->getNumberOfRecipes();
    EXPECT_TRUE(before != after);

    r0 = m3->getRecipe(1);
    r1 = m3->getRecipe(2);
    r2 = m3->getRecipe(5);

    EXPECT_EQ(r0->getName(), "Caipirinha");
    EXPECT_EQ(r1->getName(), "Margarita");
    EXPECT_EQ(r2->getName(), "Caipiroska");
}




// Here we test our automatic delete Function deleteRecipes
/*TEST_F(MischbaresRezeptbuchTest, browseTest) {
    size_t numOfPrintedLines = 2;
    size_t numOfRecipes = m3->getNumberOfRecipes();
    // clean stream to get rid of any old stuff
    redirected_cout.clear();
    // redirect cout to your stream for testing (and store link to old cout)
    orig_cout = std::cout.rdbuf(redirected_cout.rdbuf());
    // do not forget to set the stream back when you are done!!!!!!!!!!!!!!!
    // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!
    m3->browse();
    // we want use the stream as a string
    std::string s {redirected_cout.str()};
    std::vector<char> v(s.begin(), s.end());
    // Compare whatever you want to compare
    size_t numOfLines = countLines(v,v.size());
    // find returns std::string::npos when string is not found
    EXPECT_EQ(numOfPrintedLines + numOfRecipes , numOfLines -1);
    // redirect cout back to standard cout !!!!!!!!!!!!!!!!!!!!!!!!
    std::cout.rdbuf(orig_cout);

}*/


