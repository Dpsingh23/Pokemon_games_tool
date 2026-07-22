#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>
#include <vector>

using namespace std;

// Defining Pokemons

struct Pokemon {

    int id;
    string name;
    string type;
    string second_type;
    int tot_stats;
    int health;
    int attack;
    int defense;
    int sp_attack;
    int sp_defense;
    int speed;
    int gen;
    bool legendary;

};

// A Factory function to create multiple pokemons using data

Pokemon createPokemon( int idt , string namet , string typet , string second_typet ,int tot_statst , int healtht ,
     int attackt , int defenset , int sp_attackt , int sp_defenset , int speedt , int gent , bool legendaryt)
{
    Pokemon temp;
    temp.id = idt;
    temp.name = namet;
    temp.type = typet;
    temp.second_type = second_typet;
    temp.tot_stats = tot_statst;      
    temp.health = healtht;
    temp.attack = attackt;
    temp.defense = defenset;
    temp.sp_attack = sp_attackt;
    temp.sp_defense = sp_defenset;
    temp.speed = speedt;
    temp.gen = gent;
    temp.legendary = legendaryt;

    return temp;
};

// Helper Function to identify if a string is purely Integer or not

bool isInt(const string & str) 
{
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(c)) return false;
    }

    return true;
};


//  POKEDEX STRUCT Defined all the function here

struct Pokedex {

    unordered_map <string , Pokemon> PokedexByname;
    unordered_map <int , Pokemon> PokedexByid;

    unordered_map<string, unordered_map<string, float>> typechart;
    vector<string> deftype;

    // 1. FILE LOADING LOGIC
    bool loadData() {

        int i;//-----------------> Index
        string n;//--------------> name 
        string t;//--------------> Type
        string st;//-------------> second type
        int ts;//----------------> total stats
        int h;//-----------------> health
        int a;//-----------------> attack
        int d;//-----------------> defense
        int sa;//----------------> special attack
        int sd;//----------------> special defense
        int s;//-----------------> speed
        int g;//-----------------> generation
        bool l;//----------------> Legendary

        string attype;// a helper variable for type calculation

        // Loading Comma Seperated Value charts that contain pokemons and type matchup data
        ifstream pokemons("pokemon.csv");
        ifstream Chart ("Type_chart.csv");

        // Getting data from chart and putting them into usable variables then using the variables to Load whole data into the program
        if (pokemons.is_open()) 
        {
            cout<<"File opened successfully!"<<endl;
            string line;
            getline(pokemons, line);

            while (getline(pokemons, line)) 
            {
                stringstream ss(line);
                string cell;

                getline(ss, cell, ','); 
                i = stoi(cell); 
                getline(ss, cell, ','); 
                n = cell;
                getline(ss, cell, ','); 
                t = cell;
                getline(ss, cell, ','); 
                st = cell;
                getline(ss, cell, ','); 
                ts = stoi(cell);
                getline(ss, cell, ','); 
                h = stoi(cell); 
                getline(ss, cell, ','); 
                a = stoi(cell); 
                getline(ss, cell, ','); 
                d = stoi(cell); 
                getline(ss, cell, ','); 
                sa = stoi(cell); 
                getline(ss, cell, ','); 
                sd = stoi(cell); 
                getline(ss, cell, ','); 
                s = stoi(cell); 
                getline(ss, cell, ','); 
                g = stoi(cell); 
                getline(ss, cell, ','); 
                l = (cell == "True");


                Pokemon p = createPokemon(i , n , t , st , ts , h , a , d , sa , sd , s , g , l);
                PokedexByname[n] = p;
                PokedexByid[i] = p;
            }
        }


        else 
        {
            cout << "ERROR: Could not find or open the file." << endl;
            return false;
        }


        if (Chart.is_open())
        {
            string line1;
            string cell;
            getline(Chart , line1);

            stringstream ss(line1);
            getline(ss, cell, ',');

            while (getline(ss, cell , ','))
            {
                deftype.push_back(cell);
            }
            
            while (getline(Chart , line1))
            {
                stringstream ss2(line1); // Renamed inner stream to ss2 to avoid confusion
                getline(ss2, cell , ',');
                attype = cell ;
                int attyIndex = 0;

                while (getline(ss2, cell ,','))
                {
                    typechart[attype][deftype[attyIndex]] = stof(cell);
                    ++attyIndex;
                }
            }
        }

        cout<<"Successfully loaded data into Pokedex!"<<endl;
        cout<<"Successfully loaded Pokemon Types into Pokedex!"<<endl;
        return true;
    }

