#ifndef U3PROJ_hpp
#define U3PROJ_hpp
#include <iostream>
#include <string>
#include <vector>
#include <random>

using namespace std;

//enum class to hold set of named constants
enum class Element
{
    Sound,
    Light,
    Hunger,
    Munch,
    Shade,
    Beast
};

//switch for outputed element name
string elementName(Element element)
{
    switch(element)
    {
        case Element::Sound:
            return "Sound";
        case Element::Light:
            return "Light";
        case Element::Hunger:
            return "Hunger";
        case Element::Munch:
            return "Munch";
        case Element::Shade:
            return "Shade";
        case Element::Beast:
            return "Beast";
    }

    return "Unknown";
}

class Entity
//set stats with constructor
{
    protected:
        Element element;
        int hp;
        int maxHp;
        int attack;
        int defence;
        int speed;
        string name;

    public:
        Entity(string entityName, Element entityElement, int entityHp,
        int entityAttack, int entityDefence, int entitySpeed)
        : element(entityElement),
          hp(entityHp),
          maxHp(entityHp),
          attack(entityAttack),
          defence(entityDefence),
          speed(entitySpeed),
          name(entityName)
        {
        }

        virtual ~Entity() = default;

        virtual int useDmgBoost()
        {
            return 0;
        }

        virtual bool consumeDmgBoostWoreOffMessage()
        {
            return false;
        }

        string getName() const
        {
            return name;
        }

        void setName(string entityName)
        {
            name = entityName;
        }

        Element getElement() const
        {
            return element;
        }

        int getHp() const
        {
            return hp;
        }

        void heal(int amount)
        {
            hp += amount;

            if(hp > maxHp)
            {
                hp = maxHp;
            }
        }

        void takeDmg(int amount)
        {
            hp -= amount;

            if(hp < 0)
            {
                hp = 0;
            }
        }

        int getAttack() const
        {
            return attack;
        }

        int getDefence() const
        {
            return defence;
        }

        int getSpeed() const
        {
            return speed;
        }
};

class Item
//store item info
{
    private:
        string name;
        int dmg;
        int healing;

    public:
        Item(string itemName, int itemDmg, int itemHealing): name(itemName), dmg(itemDmg), healing(itemHealing)
        {
        }

        string getName() const
        {
            return name;
        }

        int getDmg() const
        {
            return dmg;
        }

        int getHealing() const
        {
            return healing;
        }
};

class Player: public Entity
{
    //create inventory for items
    private:
        vector<Item> inv;
        int dmgBoostRemaining = 0;
        int activeDmgBoost = 0;
        bool dmgBoostWoreOff = false;

    public:
        Player(string playerName, Element playerElement, int playerHp,
            int playerAttack, int playerDefence, int playerSpeed)
            : Entity(playerName, playerElement, playerHp, playerAttack, playerDefence, playerSpeed)
        {
            for(int i = 0; i < 4; i++)
            {
                inv.push_back(Item("Healing Potion", 0, 5));
            }

            for(int i = 0; i < 2; i++)
            {
                inv.push_back(Item("Damage Boost", 50, 0));
            }
        }

        bool healPotUse() //use healing potion
        {
            if(hp == maxHp)
            {
                return false;
            }

            for(vector<Item>::iterator item = inv.begin(); item != inv.end(); item++)
            {
                if(item->getName() == "Healing Potion")
                {
                    heal(item->getHealing());
                    inv.erase(item);
                    return true;
                }
            }

            return false;
        }

        bool dmgPotUse() //check pot availability
        {
            if(dmgBoostRemaining > 0)
            {
                return false;
            }

            for(vector<Item>::iterator item = inv.begin(); item != inv.end(); item++)
            {
                if(item->getName() == "Damage Boost")
                {
                    activeDmgBoost = item->getDmg();
                    dmgBoostRemaining = 2;
                    inv.erase(item);
                    return true;
                }
            }

            return false;
        }

