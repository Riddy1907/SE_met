//
// Created by Marwan Alkateb on 13.12.20.
//

#include "gtest/gtest.h"

#define protected public
#define private public
#include "RecipeBook.h"
#undef protected
#undef private

class RecipeBookTest : public ::testing::Test {
 protected:
  RecipeBook* r;
  RecipeBook* r2;

    // for redirecting cout
    std::basic_streambuf<char>* orig_cout;
    std::stringstream redirected_cout;

    // for redirecting cin
    std::basic_streambuf<char>* orig_cin;
    std::stringstream redirected_cin;

  virtual void SetUp() {
      redirected_cout.clear();
      orig_cout = std::cout.rdbuf(redirected_cout.rdbuf()); // redirect cout to stream for testing
      // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
      // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!


        r = new RecipeBook();
        r2 = new RecipeBook(1);
        // you never know what the constructor is really doing
        // so make the list empty and fill it yourself!

        r->m_Recipe.clear();
        r->m_current_Number = 1;
        Recipe* r1;

        r1 = new Recipe;
        r1->setName("Caipirinha");
        r1->setMRecipeNumber(r->m_current_Number);
        r->m_current_Number++;
        r1->appendStep("Limettenstuecke", 8);
        r->m_Recipe.push_back(r1);

        r1 = new Recipe;
        r1->setName("Margarita");
        r1->setMRecipeNumber(r->m_current_Number);
        r->m_current_Number++;
        r1->appendStep("Zitronensaft", 2);
        r->m_Recipe.push_back(r1);
      // if you need to redirect cin
      redirected_cin.clear();
      orig_cin = std::cin.rdbuf(redirected_cin.rdbuf()); // redirect cin to stream for testing
      // do not forget to redirect the stream when you are done!!!!!!!!!!!!!!!
      // Otherwise you will get strange or not deterministic behavior !!!!!!!!!!!!!!

  }

  virtual void TearDown() {
      // Code here will be called immediately after each test
      // (right before the destructor).
      delete r;
      delete r2;
      std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
      std::cin.rdbuf(orig_cin); // redirect cin back to standard cin
  }
};

TEST_F(RecipeBookTest, getNumberOfRecipesReturnsValueOfAttribute){
    int noOfRecipes=r->m_Recipe.size();
    EXPECT_EQ(noOfRecipes,r->getNumberOfRecipes());
}

TEST_F(RecipeBookTest, getRecipeReturnsCorrectRecipe){
    Recipe* rez;
    rez = r->getRecipe(1);
    EXPECT_EQ(rez->getName(),"Caipirinha");

    rez = r->getRecipe(2);
    EXPECT_EQ(rez->getName(),"Margarita");
}

TEST_F(RecipeBookTest, deleteRecipeRemovesCorrectRecipe){
    EXPECT_FALSE(r->deleteRecipe(-1));
    EXPECT_FALSE(r->deleteRecipe(0));
    //EXPECT_TRUE(r->deleteRecipe(2)); Dieser muss ja nun mit der neuen delete Recipe true werden.
    
    EXPECT_TRUE(r->deleteRecipe(1));
    // Since recipe #1 is deleted now Margarita is #1
    // Mit der neuen Regelung dass die Cocktail Nummern Konsistent sind, wird dieser Cocktail immernoch nummer 2 haben.
    Recipe* rez;
    rez = r->getRecipe(2);
    EXPECT_EQ(rez->getName(),"Margarita");    
}

/**
 * @brief following function has tests read_Recipes_From_File according to a "Rezepte" File
 * For testing purposes we write one line and thus one Recipe in Rezepte File
 * File has the following content:
 * Martini James B;Gin;6;Wodka;2;Noilly Prat;1;Schuetteln;10;
 */
TEST_F(RecipeBookTest, read_Recipes_From_File){
    if(r2->m_choice == 1)
    {
        EXPECT_EQ(r2->getNumberOfRecipes(),1);
        EXPECT_EQ(r2->getRecipe(1)->getName() , "Martini James B");
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(0)->getZutat() , "Gin");
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(0)->getMenge() , 6);
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(1)->getZutat() , "Wodka");
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(1)->getMenge() , 2);
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(2)->getZutat() , "Noilly Prat");
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(2)->getMenge() , 1);
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(3)->getZutat() , "Schuetteln");
        EXPECT_EQ(r2->getRecipe(1)->getRecipeStep(3)->getMenge() , 10);
    }
}


TEST_F(RecipeBookTest, getChoice){
    EXPECT_EQ(r2->m_choice, 1);
}

