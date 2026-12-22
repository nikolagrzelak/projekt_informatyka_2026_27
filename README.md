# projekt_informatyka_2026_27

Autor: Nikola Grzelak
Laboratorium informatyki 2026/27

Celem gry jest niszczenie bloków za pomocą odbijającej się piłki. Gracz steruje paletką, poruszając ją w lewo i prawo za pomocą klawiszy A, D lub strzałek. Piłka odbija się od ścian, paletki i bloków. Po utracie piłki następuje koniec rozgrywki. Gra posiada menu główne, możliwość rozpoczęcia nowej gry, wczytania zapisanego stanu oraz wyświetlenia ostatnich wyników. 

main.cpp:
Tworzy okno gry i obsługuje główną pętlę programu. Odpowiada za obsługę zdarzeń klawiatury oraz przełączanie między menu, grą, wynikami i wyjścuem.

Game.cpp:
Odpowiada za tworzenie bloków, aktualizowanie pozycji obiektów i wykrywanie kolizji. Obsługuje resetowanie gry oraz współpracuje z klasą GameState przy zapisie i odczycie stanu.

GameState.cpp:
Zapisuje i odczytuje pozycję paletki, pozycję i prędkość piłki oraz informacje o blokach. Wykorzystuje pliki tekstowe do przechowywania danych.

Menu.cpp:
Odpowiada za tworzenie i wyświetlanie menu. Obsługuje wybór opcji za pomocą klawiatury. Wyświetla listę ostatnich wyników.

Pliki nagłówkowe .h zawierają deklaracje klas.

Plik "zapis.txt" przechowuje stan rozgrywki, umożliwiając jej późniejsze wznowienie.
Plik "wyniki.txt" przechowuje wyniki zakończonych rozgrywek.

Do kompilacji projektu wymagane są: kompilator C++ mingw64 i biblioteka SFML w wersji 3.0.2.

Projekt jest kompilowany za pomocą pliku run.bat.
