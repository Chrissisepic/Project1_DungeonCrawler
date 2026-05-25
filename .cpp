#include <iostream>
#include <string>
#include <list>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <fstream>

using namespace std;

class Item
{
public:
    string name;
    int heal;
    int damage;
    int value;

    Item()
    {
        name = "None";
        heal = 0;
        damage = 0;
        value = 0;
    }

    Item(string n, int h, int d, int v)
    {
        name = n;
        heal = h;
        damage = d;
        value = v;
    }
};

class Enemy
{
public:
    string name;
    int hp;
    int attack;
    int gold;

    Enemy()
    {
        name = "Enemy";
        hp = 20;
        attack = 5;
        gold = 10;
    }

    Enemy(string n, int h, int a, int g)
    {
        name = n;
        hp = h;
        attack = a;
        gold = g;
    }
};

class Room
{
public:
    string name;
    string description;
    list<Enemy> enemies;
    list<Item> loot;
    bool bossRoom;

    Room()
    {
        name = "Room";
        description = "Empty";
        bossRoom = false;
    }
};

class Player
{
public:
    string name;
    int hp;
    int maxHp;
    int attack;
    int defense;
    int gold;
    int level;
    int experience;

    list<Item> inventory;

    Player()
    {
        name = "Hero";
        hp = 100;
        maxHp = 100;
        attack = 10;
        defense = 3;
        gold = 0;
        level = 1;
        experience = 0;
    }

    void showStats()
    {
        cout << "\n===== PLAYER STATS =====" << endl;
        cout << "Name: " << name << endl;
        cout << "HP: " << hp << "/" << maxHp << endl;
        cout << "Attack: " << attack << endl;
        cout << "Defense: " << defense << endl;
        cout << "Gold: " << gold << endl;
        cout << "Level: " << level << endl;
        cout << "Experience: " << experience << endl;
    }

    void addItem(Item item)
    {
        inventory.push_back(item);
    }

    void showInventory()
    {
        cout << "\n===== INVENTORY =====" << endl;

        if (inventory.empty())
        {
            cout << "Inventory Empty" << endl;
            return;
        }

        int index = 1;

        for (list<Item>::iterator it = inventory.begin(); it != inventory.end(); ++it)
        {
            cout << index << ". " << it->name << endl;
            index++;
        }
    }

    void usePotion()
    {
        list<Item>::iterator it;

        it = find_if(inventory.begin(), inventory.end(), [](Item i)
        {
            return i.heal > 0;
        });

        if (it != inventory.end())
        {
            hp += it->heal;

            if (hp > maxHp)
            {
                hp = maxHp;
            }

            cout << "You used " << it->name << endl;
            inventory.erase(it);
        }
        else
        {
            cout << "No potions available." << endl;
        }
    }

    bool alive()
    {
        return hp > 0;
    }

    void gainExperience(int xp)
    {
        experience += xp;

        if (experience >= level * 50)
        {
            level++;
            maxHp += 20;
            hp = maxHp;
            attack += 5;
            defense += 2;
            cout << "\nLEVEL UP!" << endl;
        }
    }
};

class Game
{
private:
    Player player;

    map<string, Room> dungeon;

    stack<string> roomHistory;

    set<string> visitedRooms;

    map<string, int> statistics;

    bool running;

public:
    Game()
    {
        running = true;

        statistics["Enemies Defeated"] = 0;
        statistics["Potions Used"] = 0;
        statistics["Rooms Visited"] = 0;
        statistics["Gold Collected"] = 0;
    }

    void start()
    {
        srand(time(0));

        createWorld();

        cout << "===== DUNGEON CRAWLER =====" << endl;
        cout << "Enter your character name: ";
        getline(cin, player.name);

        mainMenu();
    }

    void createWorld()
    {
        Room entrance;
        entrance.name = "Entrance";
        entrance.description = "A cold stone entrance.";
        entrance.loot.push_back(Item("Small Potion", 25, 0, 10));

        Room hallway;
        hallway.name = "Hallway";
        hallway.description = "A dark hallway with torches.";
        hallway.enemies.push_back(Enemy("Goblin", 30, 8, 15));
        hallway.loot.push_back(Item("Potion", 30, 0, 20));

        Room armory;
        armory.name = "Armory";
        armory.description = "Broken armor covers the floor.";
        armory.enemies.push_back(Enemy("Skeleton", 40, 10, 25));
        armory.loot.push_back(Item("Bomb", 0, 30, 40));

        Room treasury;
        treasury.name = "Treasury";
        treasury.description = "Gold shines everywhere.";
        treasury.enemies.push_back(Enemy("Thief", 45, 12, 50));
        treasury.loot.push_back(Item("Large Potion", 50, 0, 50));

        Room boss;
        boss.name = "Boss Room";
        boss.description = "A giant monster waits.";
        boss.bossRoom = true;
        boss.enemies.push_back(Enemy("Dragon", 120, 20, 150));

        dungeon["Entrance"] = entrance;
        dungeon["Hallway"] = hallway;
        dungeon["Armory"] = armory;
        dungeon["Treasury"] = treasury;
        dungeon["Boss Room"] = boss;
    }

