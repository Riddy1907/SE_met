// Main.cpp
// Ralf Hahn,  06.09.2019


//Dies ist ein Sinnfreier Kommentar!
//Hier ist ein blöder weiterer Kommentar

#include "CocktailPro.h"
#include <iostream>

int main(int argc, char *argv[]) {
    CocktailPro *CP;
    CP = new CocktailPro(argc, argv);

    CP->start();
    delete CP;

    return 0;
}

/*
CocktailPro.h <- @Riddy 			
CocktailZubereiter.h <- @Riddy 			
DeviceVerwalter.h <- @Riddy 			
Dosierer.h <- @Riddy 				
Entleerer.h <- @Marwan
InternalDevice.h <- @Marwan
MischbaresRezeptbuch.h <- @Marwan
Mixer.h <- @MK 					
Observer.h <- @Marwan
Recipe.h <- @Shrek123 				
RecipeBook.h <- @Shrek123 			
RecipeStep.h <- @Shrek123 			
Schuettler.h <- @Shrek123 			
Stampfer.h <- @Shrek123 			
Subject.h <- @MK 				
Timer.h <- @MK					
VorhandeneZutaten.h <- @MK 			
Waage.h <- @MK
*/


