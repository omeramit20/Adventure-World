#pragma once
#include "Screen.h"
#include "Riddles.h"
#include "Bomb.h"
#include "Game.h"

class Screens
{
	vector<Screen> game_screens;
	vector<std::string> loaded_filenames;
	int total_riddle_screens_loaded = 0;
	Screen menu_screen;
	Screen instructions_screen;
	Screen win_screen;
	Screen lose_screen;

public:
	//Empty Ctor
	Screens();
	
	//Get the game_screens
	vector<Screen>& getgame_screens() { return game_screens; }

	//Set the game_screens
	void setgame_screens(Screen s, const int& i) { game_screens[i] = s; }

	//Get all the file names of the screens from folder
	void getAllScreenFileNames(std::vector<std::string>& vec_to_fill);

	// Get the loaded filenames of the screens
	const vector<std::string>& getScreenFileNames() const { return loaded_filenames; }

	//Count number of riddles at the game
	size_t getTotalRiddlesCount();

	int getTotalRiddleScreensCount() const { return total_riddle_screens_loaded; }

	const Screen& getMenuScreen() const { return menu_screen; }
	const Screen& getInstructionsScreen() const { return instructions_screen; }
	const Screen& getWinScreen() const { return win_screen; }
	const Screen& getLoseScreen() const { return lose_screen; }
};