    void mainMenu()
    {
        while (running)
        {
            cout << "\n===== MAIN MENU =====" << endl;
            cout << "1. Start Adventure" << endl;
            cout << "2. View Stats" << endl;
            cout << "3. View Inventory" << endl;
            cout << "4. Save Game" << endl;
            cout << "5. Load Game" << endl;
            cout << "6. Exit" << endl;

            int choice;
            cin >> choice;
            cin.ignore();

            switch (choice)
            {
                case 1:
                    adventure();
                    break;

                case 2:
                    player.showStats();
                    showStatistics();
                    break;

                case 3:
                    player.showInventory();
                    break;

                case 4:
                    saveGame();
                    break;

                case 5:
                    loadGame();
                    break;

                case 6:
                    running = false;
                    break;

                default:
                    cout << "Invalid choice." << endl;
            }
        }
    }

    void adventure()
    {
        string currentRoom = "Entrance";

        while (player.alive())
        {
            visitedRooms.insert(currentRoom);
            statistics["Rooms Visited"]++;

            Room &room = dungeon[currentRoom];

            cout << "\n===== " << room.name << " =====" << endl;
            cout << room.description << endl;

            roomHistory.push(currentRoom);

            if (!room.enemies.empty())
            {
                combat(room);

                if (!player.alive())
                {
                    cout << "You have died." << endl;
                    return;
                }
            }

            lootRoom(room);

            if (room.bossRoom && room.enemies.empty())
            {
                cout << "\nYOU DEFEATED THE DRAGON!" << endl;
                cout << "YOU WIN!" << endl;
                return;
            }

            cout << "\nChoose next room:" << endl;
            cout << "1. Hallway" << endl;
            cout << "2. Armory" << endl;
            cout << "3. Treasury" << endl;
            cout << "4. Boss Room" << endl;
            cout << "5. Return Previous Room" << endl;
            cout << "6. Exit Adventure" << endl;

            int choice;
            cin >> choice;

            if (choice == 1)
            {
                currentRoom = "Hallway";
            }
            else if (choice == 2)
            {
                currentRoom = "Armory";
            }
            else if (choice == 3)
            {
                currentRoom = "Treasury";
            }
            else if (choice == 4)
            {
                currentRoom = "Boss Room";
            }
            else if (choice == 5)
            {
                if (!roomHistory.empty())
                {
                    roomHistory.pop();

                    if (!roomHistory.empty())
                    {
                        currentRoom = roomHistory.top();
                    }
                }
            }
            else
            {
                return;
            }
        }
    }

    void combat(Room &room)
    {
        queue<Enemy> turnQueue;

        for (list<Enemy>::iterator it = room.enemies.begin(); it != room.enemies.end(); ++it)
        {
            turnQueue.push(*it);
        }

        while (!turnQueue.empty() && player.alive())
        {
            Enemy enemy = turnQueue.front();
            turnQueue.pop();

            while (enemy.hp > 0 && player.alive())
            {
                cout << "\n===== COMBAT =====" << endl;
                cout << enemy.name << " HP: " << enemy.hp << endl;
                cout << player.name << " HP: " << player.hp << endl;

                cout << "1. Attack" << endl;
                cout << "2. Use Potion" << endl;
                cout << "3. View Inventory" << endl;
                cout << "4. Run" << endl;

                int choice;
                cin >> choice;

                if (choice == 1)
                {
                    int damage = player.attack + rand() % 10;
                    enemy.hp -= damage;

                    cout << "You dealt " << damage << " damage." << endl;

                    if (enemy.hp <= 0)
                    {
                        cout << enemy.name << " defeated." << endl;

                        player.gold += enemy.gold;
                        statistics["Gold Collected"] += enemy.gold;

                        player.gainExperience(30);

                        statistics["Enemies Defeated"]++;

                        break;
                    }
                }
                else if (choice == 2)
                {
                    player.usePotion();
                    statistics["Potions Used"]++;
                }
                else if (choice == 3)
                {
                    player.showInventory();
                }
                else if (choice == 4)
                {
                    cout << "You escaped." << endl;
                    return;
                }
                else
                {
                    cout << "Invalid." << endl;
                }

                int enemyDamage = enemy.attack - player.defense;

                if (enemyDamage < 0)
                {
                    enemyDamage = 0;
                }

                player.hp -= enemyDamage;

                cout << enemy.name << " attacks for " << enemyDamage << endl;
            }
        }

        room.enemies.clear();
    }

