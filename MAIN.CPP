#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <exception>
using namespace std;

void intro()
{
    cout << "---------------------------------------\n";
    cout << "        HANGMAN GAME IN C++            \n";
    cout << "---------------------------------------\n";
}

struct PlayerInfo
{
    string name;
    int age;
};

class Player
{
protected:
    string playerName;
    int score;
    const int baseScore = 100;
    static int playerCount;

public:
    Player()
    {
        playerName = "Unknown";
        score = 0;
        playerCount++;
    }

    Player(string n)
    {
        playerName = n;
        score = 0;
        playerCount++;
    }

    Player(const Player &p)
    {
        playerName = p.playerName;
        score = p.score;
        playerCount++;
    }

    ~Player() {}

    friend void showPrivate(Player p);

    virtual void display() const
    {
        cout << "Player: " << playerName << " | Score: " << score << endl;
    }

    void updateScore(int s)
    {
        score += s;
    }

    void updateScore(int s, int bonus)
    {
        score += (s + bonus);
    }

    static int getCount()
    {
        return playerCount;
    }

    int getScore() const { return score; }
    string getName() const { return playerName; }

    bool operator>(Player &p)
    {
        return this->score > p.score;
    }
};

int Player::playerCount = 0;

void showPrivate(Player p)
{
    cout << "Access private data using friend: " << p.playerName << " Score: " << p.score << endl;
}

class HangmanPlayer : public Player
{
    string difficulty;

public:
    HangmanPlayer() : Player() {}
    HangmanPlayer(string n, string d) : Player(n)
    {
        difficulty = d;
    }

    void display() const override
    {
        cout << "Player: " << playerName << " | Difficulty: " << difficulty << " | Score: " << score << endl;
    }
};

template <typename T>
T add(T a, T b)
{
    return a + b;
}

template <class T>
class DataStore
{
    vector<T> data;

public:
    void addItem(T item)
    {
        data.push_back(item);
    }
    void showItems()
    {
        for (auto &d : data)
            cout << d << " ";
        cout << endl;
    }
};

class InvalidInput : public exception
{
public:
    const char *what() const noexcept override
    {
        return "Invalid input detected!";
    }
};

class Game
{
    vector<string> words;
    string chosenWord;
    string guessedWord;
    int lives;

public:
    Game()
    {
        words = {"computer", "science", "program", "cplusplus", "engineering", "student"};
        lives = 6;
    }

    void chooseWord()
    {
        srand(time(0));
        int index = rand() % words.size();
        chosenWord = words[index];
        guessedWord = string(chosenWord.size(), '_');
    }

    bool playRound()
    {
        char guess;
        cout << "\nWord: " << guessedWord << "\tLives: " << lives << endl;
        cout << "Enter a letter: ";
        cin >> guess;

        bool found = false;
        for (size_t i = 0; i < chosenWord.size(); ++i)
        {
            if (tolower(guess) == chosenWord[i])
            {
                guessedWord[i] = chosenWord[i];
                found = true;
            }
        }

        if (!found)
            lives--;

        if (guessedWord == chosenWord)
        {
            cout << "\nYou guessed the word: " << chosenWord << endl;
            return true;
        }

        return lives > 0;
    }

    int getScore() const
    {
        return lives * 10;
    }

    void saveScore(Player &p)
    {
        ofstream fout("hangman_scores.txt", ios::app);
        fout << p.getName() << " " << p.getScore() << endl;
        fout.close();
    }
};

void runGame()
{
    PlayerInfo info;
    cout << "Enter Player Name: ";
    cin >> info.name;
    cout << "Enter Age: ";
    cin >> info.age;

    HangmanPlayer player(info.name, "Medium");
    Game game;
    game.chooseWord();

    while (game.playRound())
        ;

    cout << "\nGame Over!\n";
    int score = game.getScore();
    player.updateScore(score);
    player.display();

    game.saveScore(player);
}

int main()
{
    intro();
    try
    {
        runGame();

        Player p1("Amit");
        Player p2("Riya");
        p1.updateScore(50);
        p2.updateScore(40, 10);
        showPrivate(p1);

        if (p1 > p2)
            cout << p1.getName() << " has a higher score than " << p2.getName() << endl;
        else
            cout << p2.getName() << " has a higher score than " << p1.getName() << endl;

        cout << "Template Example Add(5,10): " << add<int>(5, 10) << endl;

        DataStore<string> ds;
        ds.addItem("Hangman");
        ds.addItem("Game");
        ds.addItem("C++");
        cout << "DataStore Contents: ";
        ds.showItems();

        cout << "Total Players Created: " << Player::getCount() << endl;
    }
    catch (InvalidInput &e)
    {
        cout << e.what() << endl;
    }

    cout << "\nProgram executed successfully!\n";
    return 0;
}
