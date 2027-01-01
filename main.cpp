#include <iostream>
#include <vector>
using namespace std;
//enumeration for the game's status
enum class gameStatus {uninit,want,inProgress,completed};
string statusToString(gameStatus status) {
    switch (status) {
        case gameStatus::uninit:
            return "uninit";
        case gameStatus::want:
            return "want";
        case gameStatus::inProgress:
            return "inProgress";
        case gameStatus::completed:
            return "completed";
        default:
            return "";
    }
}
//main class for all games in the game library
class Game {
private:
    string name;
    string genre;
    string category;
    string developer;
    gameStatus status;
    int playtime = 0;
public:
    //Constructor for the class (initialises data when utilising the class)
    Game(string n, string g, string d,gameStatus s, int p) {
        name = n;
        genre = g;
        category = "Ungrouped";
        developer = d;
        status = s;
        playtime = p;
    }
    void Display() {
        cout << "Name: " << name << " | ";
        cout << "Genre: " << genre << " | ";
        cout << "Category: " << category << " | ";
        cout << "Developer: " << developer << " | ";
        cout << "Status: " << statusToString(status) << " | ";
        cout << "Playtime: " << playtime << endl;
    }
};
void EndFunction() {
    string goBack;
    cout << "--- Type Anything to Return ---" << endl;
    cin >> goBack;
}
//creates the vector which will contain all games in the library
vector<Game> library;
void init(){
    Game game("Geometry Dash","Rhythm","RobTop",gameStatus::completed,33600);
    Game game2("Elden Ring", "Action RPG", "FromSoftware", gameStatus::completed, 7200);
    Game game3("Hollow Knight", "Metroidvania", "Team Cherry", gameStatus::inProgress, 1800);
    Game game4("Balatro", "Roguelike", "LocalThunk", gameStatus::inProgress, 950);
    Game game5("Cyberpunk 2077", "RPG", "CD Projekt Red", gameStatus::want, 0);
    library.push_back(game);
    library.push_back(game2);
    library.push_back(game3);
    library.push_back(game4);
    library.push_back(game5);
}
//Allows the user to add games to their library
Game CreateGame() {
    string name;
    string genre;
    string developer;
    gameStatus status;
    int statusSelect;
    int playtime;

    cout << "--- Add Game ---" << endl;
    cout << "Name: ";
    getline(cin, name);

    cout << "Genre: ";
    getline(cin, genre);

    cout << "Developer: ";
    getline(cin, developer);

    cout << "Select Status" << endl;
    cout << "1) Want" << endl;
    cout << "2) InProgress" << endl;
    cout << "3) Completed" << endl;
    cout << "> ";
    while (!(cin >> statusSelect) || statusSelect < 1 || statusSelect > 3) {
        cout << "Invalid Input (1)" << endl;
        cout <<"Try Again > ";
        cin.clear();
    };
    switch (statusSelect) {
        case 1:
            status = gameStatus::want;
            break;
        case 2:
            status = gameStatus::inProgress;
            break;
        case 3:
            status = gameStatus::completed;
            break;
        default:
            cout << "Invalid selection" << endl;
            status = gameStatus::uninit;
            break;
    }
    cout << "Playtime (minutes): ";
    cin >> playtime;
    return Game{name, genre, developer, status, playtime};
}
void DisplayLibrary() {
    if (library.empty() == true) {
        cout << "No Games Found" << endl;
    }
    for (int i = 0; i < library.size(); i++) {
        library[i].Display();
    };
    EndFunction();

}
int SearchGames() {
    return 0;
}
int EditMenu() {
    return 0;
}

bool DisplayMenu() {
    int menuNavigation;
    cout << "--- Main Menu ---" << endl;
    cout << "1) View Library" << endl;
    cout << "2) Search Games" << endl;
    cout << "3) Edit Library " << endl;
    cout << "4) Exit" << endl;
    cout << "> ";
    while (!(cin >> menuNavigation) || menuNavigation < 1 || menuNavigation > 4) {
        cout << "Invalid Input (1)" << endl;
        cout <<"Try Again > ";
        cin.clear();
    };
    switch (menuNavigation) {
        case 1:
            DisplayLibrary();
            break;
        case 2:
            SearchGames();
            break;
        case 3:
            EditMenu();
            break;
        case 4:
            return false;
            break;
        default:
            cout << "Invalid Input (0)" << endl;
    }
    return true;
}
int main(){
    init();
    while (DisplayMenu()){};
    return 0;
    }