    void lootRoom(Room &room)
    {
        if (room.loot.empty())
        {
            return;
        }

        cout << "\nYou found loot:" << endl;

        for (list<Item>::iterator it = room.loot.begin(); it != room.loot.end(); ++it)
        {
            cout << it->name << endl;
            player.addItem(*it);
        }

        room.loot.clear();
    }

    void showStatistics()
    {
        cout << "\n===== GAME STATISTICS =====" << endl;

        for (map<string, int>::iterator it = statistics.begin(); it != statistics.end(); ++it)
        {
            cout << it->first << ": " << it->second << endl;
        }

        cout << "Visited Unique Rooms: " << visitedRooms.size() << endl;
    }

    void saveGame()
    {
        ofstream file("save.txt");

        if (!file)
        {
            cout << "Save failed." << endl;
            return;
        }

        file << player.name << endl;
        file << player.hp << endl;
        file << player.maxHp << endl;
        file << player.attack << endl;
        file << player.defense << endl;
        file << player.gold << endl;
        file << player.level << endl;
        file << player.experience << endl;

        file << player.inventory.size() << endl;

        for (list<Item>::iterator it = player.inventory.begin(); it != player.inventory.end(); ++it)
        {
            file << it->name << endl;
            file << it->heal << endl;
            file << it->damage << endl;
            file << it->value << endl;
        }

        file.close();

        cout << "Game Saved." << endl;
    }

    void loadGame()
    {
        ifstream file("save.txt");

        if (!file)
        {
            cout << "No save file." << endl;
            return;
        }

        getline(file, player.name);
        file >> player.hp;
        file >> player.maxHp;
        file >> player.attack;
        file >> player.defense;
        file >> player.gold;
        file >> player.level;
        file >> player.experience;

        int inventorySize;
        file >> inventorySize;
        file.ignore();

        player.inventory.clear();

        for (int i = 0; i < inventorySize; i++)
        {
            string name;
            int heal;
            int damage;
            int value;

            getline(file, name);
            file >> heal;
            file >> damage;
            file >> value;
            file.ignore();

            player.inventory.push_back(Item(name, heal, damage, value));
        }

        file.close();

        cout << "Game Loaded." << endl;
    }
};

void title()
{
    cout << "#################################" << endl;
    cout << "#                               #" << endl;
    cout << "#       DUNGEON CRAWLER         #" << endl;
    cout << "#                               #" << endl;
    cout << "#################################" << endl;
}

void credits()
{
    cout << "\n===== CREDITS =====" << endl;
    cout << "Created using STL containers" << endl;
}

void pauseScreen()
{
    cout << "Press enter to continue." << endl;
    cin.get();
}

void tutorial()
{
    cout << "\n===== HOW TO PLAY =====" << endl;
    cout << "Explore rooms and defeat enemies." << endl;
    cout << "Use potions to survive." << endl;
    cout << "Defeat the boss to win." << endl;
}

void decorativeLine()
{
    cout << "====================================" << endl;
}

void inventorySorter(list<Item> &inventory)
{
    inventory.sort([](Item a, Item b)
    {
        return a.value < b.value;
    });
}

void inventorySearch(list<Item> &inventory)
{
    string target;

    cout << "Search item name: ";
    getline(cin, target);

    list<Item>::iterator it;

    it = find_if(inventory.begin(), inventory.end(), [target](Item i)
    {
        return i.name == target;
    });

    if (it != inventory.end())
    {
        cout << "Item Found: " << it->name << endl;
    }
    else
    {
        cout << "Item Not Found" << endl;
    }
}

void itemCounter(list<Item> &inventory)
{
    int count;

    count = count_if(inventory.begin(), inventory.end(), [](Item i)
    {
        return i.heal > 0;
    });

    cout << "Healing Items: " << count << endl;
}

void printInventory(list<Item> &inventory)
{
    for_each(inventory.begin(), inventory.end(), [](Item i)
    {
        cout << i.name << endl;
    });
}

