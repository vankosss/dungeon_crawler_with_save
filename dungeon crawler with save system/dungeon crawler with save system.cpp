
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>

struct Item {
	std::string item_name;
	int value;
	char type;
	int count;

	Item(std::string n, int v, char t, int c = 1) {
		item_name = n;
		value = v;
		type = t;
		count = c;
	}
};

struct Enemy {
	int x, y;
	int healthpoint = 10;
	int damage = 5;
};

struct Chest {
	int x, y;
};

class Player {
private:
	int x, y;
	std::string name;
	int healthpoint;
	std::vector<Item> inventory;
public:

	Player(std::string n) {
		name = n;
		healthpoint = 50;
		x = 1;
		y = 1;
	}

	void Move() {
		if (_kbhit()) {
			switch (_getch()) {
			case 'a':
				if (x > 0) {
					x--;
				}
				break;
			case 'd':
				if (x < 19) {
					x++;
				}
				break;
			case 'w':
				if (y > 0) {
				y--;
			}
				break;
			case 's':
				if (y < 19) {
				y++;
			}
				break;
			case 'x':
				std::cout << "\nYou leave from game!" << std::endl;
				exit(0);
				break;
			case '[':
				Save();
				Sleep(300);
				break;
			case ']':
				Load();
				Sleep(300);
				break;
			case 'i':
				ShowInventory();
				Sleep(2500);
				break;

			}
		}
	}

	void PickUp(Item i) {
		for (int k = 0; k < inventory.size(); k++) {
			if (inventory[k].item_name == i.item_name) {
				inventory[k].count += i.count;
				return;
			}
		}
		inventory.push_back(i);
	}


	void ShowInventory() {
		for (int i = 0; i < inventory.size(); i++) {
			std::cout << inventory[i].item_name << ": " << inventory[i].count << std::endl;
		}
	}

	void Save() {
		std::ofstream file("stats_and_inventory_save.txt");

		if (file.is_open()){
			file << x << " " << y << std::endl;
			file << name << std::endl;
			file << healthpoint << std::endl;
			file << inventory.size() << std::endl;
			for (int i = 0; i < inventory.size(); i++) {
				file << inventory[i].item_name << " " << inventory[i].value << " " << inventory[i].type << " " << inventory[i].count << std::endl;
			}
			file.close();
			std::cout << "\nStats and inventory saved!" << std::endl;
			Sleep(300);

		}
		else {
			std::cout << "Error, file is not open!" << std::endl;
			Sleep(300);
		}
	}

	void Load(){
		std::ifstream file("stats_and_inventory_save.txt");

		if (file.is_open()) {
			file >> x;
			file >> y;
			file >> name;
			file >> healthpoint;
			int countInv;
			file >> countInv;
			inventory.clear();
			
			for (int i = 0; i < countInv; i++){
				std::string item_name;
				int value;
				char type;
				int count;
				file >> item_name >> value >> type >> count;
				inventory.push_back(Item(item_name, value, type, count));
			}
			
			file.close();
			std::cout << "\nStats and inventory readed!" << std::endl;
			Sleep(300);
			
		}
		else {
			std::cout << "Error, file is not open!" << std::endl;
			Sleep(300);
		}
	}

	int getPlayerX() {
		return x;
	}

	int getPlayerY() {
		return y;
	}

	int getPlayerHP() {
		return healthpoint;
	}

	int TakeDamage(int damage) {
		healthpoint -= damage;
		return healthpoint;
	}
};

class Map {
private:
	char map[20][20];
	std::vector<Enemy> enemies;
	std::vector<Chest> chests;
public:

	Map() {
		for (int i = 0; i < 20; i++) {
			for (int j = 0; j < 20; j++) {
				map[i][j] = '.';
			}
		}

		for (int i = 0; i < 2; i++) {
			int randX = rand() % 18;
			int randY = rand() % 18;
			enemies.push_back({ randX, randY });
		}


		for (int i = 0; i < 8; i++) {
			int randX = rand() % 18;
			int randY = rand() % 18;
			chests.push_back({ randX, randY });
		}
	}

	void Draw(Player &p) {
	system("cls");

		for (int i = 0; i < 20; i++) {
			for (int j = 0; j < 20; j++) {
				if (j == p.getPlayerX() && i == p.getPlayerY()) {
					std::cout << "@";
				}
				else {
					bool isEnemy = false;
					for (int k = 0; k < enemies.size(); k++) {
						if (enemies[k].x == j && enemies[k].y == i) {
							std::cout << 'E';
							isEnemy = true;
							break;
						}
					}
					if (isEnemy) continue;

					bool isChest = false;
					for (int k = 0; k < chests.size(); k++) {
						if (chests[k].x == j && chests[k].y == i) {
							std::cout << 'C';
							isChest = true;
							break;
						}
					}
					if (isChest) continue;
					std::cout << map[i][j];
				}
			}
			std::cout << std::endl;
		}
		std::cout << "\n Player Health: " << p.getPlayerHP() << std::endl;
	}

	void Logic(Player &p) {
		for (int k = 0; k < chests.size(); k++) {
			if (p.getPlayerX() == chests[k].x && p.getPlayerY() == chests[k].y) {
				int rand_value = rand() % 4;
				if (rand_value == 3) {
					p.PickUp(Item("Sword", 1, 'S'));
					std::cout << "\nYou pickup Sword!" << std::endl;
					Sleep(300);
				}
				else if (rand_value == 2) {
					p.PickUp(Item("Breastplate", 1, 'B'));
					std::cout << "\nYou pickup Breastplate!" << std::endl;
					Sleep(300);
				}
				else if (rand_value == 1) {
					p.PickUp(Item("Heal", 1, 'H'));
					std::cout << "\nYou pickup Healing Potion!" << std::endl;
					Sleep(300);
				}
				else {
					p.PickUp(Item("Gold", 1, 'G'));
					std::cout << "\nYou pickup Gold!" << std::endl;
					Sleep(300);
				}
				chests.erase(chests.begin() + k);
				break;
			}
		}

		for (int k = 0; k < enemies.size(); k++) {
			if (p.getPlayerX() == enemies[k].x && p.getPlayerY() == enemies[k].y) {
				p.TakeDamage(enemies[k].damage);
				Sleep(200);
			}
		}

	}

	void MoveEnemy() {
		for (int k = 0; k < enemies.size(); k++) {
			int rand_value = rand() % 4;
			if (rand_value == 0) {
				if (enemies[k].x > 0) {
					enemies[k].x--;
				}
			}
			else if (rand_value == 1) {
				if (enemies[k].x < 19) {
				enemies[k].x++;
				}
			}
			else if (rand_value == 2) {
				if (enemies[k].y > 0) {
					enemies[k].y--;
				}
			}
			else {
				if (enemies[k].y < 19) {
					enemies[k].y++;
				}
			}
		}
	}
};



int main()
{
	srand(time(0));
	Player player("David");
	Map game;

	while (player.getPlayerHP() > 0) {
		game.Draw(player);
		player.Move();
		game.MoveEnemy();
		game.Logic(player);
		Sleep(100);


	}
	return 0;
}

