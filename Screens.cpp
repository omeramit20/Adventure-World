#include "Screens.h"
#include <filesystem>

const char* menu =
"********************************************************************************\n"
"*. . * . . . * . . * * . . * . * . * . . . * * . * . . * . * . . * . . . * . * *\n"
"* . * . . . * . * . . . * . . * . . * . * . . . * . * . . . * . * . * . . . *  *\n"
"*. * . . . * . * . . . * . . * . . * . * . . . * . * . . . * . * . * . . . * . *\n"
"*. * . . . * . * . . . * . . * . . * . * . . . * . * . . . * . * . * . . . * . *\n"
"* . . * . * . . * . . . * . * . * . . . * * . * . . * . * . . * . . . * . * .  *\n"
"********************************************************************************\n"
"|                                                                              |\n"
"|                     - - -     LET THE GAMES BEGIN   - - -                    |\n"
"|                     =====================================                    |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                            (1) Start a new game                              |\n"
"|                                                                              |\n"
"|                            (2) Load a saved game                             |\n"
"|                                                                              |\n"
"|                       (8) Present instructions and keys                      |\n"
"|                                                                              |\n"
"|                                   (9) EXIT                                   |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|==============================================================================|\n"
"| ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~ ~~~~ |\n"
"| ~~~~~~~~~~ ~~~~~~~~~ ~~~~~~~~ ~~~~~~~~ ~~~~~~~~ ~~~~~~~~~ ~~~~~~~~~~ ~~~~~~~ |\n"
"| ~~~~~~~~~~ ~~~~~~~~~~ ~~~~~~~~~~ ~~~~~~~~~~ ~~~~~~~~~~ ~~~~~~~~~~ ~~~~~~~~~~ |\n"
"|==============================================================================|";

const char* instructions =
"--------------------------------------------------------------------------------\n"
"|  *PRESS ESC TO EXIT           GAME INSTRUCTIONS                              |\n"
"|------------------------------------------------------------------------------|\n"
"| Movement Keys:                                                               |\n"
"|                                                                              |\n"
"|    Player 1:         Player 2:                                               |\n"
"|     W  Up              I  Up                                                 |\n"
"|     A  Left            J  Left                                               |\n"
"|     S  Stay            K  Stay                                               |\n"
"|     D  Right           L  Right                                              |\n"
"|     X  Down            M  Down                                               |\n"
"|     E  Drop item       O  Drop Item                                          |\n"
"|                                                                              |\n"
"|------------------------------------------------------------------------------|\n"
"|                                                                              |\n"
"|  Game Elements:                                                              |\n"
"|                                                                              |\n"
"|   # Spring - compress it to gain speed when released.                        |\n"
"|   K Key - collect to open matching doors.                                    |\n"
"|   1-9 Door - step on it to move to another room (if allowed).                |\n"
"|   ? Riddle - solve it to pass through                                        |\n"
"|   W Wall - blocks movement                                                   |\n"
"|                                                                              |\n"
"| The two players must cooperate to solver each room and reach the final room. |\n"
"--------------------------------------------------------------------------------";

const char* lose =
"--------------------------------------------------------------------------------\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                            ************************                          |\n"
"|                            *       YOU LOST :(    *                          |\n"
"|                            ************************                          |\n"
"|                                                                              |\n"
"|                      You are out of options to solve the room,               |\n"
"|                                                                              |\n"
"|                      Thank you for playing the Adventure World               |\n"
"|                                                                              |\n"
"|                            Press ESC to return to menu                       |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"--------------------------------------------------------------------------------";

const char* win =
"--------------------------------------------------------------------------------\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                            ************************                          |\n"
"|                            *   CONGRATULATIONS!   *                          |\n"
"|                            ************************                          |\n"
"|                                                                              |\n"
"|                            You have completed the game!                      |\n"
"|                                                                              |\n"
"|                      Thank you for playing the Adventure World               |\n"
"|                                                                              |\n"
"|                            Press ESC to return to menu                       |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"|                                                                              |\n"
"--------------------------------------------------------------------------------";

void Screens::getAllScreenFileNames(std::vector<std::string>& vec_to_fill)
{
	namespace fs = std::filesystem;
	for (const auto& entry : fs::directory_iterator(fs::current_path())) {
		auto filename = entry.path().filename();
		auto filenameStr = filename.string();
		if (filenameStr.substr(0, 9) == "adv-world" && filename.extension() == ".screen") {
			vec_to_fill.push_back(filenameStr);
		}
	}
	std::sort(vec_to_fill.begin(), vec_to_fill.end());
}

Screen createStaticScreen(const std::string& raw_data) {
	char board_data[Game::MAX_Y][Game::MAX_X + 1];
	std::stringstream ss(raw_data);
	std::string line;
	int row = 0;

	while (std::getline(ss, line) && row < Game::MAX_Y) {
		std::string padded_line = line;
		if (padded_line.length() < Game::MAX_X) {
			padded_line.append(Game::MAX_X - padded_line.length(), ' ');
		}
		strncpy_s(board_data[row], padded_line.c_str(), Game::MAX_X);
		board_data[row][Game::MAX_X] = '\0';
		row++;
	}
	while (row < Game::MAX_Y) {
		memset(board_data[row], ' ', Game::MAX_X);
		board_data[row][Game::MAX_X] = '\0';
		row++;
	}

	const char* screen_ptrs[Game::MAX_Y];
	for (int i = 0; i < Game::MAX_Y; i++) {
		screen_ptrs[i] = board_data[i];
	}

	return Screen(screen_ptrs);
}

Screens::Screens() {
	menu_screen = createStaticScreen(menu);
	instructions_screen = createStaticScreen(instructions);
	win_screen = createStaticScreen(win);
	lose_screen = createStaticScreen(lose);

	std::vector<std::string> fileNames;
	getAllScreenFileNames(fileNames);

	if (fileNames.empty()) {
		throw std::runtime_error("No .screen files found in the directory!");
	}
	loaded_filenames = fileNames;

	Riddles riddles_array;
	std::vector<std::string> riddleFileNames;
	riddles_array.getAllRiddleFileNames(riddleFileNames);
	total_riddle_screens_loaded = (int)riddleFileNames.size();

	game_screens.resize(fileNames.size());
	int i = 0;
	for (const auto& filename : fileNames) {
		game_screens[i].load(filename, i, riddles_array);
		i++;
	}
}



size_t Screens::getTotalRiddlesCount() 
{
	//Count from the origin files
	size_t total = 0;
	for (size_t k = 0; k < game_screens.size(); k++)
	{
		for (int i = 0; i < Game::MAX_Y; i++)
		{
			for (int j = 0; j < Game::MAX_X; j++)
			{
				if (game_screens[k].getCharAt(j, i) == Object::RIDDLE)
				{
					total++;
				}
			}
		}
	}
	return total;
}