void removeWeakItems(list<Item> &inventory)
{
    inventory.remove_if([](Item i)
    {
        return i.value < 5;
    });
}

void generateShop(list<Item> &shop)
{
    shop.push_back(Item("Potion", 25, 0, 20));
    shop.push_back(Item("Mega Potion", 60, 0, 50));
    shop.push_back(Item("Bomb", 0, 40, 70));
    shop.push_back(Item("Elixir", 100, 0, 120));
}

void showShop(list<Item> &shop)
{
    cout << "\n===== SHOP =====" << endl;

    int index = 1;

    for (list<Item>::iterator it = shop.begin(); it != shop.end(); ++it)
    {
        cout << index << ". " << it->name << " - " << it->value << " Gold" << endl;
        index++;
    }
}

void randomEvent(Player &player)
{
    int eventNumber = rand() % 4;

    if (eventNumber == 0)
    {
        cout << "You found hidden gold." << endl;
        player.gold += 20;
    }
    else if (eventNumber == 1)
    {
        cout << "You stepped on a trap." << endl;
        player.hp -= 10;
    }
    else if (eventNumber == 2)
    {
        cout << "You found a potion." << endl;
        player.inventory.push_back(Item("Potion", 20, 0, 20));
    }
    else
    {
        cout << "Nothing happened." << endl;
    }
}

void bossIntro()
{
    cout << "\nThe Dragon awakens..." << endl;
}

void gameOver()
{
    cout << "\n===== GAME OVER =====" << endl;
}

void winScreen()
{
    cout << "\n===== YOU WIN =====" << endl;
}

void asciiMap()
{
    cout << "\n[Entrance] -- [Hallway]" << endl;
    cout << "      |            |" << endl;
    cout << "  [Armory]    [Treasury]" << endl;
    cout << "      |" << endl;
    cout << " [Boss Room]" << endl;
}

void loadingScreen()
{
    cout << "Loading";

    for (int i = 0; i < 5; i++)
    {
        cout << ".";
    }

    cout << endl;
}

void displayBanner()
{
    decorativeLine();
    title();
    decorativeLine();
}

void helpMenu()
{
    cout << "\n===== HELP =====" << endl;
    cout << "Fight enemies and survive." << endl;
    cout << "Collect loot and level up." << endl;
}

void endingStory()
{
    cout << "\nThe kingdom is safe again." << endl;
}

void introStory()
{
    cout << "\nA darkness spreads across the land." << endl;
    cout << "Only one hero can stop it." << endl;
}

void difficultyMenu()
{
    cout << "\n===== DIFFICULTY =====" << endl;
    cout << "1. Easy" << endl;
    cout << "2. Normal" << endl;
    cout << "3. Hard" << endl;
}

void emptyLines()
{
    cout << endl;
    cout << endl;
    cout << endl;
}

void decorativeStars()
{
    cout << "*******************************" << endl;
}

void displayCommands()
{
    cout << "Attack" << endl;
    cout << "Potion" << endl;
    cout << "Inventory" << endl;
    cout << "Run" << endl;
}

void enemySpawner(list<Enemy> &enemies)
{
    enemies.push_back(Enemy("Goblin", 20, 5, 10));
    enemies.push_back(Enemy("Skeleton", 30, 7, 15));
    enemies.push_back(Enemy("Slime", 15, 4, 8));
}

void showEnemies(list<Enemy> &enemies)
{
    for (list<Enemy>::iterator it = enemies.begin(); it != enemies.end(); ++it)
    {
        cout << it->name << endl;
    }
}

void removeDeadEnemies(list<Enemy> &enemies)
{
    enemies.remove_if([](Enemy e)
    {
        return e.hp <= 0;
    });
}

void roomExplorer(set<string> &visited)
{
    for (set<string>::iterator it = visited.begin(); it != visited.end(); ++it)
    {
        cout << *it << endl;
    }
}

void statisticsMenu(map<string, int> &stats)
{
    for (map<string, int>::iterator it = stats.begin(); it != stats.end(); ++it)
    {
        cout << it->first << " : " << it->second << endl;
    }
}

void pushHistory(stack<string> &history, string room)
{
    history.push(room);
}

void showHistory(stack<string> history)
{
    while (!history.empty())
    {
        cout << history.top() << endl;
        history.pop();
    }
}

void queueExample(queue<string> turns)
{
    while (!turns.empty())
    {
        cout << turns.front() << endl;
        turns.pop();
    }
}

int main()
{
    displayBanner();

    introStory();

    tutorial();

    asciiMap();

    Game game;

    game.start();

    credits();

    endingStory();

    return 0;
}