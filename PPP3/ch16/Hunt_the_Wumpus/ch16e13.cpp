/*
Implement a version of the game “Hunt the Wumpus.” “Hunt the
Wumpus” (or just “Wump”) is a simple (non-graphical) computer
game originally invented by Gregory Yob. The basic premise is that
a rather smelly monster lives in a dark cave consisting of connected
rooms. Your job is to slay the wumpus using bow and arrow. 

In addition to the wumpus, 
the cave has two hazards: bottomless pits and giant bats. 

If you enter a room with a bottomless pit, it’s the end
of the game for you. 

If you enter a room with a bat, the bat picks
you up and drops you into another room. 

If you enter the room with the wumpus or he enters yours, he eats you. 

When you enter a room, you will be told if a hazard is nearby:
“I smell the wumpus”: It’s in an adjoining room.
“I feel a breeze”: One of the adjoining rooms is a bottomless pit.
“I hear a bat”: A giant bat is in an adjoining room.

For your convenience, rooms are numbered. 
Every room is connected by tunnels to three other rooms. 

When entering a room, you are told something like 
“You are in room 12; there are tunnels to rooms 1, 13, and 4; move or shoot?” 

Possible answers are m13 (“Move to room 13”) 
and s13–4–3 (“Shoot an arrow through rooms 13, 4, and 3”). 

The range of an arrow is three rooms. 
At the start of the game, you have five arrows. 

The snag about shooting is that it wakes up the wumpus 
and he moves to a room adjoining the one he was in – that could be your room.

Probably the trickiest part of the exercise is to make the cave by
selecting which rooms are connected with which other rooms.

You’ll probably want to use a random number generator (e.g.,
randint() from PPP_support) to make different runs of the program
use different caves and to move around the bats and the wumpus.

Hint: Be sure to have a way to produce a debug output of the state
of the cave.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <random>
#include <cctype>

using std::cout;
using std::cin;
using std::string;
using std::vector;
using std::getline;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

   
class cave {
public:
    int cave_number = -1;

    cave* tunnel1 = nullptr;
    cave* tunnel2 = nullptr;
    cave* tunnel3 = nullptr;

    bool wumpus = false;
    bool bat = false;
    bool pit = false;
    bool player = false;

};

constexpr int num_caves = 20;


vector<cave> Caves(num_caves);


//Debug info
int player_position = -1;
int wumpus_position = -1;
int pit1_position = -1;
int pit2_position = -1;
int bat1_position = -1;
int bat2_position = -1;


void initializer () { 
    
    std::random_device rd;
    std::default_random_engine engine(rd());
    std::uniform_int_distribution<int> dist(0, num_caves - 1); //To call, use dist(engine) 

    for(int i = 0; i < num_caves; i++) {
        Caves[i].cave_number = i+1; //Pre configure this separately, so no problem later on 
    }

    // Use the official 20-room layout (0-based indices)
    //Had to look this up
    const int dodecahedron[20][3] = {
        {1, 4, 7},   {0, 2, 9},   {1, 3, 11},  {2, 4, 13},  {0, 3, 5},
        {4, 6, 14},  {5, 7, 16},  {0, 6, 8},   {7, 9, 17},  {1, 8, 10},
        {9, 11, 18}, {2, 10, 12}, {11, 13, 19}, {3, 12, 14}, {5, 13, 15},
        {14, 16, 19}, {6, 15, 17}, {8, 16, 18}, {10, 17, 19}, {12, 15, 18}
    };

    // Assign the pointers
    for (int i = 0; i < num_caves; i++) {
        Caves[i].tunnel1 = &Caves[dodecahedron[i][0]];
        Caves[i].tunnel2 = &Caves[dodecahedron[i][1]];
        Caves[i].tunnel3 = &Caves[dodecahedron[i][2]];
    }

    

    //Initializing player, wumpus, bats and pits spawn

    int player_spawn = dist(engine);
    Caves[player_spawn].player = true;
    player_position = player_spawn;

    int wumpus_spawn = -1;
    do {
        wumpus_spawn = dist(engine); //Wumpus and player should not spawn at same position
    } while (wumpus_spawn == player_spawn);
    Caves[wumpus_spawn].wumpus = true;
    wumpus_position = wumpus_spawn;

    int bat1_spawn = -1;
    do {
        bat1_spawn = dist(engine);
    } while (bat1_spawn == wumpus_spawn || bat1_spawn == player_spawn);
    Caves[bat1_spawn].bat = true;
    bat1_position = bat1_spawn;

    int bat2_spawn = -1;
    do {
        bat2_spawn = dist(engine);
    } while (bat2_spawn == wumpus_spawn || bat2_spawn == player_spawn || bat2_spawn == bat1_spawn);
    Caves[bat2_spawn].bat = true;
    bat2_position = bat2_spawn;

    int pit1_spawn = -1;
    do {
        pit1_spawn = dist(engine);
    } while (pit1_spawn == wumpus_spawn || pit1_spawn == player_spawn || pit1_spawn == bat1_spawn || pit1_spawn == bat2_spawn);
    Caves[pit1_spawn].pit = true;
    pit1_position = pit1_spawn;

    int pit2_spawn = -1;
    do {
        pit2_spawn = dist(engine);
    } while (pit2_spawn == wumpus_spawn || pit2_spawn == player_spawn || pit2_spawn == bat1_spawn || pit2_spawn == bat2_spawn || pit2_spawn == pit1_spawn);
    Caves[pit2_spawn].pit = true;
    pit2_position =  pit2_spawn;
}

//Function to see if the arrow actually hits the wumpus
bool hit_wumpus (int n) { //n is cave number
    if (Caves[n-1].wumpus) {
        cout << "AHA! You got the Wumpus! You WIN!\n";
        return true;
    }
    return false;
}

void clear_buffer () {
    cin.clear();
    string dummy;
    getline(cin, dummy);
}

void play () {
    initializer();

    std::random_device rd;
    std::default_random_engine engine(rd());
    std::uniform_int_distribution<int> dist(0, num_caves - 1); //To call, use dist(engine) 
    std::uniform_int_distribution<int> ritochet(1, 3); //To call, use ritochet(engine)

    int arrows = 5;

    bool win = false, lose = false;

    for (; !(lose) && !(win) ;) { //Will stop if the player loses or wins

        //Using global variables otherwise it will reset each time
       
       
        //Warning message for hazards
        if (Caves[player_position].tunnel1->wumpus || Caves[player_position].tunnel2->wumpus ||
        Caves[player_position].tunnel3->wumpus ) cout << "\nI smell the wumpus\n";

        if (Caves[player_position].tunnel1->bat || Caves[player_position].tunnel2->bat || 
        Caves[player_position].tunnel3->bat) cout << "\nI hear a bat\n";

        if (Caves[player_position].tunnel1->pit || Caves[player_position].tunnel2->pit || 
        Caves[player_position].tunnel3->pit) cout << "\nI feel a breeze\n";

        
        //Now mechanics on what will happen when player moves into a hazard
        if (Caves[player_position].pit) {
            cout << "\nWhoops! You slip on some loose rocks and tumble into a bottomless pit.\nAt least you have the "
                 << "rest of your life to think about your mistake. Game Over!\n";
            lose = true;
            continue;
        }
        if (Caves[player_position].wumpus) {
            cout << "\nYou bump into something large, furry, and terrible-smelling. The Wumpus is awake, and it's hungry.\n"
                 << "CHOMP! The Wumpus ate you. Game Over!\n";
            lose = true;
            continue;
        }
        if (Caves[player_position].bat) {
            cout << "\nZAP! A Super Bat snatches you! You are relocated to room number: ";
            int relocation = dist(engine);
            player_position = relocation;
            cout << Caves[relocation].cave_number << '\n';

            //Now bat has to fly to a random position after dropping off the player
            if (player_position == bat1_position) {
                Caves[bat1_position].bat = false;
                do {
                    bat1_position = dist(engine);
                } while (bat1_position == player_position || bat1_position == wumpus_position || bat1_position == bat2_position ||
                        bat1_position == pit1_position || bat1_position == pit2_position);
                Caves[bat1_position].bat = true;
            }
            else {
                Caves[bat2_position].bat = false;
                do {
                    bat2_position = dist(engine);
                } while (bat2_position == player_position || bat2_position == wumpus_position || bat2_position == bat1_position ||
                        bat2_position == pit1_position || bat2_position == pit2_position);
                Caves[bat2_position].bat = true;
            }

            continue;
        }

        cout << "\n\nYou are in room " << Caves[player_position].cave_number << "; there are tunnels to rooms "
             << Caves[player_position].tunnel1->cave_number << ", " << Caves[player_position].tunnel2->cave_number << ", and " 
             << Caves[player_position].tunnel3->cave_number <<  "; move or shoot?\n";
        

        //For reading input, move or shoot?
        char ch1 = '\0', ch2 = '\0', ch3 = '\0' ;
        int n1 = 0, n2 = 0, n3 = 0;
       
        do {
        cin >> ch1;
        if (!cin) {
            error("Bad input\n");
            clear_buffer();
            }
        char lower = tolower(ch1);
        if (lower != 'm' && lower != 's') {
            cout << "Invalid command\n";
            clear_buffer();
            continue;
        }

        cin >> n1;
        if (!cin) {
            error("Bad input\n");
            clear_buffer();
            }
        if (n1 < 1 || n1 > num_caves) {
            cout << "Invalid position\n";
            clear_buffer();
            continue;
        }
        if (n1 != Caves[player_position].tunnel1->cave_number && n1 != Caves[player_position].tunnel2->cave_number && 
        n1 != Caves[player_position].tunnel3->cave_number) {
            cout << "This is not one of your 3 tunnels!\n";
            clear_buffer();
            continue;
        }

        if (ch1 == 'm') break; //Can move into 1 tunnel at a time only

        cin.get(ch2);
        if (!cin) {
            error("Bad input\n");
            clear_buffer();
            }
        if (isspace(ch2)) break;
        if (ch2 != '-') {
            cout << "Invalid input\n";
            clear_buffer();
            continue;
        }
        
        cin >> n2;
        if (!cin) {
            error("Bad input\n");
            clear_buffer();
            }
        if (n2 < 1 || n2 > num_caves || n2 == n1) {
            cout << "Invalid position\n";
            clear_buffer();
            continue;
        }

        cin.get(ch3);
        if (!cin) {
            error("Bad input\n");
            clear_buffer();
            }
        if (isspace(ch3)) break;
        if (ch3 != '-') {
            cout << "Invalid input\n";
            clear_buffer();
            continue;
        }

        cin >> n3;
        if (!cin) {
            error("Bad input\n");
            clear_buffer();
            }
        if (n3 < 1 || n3 > num_caves || n3 == n1 || n3 == n2) {
            cout << "Invalid position\n";
            clear_buffer();
            continue;
        }

        break; //Everything correctly

        } while (true); 

        if (ch1 == 'm' || ch1 == 'M') {
            player_position = n1 - 1;
            continue;
        }
        else { //If you miss, wumpus moves to to a random adjoining tunnel
            win = hit_wumpus(n1);
            if (win) continue;

            //else check if n2 is accessible by n1, if not, arrow goes to a random tunnel, if it hits the player, game over

            if ( n2 != 0 && (Caves[n1-1].tunnel1->cave_number == n2 || Caves[n1-1].tunnel2->cave_number == n2 || Caves[n1-1].tunnel3->cave_number == n2)) { //ie cave is accessible through n1
                win = hit_wumpus(n2);
                if (win) continue;

                if (n3 != 0 && (Caves[n2-1].tunnel1->cave_number == n3 || Caves[n2-1].tunnel2->cave_number == n3 || Caves[n2-1].tunnel3->cave_number == n3)) {
                    win = hit_wumpus(n3);
                    if (win) continue;
                }
                else {
                    //ritochet
                    int a2 = ritochet(engine);
                    if ((a2 == 1 && Caves[player_position].tunnel1->cave_number == n2) || (a2 == 3 && Caves[player_position].tunnel3->cave_number == n2) || (a2 == 2 && Caves[player_position].cave_number == n2)) {
                        goto ritochet1;
                    }
                     else if (a2 == 1 && Caves[n1-1].tunnel1->cave_number != n2) {
                    win = hit_wumpus(Caves[player_position].tunnel1->cave_number);
                    if (win) continue;

                     }
                    else if (a2 == 2 && Caves[n1-1].tunnel2->cave_number != n2){
                    win = hit_wumpus(Caves[player_position].tunnel2->cave_number);
                    if (win) continue;
                     }
                    else {
                    win = hit_wumpus(Caves[player_position].tunnel3->cave_number);
                    if (win) continue;
                     }

                    }
            }
            else {
                //ritochet
                ritochet1:
                int a1 = ritochet(engine);
                if ((a1 == 1 && Caves[player_position].tunnel1->cave_number == n1) || (a1 == 3 && Caves[player_position].tunnel3->cave_number == n1) || (a1 == 2 && Caves[player_position].cave_number == n1)) {
                    cout << "What goes around comes around. Your arrow ricochets through the cavern and hits you square in the back.\n"
                         << "At least we know your bow has great range? Game Over\n";
                    lose = true;
                    continue;
                }
                else if (a1 == 1 && Caves[player_position].tunnel1->cave_number != n1) {
                    win = hit_wumpus(Caves[player_position].tunnel1->cave_number);
                    if (win) continue;

                }
                else if (a1 == 2 && Caves[player_position].tunnel2->cave_number != n1){
                    win = hit_wumpus(Caves[player_position].tunnel2->cave_number);
                    if (win) continue;
                }
                else {
                    win = hit_wumpus(Caves[player_position].tunnel3->cave_number);
                    if (win) continue;
                }
            }

            arrows--;
            cout << "You have " << arrows << " arrows left\n"; //If shoot
            int z = ritochet(engine);
            if (z == 1) {
                Caves[wumpus_position].wumpus = false;
                wumpus_position = Caves[wumpus_position].tunnel1->cave_number - 1;
                Caves[wumpus_position].wumpus = true;
            }
            else if (z == 2) {
                Caves[wumpus_position].wumpus = false;
                wumpus_position = Caves[wumpus_position].tunnel2->cave_number - 1;
                Caves[wumpus_position].wumpus = true;
            }
            else {
                Caves[wumpus_position].wumpus = false;
                wumpus_position = Caves[wumpus_position].tunnel3->cave_number - 1;
                Caves[wumpus_position].wumpus = true;
            }
        }
        

        if (arrows == 0) {
            cout << "You've shot your last arrow. Time to try reasoning with the Wumpus? No, that won't work.\n" 
                 << "You are going to be eaten. Game Over!\n";
            lose = true;
            continue;
        }
    }

}

void print_instructions () {
    cout << "=========================================================\n"
         << "                 WELCOME TO HUNT THE WUMPUS              \n"
         << "=========================================================\n"
         << "You are in a pitch-black cave consisting of 20 rooms.\n"
         << "Your mission: Find and slay the Wumpus!\n"
         << "\n"
         << "THE HAZARDS:\n"
         << " 1. The Wumpus: If you smell a terrible stench, it is near.\n"
         << "    Walk into its room, and it eats you!\n"
         << " 2. Bottomless Pits: If you feel a breeze, a pit is nearby.\n"
         << "    Fall in, and it's Game Over.\n"
         << " 3. Super Bats: If you hear flapping, bats are nearby.\n"
         << "    They will snatch you and drop you in a random room.\n"
         << "\n"
         << "HOW TO PLAY:\n"
         << " Each turn, you are told your room and the 3 connecting tunnels.\n"
         << " - To MOVE, type 'm' followed by a room number (e.g., m 13).\n"
         << " - To SHOOT, type 's' followed by up to 3 rooms (e.g., s 13-4-3).\n"
         << "\n"
         << "SHOOTING DETAILS:\n"
         << " - You only have 5 arrows. If you run out, you lose.\n"
         << " - An arrow flies through the rooms you specify.\n"
         << " - If you miss, the Wumpus wakes up and moves to an adjacent room.\n"
         << " - If he wanders into your room... CHOMP!\n"
         << "=========================================================\n\n";
}

int main () 
try {
    print_instructions();
    play();

}
catch (std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}

/*
// Old code, trying to generate a random dodecahedron structure, but that almost certainly result in an infinite loop due to deadlocks

    for (int i = 0; i < num_caves; i++) {
        //Choose 3 random positions, they should NOT be the same as current, they should not overlap
        //On getting a cave, we will individually check its caves, and return whichever we get first
        //Ie if t1 free, break loop, put position as 1, and so on
        //So we will need 3 variables, to identify which tunnel is available
     
        //First we need to check if tunnels are already allocated or not

        int num_tunnels = 0; //Number of tunnels which need a route to point to

        //Also need to know which tunnel is free
        bool t1_free = false, t2_free = false, t3_free = false;
        if (Caves[i].tunnel1 == nullptr) {num_tunnels++; t1_free = true;}
        if (Caves[i].tunnel2 == nullptr) {num_tunnels++; t2_free = true;}
        if (Caves[i].tunnel3 == nullptr) {num_tunnels++; t3_free = true;}

       
        for (int v = 0; v < num_tunnels; ) { //Will add v only if valid position is found.
            int tunnel_position = -1; //For each tunnel, the joining tunnel will have 3 options, if so, which one
            
            //Also need to make sure we don't have more than 1 tunnel to same cave
            int position = dist(engine); //Get random value from engine
/
            if (position == i) continue; //Can't have tunnel to current cave

            //Now checking if the tunnel already has a connection to one of ours
            if (Caves[i].tunnel1 != nullptr && Caves[i].tunnel1->cave_number == position + 1) continue; //Cave number is position + 1
            if (Caves[i].tunnel2 != nullptr && Caves[i].tunnel2->cave_number == position + 1) continue;
            if (Caves[i].tunnel3 != nullptr && Caves[i].tunnel3->cave_number == position + 1) continue; 

            //Now find which tunnel is free 
            if (Caves[position].tunnel1 == nullptr) tunnel_position = 1;
            else if (Caves[position].tunnel2 == nullptr) tunnel_position = 2;
            else if (Caves[position].tunnel3 == nullptr) tunnel_position = 3;
            else continue; //If No tunnel is free, then check another position

            

            //Make the target cave point to current cave
            if (tunnel_position == 1) { 
                    Caves[position].tunnel1 = &Caves[i];
                }
            else if (tunnel_position == 2) {
                    Caves[position].tunnel2 = &Caves[i];
                }
            else {
                    Caves[position].tunnel3 = &Caves[i];
            }

            //Now make the current cave point to target cave
            if (t1_free) { 
                Caves[i].tunnel1 = &Caves[position]; //or Caves + position, Make the tunnel point to another specified tunnel
                v++;
                t1_free = false;
                continue; //Done, now head on to next
            }
            else if (t2_free) {
                Caves[i].tunnel2 = &Caves[position];
                v++;
                t2_free = false;
                continue;
            }
            else if (t3_free) {
                Caves[i].tunnel3 = &Caves[position];
                v++;
                t3_free = false;
                continue;
            }
            
           
        }
    }


*/