        int useDmgBoost() override //check/use available boost
        {
            if(dmgBoostRemaining == 0)
            {
                return 0;
            }

            dmgBoostRemaining--;

            if(dmgBoostRemaining == 0)
            {
                dmgBoostWoreOff = true;
            }

            return activeDmgBoost;
        }

        bool consumeDmgBoostWoreOffMessage() override
        {
            bool woreOff = dmgBoostWoreOff;
            dmgBoostWoreOff = false;
            return woreOff;
        }

        int getHealPots() const
        //count health pots
        {
            int count = 0;

            for(const Item& item : inv)
            {
                if(item.getName() == "Healing Potion")
                {
                    count++;
                }
            }

            return count;
        }

        int getDmgBoosts() const
        //count dmg pots
        {
            int count = 0;

            for(const Item& item : inv)
            {
                if(item.getName() == "Damage Boost")
                {
                    count++;
                }
            }

            return count;
        }

};

class Enemy: public Entity
{
    public:
        using Entity::Entity;
};

bool hasTypeAdvantage(Element attackerElement, Element entityElement)
//setting type effectiveness
{
    return (attackerElement == Element::Beast && entityElement == Element::Sound)
        || (attackerElement == Element::Shade && entityElement == Element::Light)
        || (attackerElement == Element::Munch && entityElement == Element::Hunger)
        || (attackerElement == Element::Sound && entityElement == Element::Shade)
        || (attackerElement == Element::Light && entityElement == Element::Munch)
        || (attackerElement == Element::Hunger && entityElement == Element::Beast);
}

void calcHp(Entity& attacker, Entity& defendingEntity, mt19937& gen)
{
    uniform_int_distribution<int> roll(1, 100);

    int dmgBoostPercent = attacker.useDmgBoost();
    bool missed = roll(gen) * (1.0 - defendingEntity.getSpeed() * 0.1) <= 10;
    int dmg = 0;

    if(missed)
    {
        cout << "Oof, whatta miss\n";
    }
    else
    {
        dmg = attacker.getAttack() - defendingEntity.getDefence();

        if(dmg < 1)
        {
            dmg = 1;
        }

        if(hasTypeAdvantage(attacker.getElement(), defendingEntity.getElement()))
        //calc type advantage
        {
            dmg += (dmg + 1) / 2;
            cout << "Super effective!\n";
        }

        if(roll(gen) <= 15)
        //crit chance
        {
            dmg = (dmg * 13 + 9)/10;
            cout << "Big crit!\n";
        }

        if(dmgBoostPercent > 0)
        //multiply dmg boost
        {
            int dmgIncrease = (dmg * dmgBoostPercent + 99) / 100;
            dmg += dmgIncrease;
            cout << "This one's gonna hurt-\n";
        }
    }

    defendingEntity.takeDmg(dmg);

    if(defendingEntity.getHp() == 0) 
    {
        cout << "Defeated.. " << defendingEntity.getName() << endl;
    }

    cout << defendingEntity.getName() << " HP: " << defendingEntity.getHp() << '\n';

    if(attacker.consumeDmgBoostWoreOffMessage())
    {
        cout << "Damage Boost wore off!\n";
    }

}

