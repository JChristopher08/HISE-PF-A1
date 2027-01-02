#include <iostream>
#include <vector>
#include <cctype>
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

//converts minutes to HH:MM format
string minToTime(int mins) {
    string stringHours;
    string stringMinutes;
    int hours = mins / 60;
    int minutes = mins % 60;
    if (hours < 10) {
        stringHours = "0" + to_string(hours);
    } else {
        stringHours = to_string(hours);
    }
    if (minutes < 10) {
        stringMinutes = "0" + to_string(minutes);
    } else {
        stringMinutes = to_string(minutes);
    }
    string time = stringHours + ":" + stringMinutes;
    return time;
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

    //outputs all data in 1 line separated by '|'
    void Display(int i) {
        cout << "ID: " << i << " | ";
        cout << "Name: " << name << " | ";
        cout << "Genre: " << genre << " | ";
        cout << "Category: " << category << " | ";
        cout << "Developer: " << developer << " | ";
        cout << "Status: " << statusToString(status) << " | ";
        string HHMM = minToTime(playtime);
        cout << "Playtime: " << HHMM << endl;
    }

    //function used to get the value of name from the private area
    string GetName() {
        return name;
    }
};

//used at the end of every function so the user has time to read before being thrown to the menu
void EndFunction() {
    string goBack;
    cout << "--- Type Anything to Return ---" << endl;
    cin >> goBack;
}

//creates the vector which will contain all games in the library
vector<Game> library;

//This function is called at the start to add the basic games to it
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

//makeshift "tolower" for entire strings
string Lowercase(string text) {
    string newText;
    for (char letter : text) {
        char c = tolower(letter);
        newText += c;
    }
    return newText;
}

//Allows the user to add games to their library
Game CreateGame(string type) {
    string name;
    string genre;
    string developer;
    gameStatus status;
    int statusSelect;
    int playtime;

    cout << "---  " << type << " Game ---" << endl;
    cout << "Name: ";
    //cin >> ws will disregard any previous whitespace
    getline(cin >> ws, name);

    cout << "Genre: ";
    getline(cin, genre);

    cout << "Developer: ";
    getline(cin, developer);

    cout << "Select Status" << endl;
    cout << "1) Want" << endl;
    cout << "2) InProgress" << endl;
    cout << "3) Completed" << endl;
    cout << "> ";
    //input validation to ensure input is an int between 1 and 3
    while (!(cin >> statusSelect) || statusSelect < 1 || statusSelect > 3) {
        cout << "Invalid Input (CG0)" << endl;
        cout <<"Try Again > ";
        //clear input
        cin.clear();
        //ignore input (to prevent inf loop)
        cin.ignore(10000, '\n');
    }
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
            cout << "Invalid selection (CG1)" << endl;
            status = gameStatus::uninit;
            break;
    }
    cout << "Playtime (minutes): ";
    while (!(cin >> playtime)) {
        cout << "Invalid Input (CG2)" << endl;
        cout <<"Try Again > ";
        //clear input
        cin.clear();
        //ignore input (to prevent inf loop)
        cin.ignore(10000, '\n');
    };
    //ensures there is no potential errors about to get passed back to DisplayMenu()
    cin.ignore(10000, '\n');
    return Game{name, genre, developer, status, playtime};
}

//Allows user to view the entire library
void DisplayLibrary() {
    //check whether library is empty
    if (library.empty() == true) {
        cout << "No Games Found" << endl;
    } else {
        //loops through the library and uses the Display method to output the game's info
        for (int i = 0; i < library.size(); i++) {
            library[i].Display(i);
        }
    };
    EndFunction();

}

//Function to search games by name and output all data for each match
void SearchGames() {
    string searchQuery;
    bool found = false;
    cout << "--- Search Games ---" << endl;
    cout << "Search Query: ";
    cin >> searchQuery;
    //We make the Query and the game name lowercase to help match them
    searchQuery = Lowercase(searchQuery);
    //we have to create a value that increments based on the vectors index for Display()
    int i = 0;
    //we reference game to prevent it making a full copy to help speed
    for (Game& game : library) {
        //get the name of the current game the for loop is looking at
        string gameName = Lowercase(game.GetName());
        //this if statement is saying "is the query in the game"
        if (gameName.find(searchQuery) != string::npos) {
            game.Display(i);
            found = true;
        }
        i++;
    }
    if (!found) {
        cout << "No Matches Found" << endl;
    }
    EndFunction();
}

