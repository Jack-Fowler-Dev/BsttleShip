#include <iostream>
#include <unordered_set>
using namespace std;

/// <summary>
/// Stores all nessaccery data for a Ship
/// </summary>
class ship
{
public:
    int hp;
    int length;
    int position[5][2]; // x, y - stores coordinates of ship

    ship(int hp, int length) : hp(hp), length(length)
    {
        for (int i = 0; i < 5; ++i)
        {
            for (int j = 0; j < 2; ++j)
            {
                position[i][j] = -1;
            }
        }
    }
    void setPosition(int x, int y, bool horizontal)
    {
        for (int i = 0; i < length; ++i)
        {
            if (horizontal)
            {
                position[i][0] = x;
                position[i][1] = y + i;
            }
            else
            {
                position[i][0] = x + i;
                position[i][1] = y;
            }
        }
    }
};

/// <summary>
/// Custom Hash function for pair<int, int> to cooperate with unordered_set
/// </summary>
struct pair_hash
{
    template <class T1, class T2>
    size_t operator()(const pair<T1, T2>& p) const 
    {
        auto hash1 = hash<T1>{}(p.first);
        auto hash2 = hash<T2>{}(p.second);
        return hash1 ^ hash2;
    }
};

/// <summary>
/// Checks that the ships are not overlapping one another.
/// </summary>
/// <param name="x"></param>
/// <param name="y"></param>
/// <param name="length"></param>
/// <param name="horizontal"></param>
/// <param name="grid"></param>
/// <returns></returns>
bool canPlaceShip(int x, int y, int length, bool horizontal, string grid[10][10]) 
{
    for (int i = 0; i < length; ++i) {
        int newX = horizontal ? x : x + i;
        int newY = horizontal ? y + i : y;
        if (newX >= 10 || newY >= 10 || grid[newX][newY] != "*") {
            return false;
        }
    }
    return true;
}

/// <summary>
/// Randomly places ships on a 10 by 10 grid
/// </summary>
/// <param name="ship"></param>
/// <param name="grid"></param>
/// <param name="symbol"></param>
void placeShipRandom(ship& ship, string grid[10][10], char symbol) 
{
    int x, y;
    bool horizontal;
    do 
    {
        x = rand() % 10;
        y = rand() % 10;
        horizontal = rand() % 2;
    } 
    while (!canPlaceShip(x, y, ship.length, horizontal, grid));

    ship.setPosition(x, y, horizontal);
    for (int i = 0; i < ship.length; ++i) 
    {
        int newX = horizontal ? x : x + i;
        int newY = horizontal ? y + i : y;
        if (newX >= 0 && newX < 10 && newY >= 0 && newY < 10) // Boundary check
        { 
            grid[newX][newY] = symbol;
        }
    }
}

/// <summary>
/// Checks if all the ships have been sunk.
/// </summary>
/// <param name="ships"></param>
/// <param name="numShips"></param>
/// <returns></returns>
bool areAllShipsSunk(ship ships[], int numShips)
{
    for (int i = 0; i < numShips; ++i)
    {
        if (ships[i].hp > 0)
        {
            return false;
        }
    }
    return true;
}

/// <summary>
/// checks win condition against enemy ships
/// </summary>
/// <param name="enemyShips"></param>
/// <param name="numShips"></param>
/// <returns></returns>
bool isGameWon(ship enemyShips[], int numShips)
{
    return areAllShipsSunk(enemyShips, numShips);
}

/// <summary>
/// checks win condition against player ships
/// </summary>
/// <param name="playerShips"></param>
/// <param name="numShips"></param>
/// <returns></returns>
bool isGameLost(ship playerShips[], int numShips)
{
    return areAllShipsSunk(playerShips, numShips);
}