    // 2. SEARCH LOGIC
    void searchPokemon(string binput) {
        int searchid;
        
        if (isInt(binput))
        {
            searchid = stoi(binput);

            if (PokedexByid.count(searchid) > 0) 
            {
                cout<<"Found "<< PokedexByid[searchid].name<<"!"<<endl;
                cout<<"Index: "<<PokedexByid[searchid].id<<endl;
                cout<<"Name: "<<PokedexByid[searchid].name<<endl;
                cout<<"Type: "<<PokedexByid[searchid].type<<endl;
                cout<<"Second Type: "<<PokedexByid[searchid].second_type<<endl;
                cout<<"Total Stats: "<<PokedexByid[searchid].tot_stats<<endl;
                cout<<"Health: "<<PokedexByid[searchid].health<<endl;
                cout<<"Attack: "<<PokedexByid[searchid].attack<<endl;
                cout<<"Defense: "<<PokedexByid[searchid].defense<<endl;
                cout<<"Special Attack: "<<PokedexByid[searchid].sp_attack<<endl;
                cout<<"Special Defense: "<<PokedexByid[searchid].sp_defense<<endl;
                cout<<"Speed: "<<PokedexByid[searchid].speed<<endl;
                cout<<"Generation: "<<PokedexByid[searchid].gen<<endl;
                cout<<"Legendary: "<<PokedexByid[searchid].legendary<<endl;
            }

            else
            {
                cout << "Error: Pokedex ID not found." << endl;
            }

        }

        else
        {
            if (PokedexByname.count(binput) > 0) 
            {
                cout<<"Found "<< PokedexByname[binput].id<<"!"<<endl;
                cout<<"Index: "<<PokedexByname[binput].id<<endl;
                cout<<"Name: "<<PokedexByname[binput].name<<endl;
                cout<<"Type: "<<PokedexByname[binput].type<<endl;
                cout<<"Second Type: "<<PokedexByname[binput].second_type<<endl;
                cout<<"Total Stats: "<<PokedexByname[binput].tot_stats<<endl;
                cout<<"Health: "<<PokedexByname[binput].health<<endl;
                cout<<"Attack: "<<PokedexByname[binput].attack<<endl;
                cout<<"Defense: "<<PokedexByname[binput].defense<<endl;
                cout<<"Special Attack: "<<PokedexByname[binput].sp_attack<<endl;
                cout<<"Special Defense: "<<PokedexByname[binput].sp_defense<<endl;
                cout<<"Speed: "<<PokedexByname[binput].speed<<endl;
                cout<<"Generation: "<<PokedexByname[binput].gen<<endl;
                cout<<"Legendary: "<<PokedexByname[binput].legendary<<endl;
            }

            
            else
            {
                cout << "Error: Pokemon "<<binput<<" not found in database." << endl;
            }

        }

    }

    // Type match calculator

    void calculateMatchup(string attcktype, string defendingtype, string defendingtypetwo) {
        if (defendingtypetwo == "NO")
        {
            cout<<attcktype<<" VS "<<defendingtype<<" Multiplier is: "<<typechart[attcktype][defendingtype]<<endl;
        }

        else
        {
            float multi1 = typechart[attcktype][defendingtype];
            float multi2 = typechart[attcktype][defendingtypetwo];
            cout<<attcktype<<" VS "<<defendingtype<<"/"<<defendingtypetwo<<" Multiplier is: "<<multi1*multi2<<endl;
        }
    }
};


int main()
{
    // Loading all the logic into Program
    Pokedex myDex;
    myDex.loadData();

    bool isRunning = true;

    
    while (isRunning)
    {
       
        break; 
    }

    return 0;
}