//Essentially creates a new game replacing the existing one but retaining index
int UpdateGame() {
    if (library.empty()) {
        cout << "No Games Found" << endl;
        EndFunction();
        return 0;
    }
    int gameID;
    //Library size has 1 taken away from it to avoid index errors
    int librarySize = library.size() - 1;
    cout << "--- Update Game ---" << endl;
    cout << "Game ID: ";
    while (!(cin >> gameID) || gameID < 0 || gameID > librarySize) {
        cout << "Input must be an integer between 0 and " << librarySize << " (UG0)" << endl;
        cout <<"Try Again > ";
        //clear input
        cin.clear();
        //ignore input (to prevent inf loop)
        cin.ignore(10000, '\n');
    };
    library[gameID].Display(gameID);
    string menuNav;
    cout << "Would you like to edit this game? (Y/N)" << endl;
    cin >> menuNav;
    menuNav = Lowercase(menuNav);
    //Will keep asking for input until it's either 'y' or 'n'
    //It is using the Lowercase function just to ensure someone doesn't type "Y" and it breaks
    while (menuNav != "y" && menuNav != "n") {
        cout << "Invalid Input (UG1)" << endl;
        cout << "Try Again > ";
        cin.clear();
        cin.ignore(10000, '\n');
        cin >> menuNav;
        menuNav = Lowercase(menuNav);
    }
    if (menuNav == "y") {
        library[gameID] = CreateGame("Update");
        library[gameID].Display(gameID);
        EndFunction();
        return 1;
    } else {
        return 0;
    }
}

//Allows the user to delete games
int DeleteGame() {
    cout << "--- Delete Game ---" << endl;
    if (library.empty()) {
        cout << "No Games Found" << endl;
        EndFunction();
        return 0;
    }
    int gameID;
    //Library size has 1 taken away from it to avoid index errors.
    int librarySize = library.size() - 1;
    cout << "Game ID: ";
    while (!(cin >> gameID) || gameID < 0 || gameID > librarySize) {
        cout << "Input must be an integer between 0 and " << librarySize << " (DG0)" << endl;
        cout <<"Try Again > ";
        //clear input
        cin.clear();
        //ignore input (to prevent inf loop)
        cin.ignore(10000, '\n');
    };
    library[gameID].Display(gameID);
    string gameName = library[gameID].GetName();
    string menuNav;
    cout << "Would you like to delete this game? (Y/N)" << endl;
    cin >> menuNav;
    menuNav = Lowercase(menuNav);
    //Will keep asking for input until it's either 'y' or 'n'
    //It is using the Lowercase function just to ensure someone doesn't type "Y" and it breaks
    while (menuNav != "y" && menuNav != "n") {
        cout << "Invalid Input (DG1)" << endl;
        cout << "Try Again > ";
        cin.clear();
        cin.ignore(10000, '\n');
        cin >> menuNav;
        menuNav = Lowercase(menuNav);
    }
    if (menuNav == "y") {
        string confirm;
        cout << "This action is irreversible" << endl;
        cout << "Are you sure you want to delete " << gameName << "? (Y/N)" << endl;
        cin >> confirm;
        confirm = Lowercase(confirm);
        //Will keep asking for input until it's either 'y' or 'n'
        //It is using the Lowercase function just to ensure someone doesn't type "Y" and it breaks
        while (confirm != "y" && confirm != "n") {
            cout << "Invalid Input (DG2)" << endl;
            cout << "Try Again > ";
            cin.clear();
            cin.ignore(10000, '\n');
            cin >> confirm;
            confirm = Lowercase(confirm);
        }
        if (confirm == "y") {
            library.erase(library.begin() + gameID);
            cout << "Deleted Game: " << gameName << endl;
            EndFunction();
        }
        return 1;
    } else {
        return 0;
    }
}

//Submenu containing anything that revolves around editing the vector
void EditMenu() {
    int menuNavigation;
    cout << "--- Edit Library ---" << endl;
    cout << "1) Add Game" << endl;
    cout << "2) Edit Game " << endl;
    cout << "3) Remove Game " << endl;
    cout << "4) Go Back" << endl;
    cout << "> ";
    while (!(cin >> menuNavigation) || menuNavigation < 1 || menuNavigation > 4) {
        cout << "Invalid Input (EM0)" << endl;
        cout <<"Try Again > ";
        //clear input
        cin.clear();
        //ignore input (to prevent inf loop)
        cin.ignore(10000, '\n');
    };
    switch (menuNavigation) {
        case 1:
            library.push_back(CreateGame("Create"));
            break;
        case 2:
            UpdateGame();
            break;
        case 3:
            DeleteGame();
            break;
        case 4:
            break;
        default:
            cout << "Invalid Input (EM1)" << endl;
            break;
    }
}

//This entire function is the main menu the user will see when launching
bool DisplayMenu() {
    int menuNavigation;
    cout << "--- Main Menu ---" << endl;
    cout << "1) View Library" << endl;
    cout << "2) Search Games" << endl;
    cout << "3) Edit Library " << endl;
    cout << "4) Exit" << endl;
    cout << "> ";
    //input validation, ensures input is an integer between 1 and 4
    while (!(cin >> menuNavigation) || menuNavigation < 1 || menuNavigation > 4) {
        cout << "Invalid Input (DM0)" << endl;
        cout <<"Try Again > ";
        //clear input
        cin.clear();
        //ignore input (to prevent inf loop)
        cin.ignore(10000, '\n');
    };
    //runs the specific function based on the input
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
            //when this function returns false it will end the loop displaying the menu
            //I chose this approach over using the standard exit(0) as i feel it flows smoother
            return false;
            break;
        default:
            //this line should never be outputted due to the validation above
            cout << "Invalid Input (DM1)" << endl;
            break;
    }
    return true;
}

int main(){
    //initialise default data
    init();
    //menu loop, until exiting the menu will always be displayed
    while (DisplayMenu()){};
    return 0;
    }