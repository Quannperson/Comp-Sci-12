#include "U3PROJ.hpp"

using namespace std;

int main()
{
    string classSelect;
    string name;

    //set random number gen
    random_device rd;
    mt19937 gen(rd());

    //set character values
    vector<Player> players =
    {
        Player("Alhadi", Element::Sound, 23, 6, 3, 1),
        Player("Ashaw", Element::Light, 14, 9, 6, 2),
        Player("Quinn", Element::Hunger, 10, 11, 3, 3)
    };

    //set enemy values
    vector<Enemy> enemies =
    {
        Enemy("Bearerron", Element::Beast, 15, 3, 2, 1),
        Enemy("Sneadust", Element::Shade, 13, 4, 1, 1),
        Enemy("Thungerlin", Element::Munch, 11, 2, 1, 4)
    };

    //horde list & randomly generate enemies
    vector<Enemy> horde;
    uniform_int_distribution<int>enemyRoll(0, static_cast<int>(enemies.size()) - 1);

    for(int i = 0; i < 6; i++)
    {
        int randomIndex = enemyRoll(gen);
        Enemy generatedEnemy = enemies[randomIndex];
        generatedEnemy.setName("#" + to_string(i + 1) + " " + generatedEnemy.getName());
        horde.push_back(generatedEnemy);
    }

    Player* player = nullptr;

    cout << "Welcome player! What is your name?" << endl;
    getline(cin, name);

    while(player == nullptr)
    {
        cout << "\nBattle is soon, please select a class:";
        for(const Player& character : players)
        {
            //show player stats
            cout << "\n" << character.getName();
            cout << "\nHealth: " << character.getHp();
            cout << "\nAttack: " << character.getAttack();
            cout << "\nDefence: " << character.getDefence();
            cout << "\nSpeed: " << character.getSpeed();
            cout << "\nElement: " << elementName(character.getElement()) << "\n";
        }
        cout << endl;

        if(!(cin >> classSelect))
        {
            return 0;
        }

        for(Player& character : players)
        {
            if(classSelect == character.getName())
            {
                player = &character;
                break;
            }
        }

        if(player == nullptr)
        {
            cout << "Huh? Try again.\n";
        }
    }

    //assign input name to player
    player->setName(name);

    cout << "\033[2J\033[1;1H";

    cout << "\nThe horde attacks, fend them off alongside party members: ";

    for(const Player& character : players)
    {
        if(&character != player)
        {
            cout << character.getName() << " ";
        }
    }

    cout << "\nBehold your enemies!\n";

    for(const Enemy& enemy : horde)
    {
        cout << enemy.getName() << " (HP: " << enemy.getHp() << ")\n";
    }

    battle(players, horde, gen, name);
}