/// <summary>
/// takes player input to attack the enemy ships within a 10 by 10 grid
/// </summary>
/// <param name="enemyGrid"></param>
/// <param name="enemyShips"></param>
/// <param name="numShips"></param>
void attackEnemyGrid(string enemyGrid[10][10], ship enemyShips[], int numShips)
{
    static unordered_set<pair<int, int>, pair_hash> attackedCoordinates;
    int x, y;
    bool validAttack = false;

    while (!validAttack)
    {
        cout << "Enter Coordinates to Attack (X/Y): ";
        cin >> x >> y;

        if (x >= 0 && x < 10 && y >= 0 && y < 10)
        {
            if (attackedCoordinates.find({ x, y }) == attackedCoordinates.end())
            {
                validAttack = true;
                attackedCoordinates.insert({x, y});
                
                system("cls");
                if (enemyGrid[x][y] != "*" && enemyGrid[x][y] != "X")
                {
                    cout << "Player Hit!" << endl;
                    enemyGrid[x][y] = "X";

                    // Reducing HP of the Hit Enemy ship
                    for (int i = 0; i < numShips; ++i)
                    {
                        for (int j = 0; j < enemyShips[i].length; ++j)
                        {
                            if (enemyShips[i].position[j][0] == x && enemyShips[i].position[j][1] == y)
                            {
                                enemyShips[i].hp--;
                                break;
                            }
                        }
                    }
                }
                else
                {
                    cout << "Player Miss!" << endl;
                    enemyGrid[x][y] = "/";
                }
            }
            else
            {
                cout << "You've already attacked those coordinates, please try again!" << endl;
            }
        }
        else
        {
            cout << "Invalid Coordinates, please try again!" << endl;
        }
    }
}

/// <summary>
/// Pushes back the most recently attacked coordinates to attack all coordinates to the lef or right, up or down
/// </summary>
/// <param name="x"></param>
/// <param name="y"></param>
/// <param name="adjacentCoordinates"></param>
void GenerateAdjacentCoordinates(int x, int y, vector<pair<int, int>>& adjacentCoordinates)
{
    adjacentCoordinates.push_back({ x - 1, y }); // Up
    adjacentCoordinates.push_back({ x + 1, y }); // Down
    adjacentCoordinates.push_back({ x, y - 1 }); // Left
    adjacentCoordinates.push_back({ x, y + 1 }); // Right
}

/// <summary>
/// takes coordinates to either make random attacks or attack around the previous successful hit until the ship has been fully sunk
/// </summary>
/// <param name="playerGrid"></param>
/// <param name="playerShips"></param>
/// <param name="numShips"></param>
void AttackPlayerGrid(string playerGrid[10][10], ship playerShips[], int numShips)
{
    static int lastHitX = -1;
    static int lastHitY = -1;
    static unordered_set<pair<int, int>, pair_hash> attackedCoordinates;
    static vector<pair<int, int>> adjacentCoordinates;

    int x, y;
    bool validattack = false;

    while (!validattack)
    {
        if (!adjacentCoordinates.empty())
        {
            // attacking stored coordinates around a recent hit
            x = adjacentCoordinates.back().first;
            y = adjacentCoordinates.back().second;
            adjacentCoordinates.pop_back();
        }
        else if (lastHitX != -1 && lastHitY != -1)
        {
            // Storing the adjacent coordinates and pushed back to coordinates to select all viable options
            GenerateAdjacentCoordinates(lastHitX, lastHitY, adjacentCoordinates);
            x = adjacentCoordinates.back().first;
            y = adjacentCoordinates.back().second;
            adjacentCoordinates.pop_back();
        }
        else
        {
            // default random attack to begin
            x = rand() % 10;
            y = rand() % 10;
        }
        
        if (x >= 0 && x < 10 && y >= 0 && y < 10 && attackedCoordinates.find({ x, y }) == attackedCoordinates.end())
        {
            validattack = true;
            attackedCoordinates.insert({ x, y });
        }
    }
    cout << "The Enemy attacks Coordinates (" << x << ", " << y << ")" << endl;
    if (playerGrid[x][y] != "*" && playerGrid[x][y] != "X")
    {
        cout << "Enemy Hit!" << endl;
        playerGrid[x][y] = "X";
        lastHitX = x;
        lastHitY = y;

        // Reducing the HP of hit Player Ships
        bool shipSunk = false;
        for (int i = 0; i < numShips; ++i)
        {
            for (int j = 0; j < playerShips[i].length; ++j)
            {
                if (playerShips[i].position[j][0] == x && playerShips[i].position[j][1] == y)
                {
                    playerShips[i].hp--;
                    // checking if the hit ship has been completely sunk
                    if (playerShips[i].hp == 0)
                    {
                        shipSunk = true;
                    }
                    break;
                }
            }
        }
        if (shipSunk)
        {
            lastHitX = -1;
            lastHitY = -1;
            adjacentCoordinates.clear();
        }
    }
    else
    {
        cout << "Enemy Miss!" << endl;
        playerGrid[x][y] = "/";
        lastHitX = -1;
        lastHitY = -1;
    }
}

