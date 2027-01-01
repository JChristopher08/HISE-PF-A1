#include <iostream>
#include <vector>
using namespace std;
enum class gameStatus {want,inProgress,completed};
class Game {
private:
    string name;
    string genre;
    string category;
    string developer;
    gameStatus status;
    int playtime = 0;
public:
    Game(string n, string g, string d,gameStatus s, int p) {
        name = n;
        genre = g;
        category = "Ungrouped";
        developer = d;
        status = s;
        playtime = p;
    }
};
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
    cout << "1. Want" << endl;
    cout << "2. InProgress" << endl;
    cout << "3. Completed" << endl;
    cout << "> ";
    cin >> statusSelect;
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
            break;
    }
    cout << "Playtime (minutes): ";
    cin >> playtime;
    return Game{name, genre, developer, status, playtime};


}
int main(){
    vector<Game> library;
    library.push_back(CreateGame());

    return 0;
    }