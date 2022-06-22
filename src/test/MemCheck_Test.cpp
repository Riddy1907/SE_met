#define MEMCHECK
#ifdef MEMCHECK

// Those tests detect memory leaks by creating and deleting each class
 // Valgrind will show errors if memory allocated with new is not set free

//GCOV_EXCL_START
//LCOV_EXCL_START

//
// Created by Ralf on 20.12.2019.
//

#include <limits.h>
#include <string>
#include "gtest/gtest.h"
#include <sstream>

class MemCheck_Test: public ::testing::Test
{
 protected:
  std::basic_streambuf<char>* orig_cout;
  std::stringstream ss;

  virtual void SetUp()
  {
    orig_cout = std::cout.rdbuf(ss.rdbuf()); // redirect cout to stream for testing
  }

  virtual void TearDown()
  {
    // Code here will be called immediately after each test
    // (right before the destructor).
    std::cout.rdbuf(orig_cout); // redirect cout back to standard cout
  }
};

#include "RecipeStep.h"

TEST_F(MemCheck_Test,RecipeStep_Construct_Destruct)
{
  RecipeStep* RS;
  RS = new RecipeStep;

  RS->setZutat("TestZutat");
  RS->setMenge(5.0);

  EXPECT_EQ("CheckValgrind","CheckValgrind");

  delete RS;
}

#include "Recipe.h"

TEST_F(MemCheck_Test,Recipe_Construct_Destruct)
{
  Recipe* R;
  R = new Recipe;

  R->setName("TestRezept");
  R->appendStep("Zutat1", 1.0);
  R->appendStep("Zutat2", 2.0);

  EXPECT_EQ("CheckValgrind","CheckValgrind");

  delete R;
}

#include "RecipeBook.h"

TEST_F(MemCheck_Test,RecipeBook_Construct_Destruct)
{
  RecipeBook* RB;
  RB = new RecipeBook(0);

  EXPECT_EQ(RB->getNumberOfRecipes(),RB->getNumberOfRecipes());

  delete RB;
}

#include "VorhandeneZutaten.h"

TEST_F(MemCheck_Test,VorhandeneZutaten_Construct_Destruct)
{
  VorhandeneZutaten* VH;
  VH = new VorhandeneZutaten;

  EXPECT_EQ(VH->getAnzahlVorhandeneZutaten(),VH->getAnzahlVorhandeneZutaten());

  delete VH;
}


#include "MischbaresRezeptbuch.h"

TEST_F(MemCheck_Test,MischbaresRezeptbuch_Construct_Destruct)
{
  VorhandeneZutaten* VH;
  VH = new VorhandeneZutaten;

  MischbaresRezeptbuch* MRB;
  MRB = new MischbaresRezeptbuch(VH);

  EXPECT_EQ(MRB->getNumberOfRecipes(),MRB->getNumberOfRecipes());

  delete MRB;
  delete VH;
}

#include "Waage.h"
TEST_F(MemCheck_Test,Waage_Construct_Destruct)
{
  // also test for (inherited) Subject-Class
  Waage* w;
  w = new Waage;

  EXPECT_EQ(true,true);

  delete w;
}


#include "Timer.h"
TEST_F(MemCheck_Test,Timer_Construct_Destruct)
{
  Timer* t;
  t = Timer::getInstance();

  EXPECT_EQ(true,true);

  // delete t; // fails because destructor is private (on purpose)
}

#include "Entleerer.h"
TEST_F(MemCheck_Test,Entleerer_Construct_Destruct)
{
  Waage* w;
  w = new Waage;

  Entleerer* e;
  e = new Entleerer(10,10, w);

  EXPECT_EQ(true,true);

  delete e;
  delete w;
}

#include "Dosierer.h"
TEST_F(MemCheck_Test,Dosierer_Construct_Destruct)
// also test for (inherited) Observer-Class
{
  Waage* w;
  w = new Waage;

  Dosierer* d;
  d = new Dosierer(10,10,"Test",w);

  EXPECT_EQ(true,true);

  delete d;
  delete w;
}

#include "Mixer.h"
TEST_F(MemCheck_Test,Mixer_Construct_Destruct)
// also test for (inherited) InternalDevice-Class
{
  Mixer* m;
  m = new Mixer();

  EXPECT_EQ(true,true);

  delete m;
}

#include "Stampfer.h"
TEST_F(MemCheck_Test,Stampfer_Construct_Destruct)
// also test for (inherited) InternalDevice-Class
{
  Stampfer* s;
  s = new Stampfer();

  EXPECT_EQ(true,true);

  delete s;
}

#include "Schuettler.h"
TEST_F(MemCheck_Test,Schuettler_Construct_Destruct)
// also test for (inherited) InternalDevice-Class
{
  Schuettler* s;
  s = new Schuettler();

  EXPECT_EQ(true,true);

  delete s;
}

#include "DeviceVerwalter.h"
TEST_F(MemCheck_Test,DeviceVerwalter_Construct_Destruct)
{
  VorhandeneZutaten* VH;
  VH = new VorhandeneZutaten;

  DeviceVerwalter* dv;
  dv = new DeviceVerwalter(VH);

  EXPECT_EQ(true,true);

  delete dv;

  delete VH;
}

#include "CocktailZubereiter.h"
TEST_F(MemCheck_Test,CocktailZubereiter_Construct_Destruct)
{
  VorhandeneZutaten* VH;
  VH = new VorhandeneZutaten;

  DeviceVerwalter* dv;
  dv = new DeviceVerwalter(VH);

  CocktailZubereiter * cz;
  cz = new CocktailZubereiter(dv);

  EXPECT_EQ(true,true);

  delete cz;

  delete dv;

  delete VH;
}

#include "CocktailPro.h"
TEST_F(MemCheck_Test,CocktailPro_Construct_Destruct)
{
  CocktailPro* CP;
  CP = new CocktailPro(1, (char **) NULL);

  EXPECT_EQ(true,true);

  delete CP;
}

//GCOV_EXCL_STOP
//LCOV_EXCL_STOP

#endif