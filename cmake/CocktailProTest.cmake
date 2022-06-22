# Add all test files including the file holding the test main function
add_executable(CocktailProTest
        src/test/MemCheck_Test.cpp
        src/test/gTestDemo_Test.cpp
        src/test/RecipeBook_Test.cpp
        src/test/VorhandeneZutaten_Test.cpp
        ../src/main/floatComparator.cpp
        ../src/main/floatComparator.h
        ../src/test/RecipeStep_Test.cpp
        ../src/test/Recipe_Test.cpp
        ../src/test/MischbaresRezeptbuch_Test.cpp
        ../src/test/Stampfer_Test.cpp
        ../src/test/Schuettler_Test.cpp
        ../src/test/floatComparatorTest.cpp
        ../src/test/Waage_Test.cpp
        ../src/test/Subject_Test.cpp
        ../src/test/Mixer_Test.cpp
        ../src/test/Timer_Test.cpp
        ../src/test/DeviceVerwalter_Test.cpp
        ../src/test/Entleerer_Test.cpp
        ../src/test/Dosierer_Test.cpp
        ../src/test/CocktailPro_Test.cpp
        ../src/test/CocktailZubereiter_Test.cpp
        ../src/test/InternalDevice_Test.cpp)