void playerTurn(vector<Player>& players, vector<Enemy>& horde, mt19937& gen)
{
    //each player attacks an enemy
    for(Player& character : players)
    {
        if(character.getHp() == 0)
        {
            continue;
        }

        bool turnFinished = false;

        while(!turnFinished)
        {
            string action;
            cout << "\nFor " << character.getName() << ", attack or use an item (a/b)\n";
            if(!getline(cin >> ws, action))
            //choose attack or item
            {
                return;
            }

            if(action == "a" || action == "A")
            {
                vector<Enemy*> livingEnemies;

                for(Enemy& enemy : horde)
                {
                    if(enemy.getHp() > 0)
                    {
                        livingEnemies.push_back(&enemy);
                    }
                }

                if(livingEnemies.empty())
                {
                    break;
                }

                Enemy* target = nullptr;
                string targetName;

                while(target == nullptr)
                {
                    cout << "Choose who to attack!\n";

                    for(const Enemy* enemy : livingEnemies)
                    {
                        cout << enemy->getName() << " (HP: " << enemy->getHp() << " | Element: " << elementName(enemy->getElement()) << " )\n";
                    }

                    cout << '\n';
                    if(!getline(cin >> ws, targetName))
                    {
                        return;
                    }

                    for(Enemy* enemy : livingEnemies)
                    {
                        if(targetName == enemy->getName())
                        {
                            target = enemy;
                            break;
                        }
                    }

                    if(target == nullptr)
                    {
                        cout << "Invalid target. Try again.\n";
                    }
                }

                //apply damage
                cout << '\n' << character.getName() << " attacks " << target->getName() << "!\n";
                calcHp(character, *target, gen);
                turnFinished = true;

            }
            else if(action == "b" || action == "B")
            {
                cout << "Inventory:\n";
                cout << "Healing Potion (" << character.getHealPots() << "): Heal 5 hp\n";
                cout << "Damage Boost (" << character.getDmgBoosts() << "): Boost next 2 attacks\n";
                cout << "Choose an item (x/y): ";

                string itemChoice;
                if(!getline(cin, itemChoice))
                {
                    return;
                }

                //use healing pot, check if max hp
                if(itemChoice == "x" || itemChoice == "X")
                {
                    if(character.healPotUse())
                    {
                        cout << character.getName() << " used a Healing Potion!\n";
                        turnFinished = true;
                    }
                    else
                    {
                        cout << "You can't use a Healing Potion right now.\n";
                    }
                }
                
                //use damage pot, check if already using
                else if(itemChoice == "y" || itemChoice == "Y")
                {
                    if(character.dmgPotUse())
                    {
                        cout << character.getName() << " used a Damage Boost!\n";
                        turnFinished = true;
                    }
                    else
                    {
                        cout << "You can't use a Damage Boost right now.\n";
                    }
                }
                else
                {
                    cout << "Invalid item choice. Try again.\n";
                }
            }
            else
            {
                cout << "Invalid action. Choose attack or item.\n";
            }
        }
    }
}

void enemyTurn(vector<Player>& players, vector<Enemy>& horde, mt19937& gen)
{
    //enemies randomly attack the players
    for(Enemy& enemy : horde)
    {
        if(enemy.getHp() == 0)
        {
            continue;
        }

        vector<Player*> livingPlayers;

        for(Player& character : players)
        {
            if(character.getHp() > 0)
            {
                livingPlayers.push_back(&character);
            }
        }

        if(livingPlayers.empty())
        {
            break;
        }

        uniform_int_distribution<int> targetRoll(0, static_cast<int>(livingPlayers.size()) - 1);
        Player* target = livingPlayers[targetRoll(gen)];

        cout << '\n' << enemy.getName() << " attacks " << target->getName() << "!\n";
        calcHp(enemy, *target, gen);
    }
}

void battle(vector<Player>& players, vector<Enemy>& horde, mt19937& gen, const string& playerName)
{
    //check status of players & enemy, resume or don't resume battle
    int turn = 1;

    while(true)
    {
        bool playersAlive = false;
        bool enemiesAlive = false;

        for(const Player& character : players)
        {
            if(character.getHp() > 0)
            {
                playersAlive = true;
                break;
            }
        }

        for(const Enemy& enemy : horde)
        {
            if(enemy.getHp() > 0)
            {
                enemiesAlive = true;
                break;
            }
        }

        if(!playersAlive)
        {
            cout << "\nYour party has been defeated!\n";
            break;
        }

        if(!enemiesAlive)
        {
            cout << "\nCongrats, " << playerName << "... FULL VICTORY!!\n";
            break;
        }

        cout << "\n--- Turn " << turn << " ---\n";
        playerTurn(players, horde, gen);
        if(!cin)
        {
            break;
        }

        enemyTurn(players, horde, gen);
        turn++;
    }
}

#endif