/// <summary>
/// combined both PlayerGrid and EnemyGrid into one large PrintGrid so that the grids are printed side by side
/// </summary>
/// <param name="playerGrid"></param>
/// <param name="enemyGrid"></param>
void PrintGridsSideBySide(string playerGrid[10][10], string enemyGrid[10][10])
{
    cout << "Player Grid: \t\t\t Enemy Grid:" << endl;
    cout << "  ";
    for (int i = 0; i < 10; ++i)
    {
        cout << i << " ";
    }
    cout << "\t\t  ";
    for (int i = 0; i < 10; ++i)
    {
        cout << i << " ";
    }
    cout << endl;

    for (int i = 0; i < 10; ++i)
    {
        cout << i << " ";
        for (int j = 0; j < 10; ++j)
        {
            cout << playerGrid[i][j] << " ";
        }
        cout << "\t\t" << i << " ";
        for (int j = 0; j < 10; ++j)
        {
            if (enemyGrid[i][j] == "X")
            {
                cout << "X" << " ";
            }
            else if (enemyGrid[i][j] == "/")
            {
                cout << "/" << " ";
            }
            else if (enemyGrid[i][j] != "*")
            {
                cout << "*" << " ";
            }
            else
            {
                cout << enemyGrid[i][j] << " ";
            }
        }
        cout << endl;
    }
}

int main()
{
    srand(time(0));
    const int gridWidth = 10;
    const int gridHeight = 10;
    string playerGrid[gridWidth][gridHeight];
    string enemyGrid[gridHeight][gridHeight];

    for (int i = 0; i < gridWidth; ++i)
    {
        for (int j = 0; j < gridHeight; ++j)
        {
            playerGrid[i][j] = "*";
            enemyGrid[i][j] = "*";
        }
    }

    ship playerShips[5] =
    {
        ship(4, 4), // Carrier
        ship(3, 3), // Battleship 1
        ship(3, 3), // Battleship 2
        ship(2, 2), // Raft 1
        ship(2, 2)  // Raft 2
    };
    ship enemyShips[5] =
    {
        ship(4, 4), // Carrier
        ship(3, 3), // Battleship 1
        ship(3, 3), // Battleship 2
        ship(2, 2), // Raft 1
        ship(2, 2)  // Raft 2
    };

    char symbols[5] = {'C', 'B', 'B', 'R', 'R'};

    for (int i = 0; i < 5; ++i)
    {
        placeShipRandom(playerShips[i], playerGrid, symbols[i]);
        placeShipRandom(enemyShips[i], enemyGrid, symbols[i]);
    }

    PrintGridsSideBySide(playerGrid, enemyGrid);

    // Game Loop
    while (!isGameWon(enemyShips, 5) && !isGameLost(playerShips, 5))
    {
        cout << "\n";
        attackEnemyGrid(enemyGrid, enemyShips, 5);
        PrintGridsSideBySide(playerGrid, enemyGrid);

        cout << "\n";
        AttackPlayerGrid(playerGrid, playerShips, 5);
        PrintGridsSideBySide(playerGrid, enemyGrid);
    }
    
    if (isGameWon(enemyShips, 5))
    {
        cout << "\n" << "Congratulations! You've won the Game and sunk all of the Enemy ships!" << endl;
    }
    else if (isGameLost(playerShips, 5))
    {
        cout << "\n" << "Uh oh! You've lost the Game and the enemy has sunken all of your ships!" << endl;
    }
    return 0;
}