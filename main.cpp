#include <iostream>
#include <fstream>
#include <vector>

// Life strings
std::vector<std::string> life_displays =
{
    R"(
            |--------|
            |        ()
            |       /|\
            |      / | \
            |       / \
            |      /_  \_
            |
____________|______________)",
    R"(
            |--------|
            |        ()
            |       /|\
            |      / | \
            |       /
            |      /_
            |
____________|______________)",
    R"(
            |--------|
            |        ()
            |       /|\
            |      / | \
            |
            |
            |
____________|______________)",
    R"(
            |--------|
            |        ()
            |       /|
            |      / |
            |
            |
            |
____________|______________)",
    R"(
            |--------|
            |        ()
            |        |
            |        |
            |
            |
            |
____________|______________)",
    R"(
            |--------|
            |        ()
            |
            |
            |
            |
            |
____________|______________)",
    R"(
            |--------|
            |
            |
            |
            |
            |
            |
____________|______________)"
};

class Game
{

    std::string state;
    std::string word;

    public:

        int lives = 6;
        std::vector<char> used_letters = {};

        explicit Game(std::string word)
        {
            this->word = word;

            state = "";
            for (int i = 0; i < word.length(); i++)

                // For fairness, player is automatically given punctuation/whitespace
                if (word.at(i) == ' ')
                    state.push_back(' ');
                else if (word.at(i) == '-')
                    state.push_back('-');
                else if (word.at(i) == '\'')
                    state.push_back('\'');
                else if (word.at(i) == '!')
                    state.push_back('!');
                else
                    state.push_back('_');
        }

        void reveal(char c)
        {
            int correct = 1;
            for (int i = 0; i < word.length(); i++)
            {
                if (std::tolower(word.at(i)) == std::tolower(c))
                {
                    state[i] = std::tolower(c);
                    correct = 0;
                }
            }
            used_letters.push_back(std::tolower(c));
            lives -= correct;
        }

        void display() const
        {
            std::cout << life_displays[lives] << std::endl;
            std::cout << std::endl;

            std::cout << "Used letters: ";
            for (char c: used_letters)
            {
                std::cout << c << " ";
            }
            std::cout << std::endl;

            std::cout << std::endl;
            std::cout << state << std::endl;
            std::cout << std::endl;
        }

        bool check_victory()
        {
            return state.find('_') == std::string::npos;
        }
};


int main()
{

    std::fstream file;
    file.open("/Users/brandonkroller/Library/Application Support/Hangman/prompts.txt", std::ios::in);

    if (!file.is_open()) {
        std::cout << "The prompts file did not open.";
        return -1;
    }

    std::srand(std::time(nullptr));
    auto v = std::vector<std::string>();

    if(file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            v.push_back(line);
        }
        file.close();
    }else{std::cout << "Error opening file" << std::endl; return 1;}

    const int random_int = std::rand();
    const int prompts = v.size();
    std::string prompt = v.at(random_int % prompts);

    std::cout << "Welcome to hangman!" << std::endl;

    Game game(prompt);

    char guess;

    while(game.lives > 0)
    {
        game.display();
        std::cin >> guess;
        game.reveal(guess);

        if (game.check_victory())
        {
            std::cout << "Congrats, you got the prompt!" << std::endl;
            break;
        }
    }

    game.display();

    std::cout << std::endl;
    std::cout << "The prompt was '" << prompt << ".'" << std::endl;
    std::cout << "Care to hang around for another game?" << std::endl;
    return 0;
}