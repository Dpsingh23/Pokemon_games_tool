#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>
#include <vector>
#include <raylib.h>
#include <algorithm>
#include <cmath>
#include <tuple>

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
    int catch_rate;
    string ability;
    string second_ability;
    int baserating;
    int evo_level;
};

// A Factory function to create multiple pokemons using data

Pokemon createPokemon( int idt , string namet , string typet , string second_typet ,int tot_statst , int healtht 
    ,int attackt , int defenset , int sp_attackt , int sp_defenset , int speedt , int gent , bool legendaryt , int catch_ratet , string abilityt
    ,string second_abilityt , int baseratingt , int evo_levelt)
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
    temp.catch_rate = catch_ratet;
    temp.ability = abilityt;
    temp.second_ability = second_abilityt;
    temp.baserating = baseratingt;
    temp.evo_level = evo_levelt;

    return temp;
};


struct Moves {

    int id;
    string name;
    string type;
    string category;
    int power;
    int accuracy;
    int pp;
    float rating;
    int priority;
 
    void searchMove(string);
};


Moves createmove(int idte , string namete , string typete , string categoryte , int powerte , int accuracyte , int ppte , float ratingte ,
     int priorityte)
{

 Moves temp;

    temp.id = idte;
    temp.name = namete;
    temp.type = typete;
    temp.category = categoryte;      
    temp.power = powerte;
    temp.accuracy = accuracyte;
    temp.pp = ppte;
    temp.rating = ratingte;
    temp.priority = priorityte;

    return temp;

};


struct Movesets {

    int pid;
    int mid;
    string learn_methord;
    int level;

};

Movesets createmoveset(int pidt , int midt , string learn_methordt , int levelt)
{
    Movesets temp;

    temp.pid = pidt;
    temp.mid = midt;
    temp.learn_methord = learn_methordt;
    temp.level = levelt;
    return temp;
};


struct Pokeballs {

int ball_id;
string ball_name;
string effect_type;
float base_multi;
float conditional_multi;
string condition;

};

Pokeballs createpokeballs(int ball_idt , string ball_namet , string effect_typet , float base_multit ,
    float conditional_multit , string conditiont)
{
    Pokeballs temp;

    temp.ball_id = ball_idt;
    temp.ball_name = ball_namet;
    temp.effect_type = effect_typet;
    temp.base_multi = base_multit;
    temp.conditional_multi = conditional_multit;
    temp.condition = conditiont;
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

    unordered_map <int , Pokemon> PokedexByid;
    unordered_map <string , Pokemon> PokedexByname;
    unordered_map<string ,vector<int>> PokedexBytype;


    // 1. FILE LOADING LOGIC
    bool loadData() {

        int i;//-----------------> Index variable for pokemons
        string n;//--------------> name string for pokemons
        string t;//--------------> Type string for pokemons
        string st;//-------------> second string type for pokemons
        int ts;//----------------> total variable stats for pokemons
        int h;//-----------------> health variable for pokemons
        int a;//-----------------> attack variable for pokemons
        int d;//-----------------> defense variable for pokemons
        int sa;//----------------> special variable attack for pokemons
        int sd;//----------------> special variable defense for pokemons
        int s;//-----------------> speed variable for pokemons
        int g;//-----------------> generation variable for pokemons
        bool l;//----------------> Legendary bool for pokemons
        int c;//-----------------> catch rate variable for pokemons
        string ab;//-------------> ability string for pokemons
        string sab;//------------> second ability string for pokemons
        int br;//----------------> base rating variable for pokemons
        int el;//----------------> evolution level variable for pokemons

        // Loading Comma Seperated Value charts that contain pokemons and type matchup data
        ifstream pokemons("pokemon.csv");


        // Getting data from chart and putting them into usable variables then using the variables to Load whole data into the program
        if (pokemons.is_open()) 
        {
            cout<<"Pokemon File opened successfully!"<<endl;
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
                getline(ss, cell, ','); 
                c = stoi(cell); 
                getline(ss, cell, ','); 
                ab = cell; 
                getline(ss, cell, ','); 
                sab = cell; 
                getline(ss, cell, ','); 
                br = stof(cell); 
                getline(ss, cell, ','); 
                el = stof(cell); 


                Pokemon p = createPokemon(i , n , t , st , ts , h , a , d , sa , sd , s , g , l , c , ab , sab , br , el);
                PokedexByname[n] = p;
                PokedexByid[i] = p;
                PokedexBytype[t].push_back(i);

                if (!st.empty() && st != "None")
                {
                    PokedexBytype[st].push_back(i);
                }
            }
        }
        else 
        {
            cout << "ERROR: Could not find or open the Pokemon.csv file." << endl;
            return false;
        }
        return true;
    }


    //  SEARCH LOGIC
    vector<int> searchPokemon(string ainput) 
    {
        int PMsearchid;
        vector<int> pkids;
        
        if (isInt(ainput))
        {
            PMsearchid = stoi(ainput);
        }

        else
        {
            if (PokedexByname.count(ainput) > 0)
            {
                PMsearchid = PokedexByname[ainput].id;
            }
            
            else
            {
                if (PokedexBytype.count(ainput) > 0)
                {
                    return PokedexBytype[ainput];
                }
                
                else
                {
                cout<<"Pokemon with name "<<ainput<<" not found!"<<endl;
                return pkids;
                }
            }
        }
        

            if (PokedexByid.count(PMsearchid) > 0) 
            {
                cout<<"Found "<< PokedexByid[PMsearchid].name<<"!"<<endl;
                cout<<"Index: "<<PokedexByid[PMsearchid].id<<endl;
                cout<<"Name: "<<PokedexByid[PMsearchid].name<<endl;
                cout<<"Type: "<<PokedexByid[PMsearchid].type<<endl;
                cout<<"Second Type: "<<PokedexByid[PMsearchid].second_type<<endl;
                cout<<"Total Stats: "<<PokedexByid[PMsearchid].tot_stats<<endl;
                cout<<"Health: "<<PokedexByid[PMsearchid].health<<endl;
                cout<<"Attack: "<<PokedexByid[PMsearchid].attack<<endl;
                cout<<"Defense: "<<PokedexByid[PMsearchid].defense<<endl;
                cout<<"Special Attack: "<<PokedexByid[PMsearchid].sp_attack<<endl;
                cout<<"Special Defense: "<<PokedexByid[PMsearchid].sp_defense<<endl;
                cout<<"Speed: "<<PokedexByid[PMsearchid].speed<<endl;
                cout<<"Generation: "<<PokedexByid[PMsearchid].gen<<endl;
                cout<<"Legendary: "<<PokedexByid[PMsearchid].legendary<<endl;
                cout<<"Catch Rate: "<<PokedexByid[PMsearchid].catch_rate<<endl;
                cout<<"Ability: "<<PokedexByid[PMsearchid].ability<<endl;
                cout<<"Second Ability: "<<PokedexByid[PMsearchid].second_ability<<endl;
                if(PokedexByid[PMsearchid].evo_level != 0){
                cout<<"Evolution: "<<PokedexByid[PMsearchid].evo_level<<endl;
                }
                else{
                cout<<"Evolution: None"<<endl;
                }
            }

            else
            {
                cout << "Error: Pokedex ID not found." << endl;
            }

    return pkids;
    }

};

struct Pokeset {

    unordered_map<string, unordered_map<string, float>> typechart;
    vector<string> deftype;

    unordered_map <string , Moves> movesByname;
    unordered_map <int , Moves> movesByid;

    unordered_map <string , vector<Movesets>> movesetBypokename;
    unordered_map <int , vector<Movesets>> movesetBypokeid;

    unordered_map <string , Pokeballs> pokeballsByname;
    unordered_map <int , Pokeballs> pokeballsByid;

    bool loadData()
    {

        int mi;//-----------------> Index variable for moves
        string mn;//--------------> String for name in moves
        string mt;//--------------> String for Type in moves
        string mc;//--------------> String for category in moves
        int ma;//-----------------> accuracy variable for moves
        int mp;//-----------------> power variable for moves
        int mpp;//----------------> PP variable for moves
        int mr;//-----------------> Rating variable for moves
        int pr;

        int pi;//-----------------> pokemonIndex variable for movesets
        int im;//-----------------> Index variable for moves in movesets
        string lm;//--------------> String for learn meathod in movesets  
        int le;//-----------------> Level variable for moveset

        int bi;//-----------------> Ball Index variable for pokeballs
        string bn;//--------------> String for ball name in pokeballs
        string et;//--------------> String for effect Type in pokeballs
        float bm;//---------------> Base multi varible for pokeballs
        float cm;//---------------> Conditional multi variable for pokeballs
        string c;//---------------> String for condition in pokeballs

        string attype;// a helper variable for type calculation

        ifstream Chart ("Type_chart.csv");
        ifstream moves ("moves.csv");
        ifstream moveset ("pokemon_movesets.csv");
        ifstream balls ("pokeballs.csv");


    // Getting data from chart and putting them into usable variables then using the variables to Load whole data into the program

        if (moves.is_open()) 
        {
            cout<<"Move.csv opend succesfully"<<endl;
            string line;
            getline(moves, line);

            while (getline(moves, line)) 
            {
                stringstream ss(line);
                string cell;

                getline(ss, cell, ','); 
                mi = stoi(cell); 
                getline(ss, cell, ','); 
                mn = cell;
                getline(ss, cell, ','); 
                mt = cell;
                getline(ss, cell, ','); 
                mc = cell;
                getline(ss, cell, ','); 
                mp = stoi(cell);
                getline(ss, cell, ','); 
                ma = stoi(cell); 
                getline(ss, cell, ','); 
                mpp = stoi(cell);
                getline(ss, cell, ','); 
                mr = stof(cell);
                getline(ss, cell, ','); 
                pr = stoi(cell);

                Moves m = createmove(mi , mn , mt , mc , mp , ma , mpp , mr , pr);
                movesByname[mn] = m;
                movesByid[mi] = m;
            }
        }


        else 
        {
            cout << "ERROR: Could not find or open the moves.csv file." << endl;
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
                stringstream ss2(line1); // renamed inner stream to ss2 to avoid confusion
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

        if (moveset.is_open())
        {
            cout<<"Moveset file successfully opened"<<endl;

            string line2;
            getline(moveset , line2);
            
            while (getline(moveset , line2))
            {
                stringstream ss(line2);
                string cell;

                getline(ss, cell, ','); 
                pi = stoi(cell); 

                getline(ss, cell, ','); 
                im = stoi(cell); 

                getline(ss, cell, ','); 
                lm = cell; 

                getline(ss, cell, ','); 
                le = stoi(cell); 

                Movesets ms = createmoveset(pi , im , lm , le);
                movesetBypokeid[pi].push_back(ms);
            }
            
        }


        if (balls.is_open())
        {
            cout<<"Pokeball.csv succesfully opened"<<endl;
            string line3;
            getline(balls , line3);

            while (getline(balls , line3))
            {
                stringstream ss(line3);
                string cell;

                getline(ss , cell , ',');
                bi = stoi(cell);
                getline(ss , cell , ',');
                bn = cell;
                getline(ss , cell , ',');
                et = cell;
                getline(ss , cell , ',');
                bm = stof(cell);
                getline(ss , cell , ',');
                cm = stof(cell);
                getline(ss , cell , ',');
                c = cell;

                Pokeballs ball = createpokeballs(bi , bn , et , bm , cm , c);
                pokeballsByid[bi] = ball;                
                pokeballsByname[bn] = ball;

            }

        }
        

        cout<<"Successfully loaded data into Pokedex!"<<endl;
        cout<<"Successfully loaded Pokemon Types into Pokeset!"<<endl;
        cout<<"Successfully loaded Pokemons Move into Pokeset!"<<endl;
        cout<<"Successfully loaded Pokemon Movesets into Pokeset!"<<endl;
        cout<<"Successfully loaded Pokeball data into Pokeset!"<<endl;

        return true;

    }

// Move search function
void searchMove(string binput){

    int MVsearchid;

    if(isInt(binput))
    {
        MVsearchid = stoi(binput);
    }

    else
    {
        if (movesByname.count(binput) > 0)
        {
            MVsearchid = movesByname[binput].id;
        }
        
        else
        {
            cout<<"move with name "<<binput<<" not found!"<<endl;
            return;
        }
    }

    if(movesByid.count(MVsearchid) > 0)
    {
     cout<<"Found "<< movesByid[MVsearchid].name<<"!"<<endl;
     cout<<"Index: "<<movesByid[MVsearchid].id<<endl;
     cout<<"Name: "<<movesByid[MVsearchid].name<<endl;
     cout<<"Type: "<<movesByid[MVsearchid].type<<endl;
     cout<<"Category: "<<movesByid[MVsearchid].category<<endl;
     cout<<"Power: "<<movesByid[MVsearchid].power<<endl;
     cout<<"Accuracy: "<<movesByid[MVsearchid].accuracy<<endl;
     cout<<"PP: "<<movesByid[MVsearchid].pp<<endl;
     cout<<"Rating: "<<movesByid[MVsearchid].rating<<endl;
    }

    else
    {
        cout<<"Error: Move id : "<<MVsearchid<<" not found !"<<endl;
    }

}
// Type match calculator this is absolute dogshit ai sloppy toppy trash i will not even delete this shit just because it is so bad and useless

    //     void calculateMatchup(string attcktype, string defendingtype, string defendingtypetwo) {
    //     if (defendingtypetwo == "NO")
    //     {
    //         cout<<attcktype<<" VS "<<defendingtype<<" Multiplier is: "<<typechart[attcktype][defendingtype]<<endl;
    //     }

    //     else
    //     {
    //         float multi1 = typechart[attcktype][defendingtype];
    //         float multi2 = typechart[attcktype][defendingtypetwo];
    //         cout<<attcktype<<" VS "<<defendingtype<<"/"<<defendingtypetwo<<" Multiplier is: "<<multi1*multi2<<endl;
    //     }
    // }
    // better and improved virsion in the brain struct
void searchball(string finput)
{
    int searchballID;

    if (isInt(finput))
    {
        searchballID = stoi(finput);
    }

    else
    {
        if (pokeballsByname.count(finput) > 0)
        {
            searchballID = pokeballsByname[finput].ball_id;
        }
        
        else
        {
            cout<<"Pokemon with name "<<finput<<" not found!"<<endl;
            return;
        }
    }

    if (pokeballsByid.count(searchballID) > 0)
    {
        cout<<"Found :"<<searchballID<<"!"<<endl;
        cout<<"Ball ID :"<<pokeballsByid[searchballID].ball_id<<endl;
        cout<<"Ball Name :"<<pokeballsByid[searchballID].ball_name<<endl;
        cout<<"Effect Type :"<<pokeballsByid[searchballID].effect_type<<endl;
        cout<<"Ball Multiplyer :"<<pokeballsByid[searchballID].base_multi<<endl;
        cout<<"Ball Conditional Multiplyer :"<<pokeballsByid[searchballID].conditional_multi<<endl;
        cout<<"Ball Condition :"<<pokeballsByid[searchballID].condition<<endl;

    }

    else
    {
        cout<<"Pokeball with ID: "<<searchballID<<" not found!"<<endl;
    }
  };
};


struct Brain {

    Pokedex dex;
    Pokeset set;

    bool init() {
    return dex.loadData() && set.loadData();
    }


struct scoredmove 
{
    float score;
    Moves move;
    int level_learned;
};


void printmoveset(string cinput)
{
    int searchPokeid;

    if (isInt(cinput))
    {
        searchPokeid = stoi(cinput);
    }

    else
    {
        if (dex.PokedexByname.count(cinput) > 0)
        {
            searchPokeid = dex.PokedexByname[cinput].id;
        }
        
        else
        {
            cout<<"Pokemon with name "<<cinput<<" not found!"<<endl;
            return;
        }
    }

    if (set.movesetBypokeid.count(searchPokeid) > 0)
    {
        cout<<"The moveset for the pokemon with ID: "<<searchPokeid<<":"<<endl;
    
        for ( Movesets ms : set.movesetBypokeid[searchPokeid])
        {
            int moveID = ms.mid;

            if (set.movesByid.count(moveID) > 0)
            {
                Moves aMove = set.movesByid[moveID];

                cout<<"The Pokemon with ID: "<<searchPokeid<<" Can learn "<<aMove.name<<" at "<<ms.level<<" By "<<ms.learn_methord<<endl;
                cout<<"Move Info :"<<endl;

                cout<<"Name :"<<aMove.name<<endl;
                cout<<"Move Type :"<<aMove.type<<endl;
                cout<<"Move Category :"<<aMove.category<<endl;
                cout<<"Move Power :"<<aMove.power<<endl;
                cout<<"Move Accuracy :"<<aMove.accuracy<<endl;
                cout<<"Move PP :"<<aMove.pp<<endl;
                cout<<"Move Rating : "<<aMove.rating<<endl;
            }
            
        }
        
    }
    
    else
    {
        cout<<"No moves found for Pokemon with ID "<<searchPokeid<<endl;
    }
};


unordered_map<string , float> pokemon_typematchup_calc(string pokename)
{
  int pokid = -1;
  bool found_type = false;
  string ty1;
  string ty2;
  string ab1;
  string ab2;
  unordered_map<string, float> results;

  
  // getting the types of the pokemon user put in
  if (isInt(pokename))
  {
    pokid = stoi(pokename);
  }

  else
  {
    if (dex.PokedexByname.count(pokename) > 0)
    {
      pokid = dex.PokedexByname[pokename].id;
    }
    
    else
    {
      for (string atk_type : set.deftype)
      {
        if (pokename == atk_type)
        {
            ty1 = pokename;
            found_type = true;
        }
      }

      if(found_type == false)
      {
      cout<<"Pokemon with name "<<pokename<<" not found!"<<endl;
      return results;
      }
    }
  }

    if (dex.PokedexByid.count(pokid) > 0)
    {
        ty1 = dex.PokedexByid[pokid].type;
        ty2 = dex.PokedexByid[pokid].second_type;
        ab1= dex.PokedexByid[pokid].ability;
        ab2= dex.PokedexByid[pokid].second_ability;
    }

  
for (string atk_type : set.deftype)
{
  float m1 = set.typechart[atk_type][ty1];
  float m2 = 1.0f;

    if (ty2 != "None" && !ty2.empty()) 
    {
      m2 = set.typechart[atk_type][ty2];
    }

  float poke_multi = m1*m2;

if (!ab1.empty())
{
   if (ab1 == "Levitate" && atk_type == "Ground" || ab2 == "Levitate" && atk_type == "Ground")
   {
    poke_multi= poke_multi*0;
   }

   else if (ab1 == "Water Absorb" && atk_type == "Water"|| ab2 == "Water Absorb" && atk_type == "Water"||
     ab1 == "Dry Skin" && atk_type == "Water"|| ab2 == "Dry Skin" && atk_type == "Water")
   {
    poke_multi= poke_multi*0;
   }

   else if (ab1 == "Volt Absorb" && atk_type == "Electric" || ab2 == "Volt Absorb" && atk_type == "Electric" 
    || ab1 == "Motor Drive" && atk_type == "Electric" || ab2 == "Motor Drive" && atk_type == "Electric")
   {
    poke_multi= poke_multi*0;
   }
   
   else if (ab1 == "Flash Fire" && atk_type == "Fire" || ab2 == "Flash Fire" && atk_type == "Fire")
   {
    poke_multi= poke_multi*0;
   }
}

   results[atk_type] = poke_multi;
}


return results;
  
};

 void print_pokematchup(string pokname){

    string attack_type;
    float multi;
    unordered_map<string , float> result;
    vector<string> quad_weak; //💀
    vector<string> weak; //😨
    vector<string> resist;//🛡️
    vector<string> quad_resist;//💪
    vector<string> immune;//🗿

    result = pokemon_typematchup_calc(pokname); // loading the result of the matchup calc in new useable map

    for (auto const& pair : result)
    {
        attack_type = pair.first;
        multi = pair.second;

        if (multi == 0.0f)
        {
         immune.push_back(attack_type);
        }
        
        else if (multi <= 0.26f)
        {
         quad_resist.push_back(attack_type);
        }

        else if (multi <= 0.6f)
        {
         resist.push_back(attack_type);
        }
     
        else if (multi >= 3.9f)
        {
        quad_weak.push_back(attack_type);
        }

        else if (multi >= 1.9f)
        {
         weak.push_back(attack_type);
        }

    }
    
    if (!quad_weak.empty())
   {
    cout << "Quad Weaknesses 💀(4x): ";

    for (string t : quad_weak)
    {
        cout<<t<<endl;
    }

    cout<<endl;
   }

   if (!weak.empty())
   {
    cout << "Weaknesses 😨(2x): ";

    for (string t : weak)
    {
        cout<<t<<endl;
    }

    cout<<endl;
   }

   if (!resist.empty())
   {
    cout << "resistant 🛡️(0.5x): ";

    for (string t : resist)
    {
        cout<<t<<endl;
    }

    cout<<endl;
   }

   if (!quad_resist.empty())
   {
    cout << "Quad resistant 💪(0.25x): ";

    for (string t : quad_resist)
    {
        cout<<t<<endl;
    }

    cout<<endl;
   }

   if (!immune.empty())
   {
    cout << "Immune 🗿(0x): ";

    for (string t : immune)
    {
        cout<<t<<endl;
    }

    cout<<endl;
   }

  };



tuple<vector<scoredmove> ,vector<scoredmove> ,vector<scoredmove>>  findbestmoveset(string dinput ,int lcap)
{
    int pokeid;
    string l = "Level";
    string t = "TM/HM";
    vector<scoredmove> candidatePool;
    vector<scoredmove> finalFour;
    vector<scoredmove> tm_hm_reco;
    string movename;
    float rating;

    if (lcap == 0)
    {
        lcap = 100;
    }
    
    if (isInt(dinput))
    {
        pokeid = stoi(dinput);
    }

    else {
            if (dex.PokedexByname.count(dinput) > 0) {
                pokeid = dex.PokedexByname[dinput].id; // geting the id from the name!
            }
            else {
                cout << "Pokemon " << dinput << " not found!" << endl;
                return make_tuple(candidatePool, finalFour , tm_hm_reco);
            }
        }

    if (set.movesetBypokeid.count(pokeid) > 0  &&  dex.PokedexByid.count(pokeid) > 0)
    {
        for ( Movesets ms : set.movesetBypokeid[pokeid])
        {
            int moveID = ms.mid;

            if (set.movesByid.count(moveID) > 0)
            {
                Moves aMove = set.movesByid[moveID];
                Pokemon aPokemon = dex.PokedexByid[pokeid];

                rating = aMove.rating;


                if(ms.level <= lcap && (ms.learn_methord == l || ms.learn_methord == t))
                {
                    if ( aPokemon.type == aMove.type || aPokemon.second_type == aMove.type)
                    {
                        rating+=30;
                    }

                    if (aPokemon.attack > aPokemon.sp_attack)
                    {
                        if (aMove.category == "Physical" )
                        {
                            rating+=30;
                        }
                    }

                    else
                    {
                        if (aMove.category == "Special" )
                        {
                            rating+=30;
                        }
                    }
              
                    if (aMove.category == "Status" && aMove.priority > 0)
                    {
                        rating+=30;
                    }
                    
                    if (aPokemon.defense+aPokemon.sp_defense >= aPokemon.attack+aPokemon.sp_attack)
                    {
                        if (aMove.power == 0 && aMove.rating > 80)
                        {
                            rating+=30;
                        }
                    }
                    
                    
                    if (ms.learn_methord == l)
                    {
                     candidatePool.push_back({rating , aMove, ms.level});
                    }

                    else
                    {
                     tm_hm_reco.push_back({rating , aMove , ms.level});
                    }
                }
            }
        }
        
    sort(candidatePool.begin(), candidatePool.end(), [](const scoredmove& a, const scoredmove& b) 
    {
    return a.score > b.score; // '>' sorts from highest to lowest
    }
   );

vector<string> usedTypes;

// --- PASS 1: Pick unique types first ---
for (scoredmove sm : candidatePool) 
{
    string moveType = sm.move.type;
    bool typeAlreadyUsed = false;

    if (finalFour.size() >= 4) break;

    // Check if we already picked a move of this type
    for (string t : usedTypes) {
        if (t == moveType) {
            typeAlreadyUsed = true;
            break;
        }
    }

    // If it's a NEW type (or a Status move), pick it!
    if (!typeAlreadyUsed || sm.move.category == "Status") {
        finalFour.push_back(sm);
        usedTypes.push_back(moveType);
    }
} 

if (finalFour.size() < 4) 
{
    for (scoredmove sm : candidatePool) 
    {
        if (finalFour.size() >= 4) break;

        // check if this move is already in our finalFour
        bool alreadyInFinal = false;
        for (scoredmove selected : finalFour) {
            if (selected.move.id == sm.move.id) {
                alreadyInFinal = true;
                break;
            }
        }
        // if not already picked apply dupe type penalty and add it
        if (!alreadyInFinal) {
            sm.score-=20; // Apply duplicate type penalty!
            finalFour.push_back(sm);
        }
       }
      }           
     }
    
return make_tuple(candidatePool ,tm_hm_reco ,finalFour);
};

void printbestmovest(string pname,int levcap)
{
    int pid;

    auto [candipool, tm_reco, final_four] = findbestmoveset(pname, levcap);

    if (isInt(pname))
    {
      pid = stoi(pname);
    }

    else
    {
        if (dex.PokedexByname.count(pname) > 0)
        {
            pid = dex.PokedexByname[pname].id;
        }
        
        else
        {
            cout<<"Pokemon with name "<<pname<<" not found!"<<endl;
            return;
        }
     
    }

    cout<<"The moves that your pokemon with ID "<<pid<<" can learn till level "<<levcap<<" are :"<<endl;

    for (int i = 0; i < candipool.size(); i++) 
    {
    cout<<"#"<<candipool[i].move.id<<"  "<<candipool[i].move.name<<" Type : "<<candipool[i].move.type
    <<" leaned at level "<<candipool[i].level_learned<< " Rating of this move for this pokemon : "<<candipool[i].score<<endl;
    }


    cout<<"The some moves that your pokemon with ID "<<pid<<" can learn with tm/hm are :"<<endl;

    for (int i = 0; i < tm_reco.size(); i++)
    {
    cout<<"#"<<tm_reco[i].move.id<<"  "<<tm_reco[i].move.name<<" Type : "<<tm_reco[i].move.type
    <<" leaned at level "<<tm_reco[i].level_learned<< " Rating of this move for this pokemon : "<<tm_reco[i].score<<endl;
    }

    
    cout<<"The best movest for your pokemon with ID "<<pid<<" till level cap "<<levcap<<"are :"<<endl;

    for (int i = 0; i < final_four.size(); i++)
    {
    cout<<"#"<<final_four[i].move.id<<"  "<<final_four[i].move.name<<" Type : "<<final_four[i].move.type
    <<" leaned at level "<<final_four[i].level_learned<< " Rating of this move for this pokemon : "<<final_four[i].score<<endl;
    }    
};

struct best_ball{
    string ball_name;
    float multi;
    string reason;
};


void best_pkball_calc (int pmid , int pkweight , bool caught , vector<Pokeballs> Pinventory, int taret_level 
    , int self_level , int turns , bool night)
{
    string pkspec;
    string pktype;
    string pktype2;
    int pkspeed;
    bool pklegendary;

    string bestball;
    float cbestmulti;

    vector<best_ball> candidatepool2;
    vector<best_ball> topthree;
    vector<string> usedballs;

    if (dex.PokedexByid.count(pmid) > 0)
    {
        pkspec = dex.PokedexByid[pmid].name;
        pktype = dex.PokedexByid[pmid].type;
        pktype2 = dex.PokedexByid[pmid].second_type;
        pkspeed = dex.PokedexByid[pmid].speed;
        pklegendary = dex.PokedexByid[pmid].legendary;
    }

    
    if (Pinventory.size() <= 0)
    {
        cout<<"You are broke. Good luck defeating that pokemon"<<endl;
    }

    else
    {
        for (Pokeballs pb : Pinventory)
        {
            string cball = pb.ball_name;
            string condition = pb.condition;
            
            // 1. Start by assuming we just get the base multiplier (e.g. 1.0x)
            float current_multi = pb.base_multi; 

            // 2. Check conditions to see if we earn the conditional multiplier!
            if (cball == "Master Ball" && pklegendary == true) 
            {
                current_multi = pb.conditional_multi;
            }
            else if (cball == "Repeat Ball" && caught == true) 
            {
                current_multi = pb.conditional_multi;
            }
            else if (cball == "Net Ball") 
            {
                // Explicitly check each variable to avoid C++ string truth traps
                if (pktype == "Bug" || pktype == "Water" || pktype2 == "Bug" || pktype2 == "Water") {
                    current_multi = pb.conditional_multi; 
                }
            }
            else if (cball == "Quick Ball" && turns == 1) 
            {
                current_multi = pb.conditional_multi;
            }
            else if (cball == "Dusk Ball" && night == true) 
            {
                current_multi = pb.conditional_multi;
            }
            else if (cball == "Fast Ball" && pkspeed >= 100) 
            {
                current_multi = pb.conditional_multi;
            }
            else if (cball == "Timer Ball") 
            {
                float timer_calc = (turns + 10) / 10.0f;
                if (timer_calc > 4.0f) timer_calc = 4.0f;
                current_multi = timer_calc;
            }
            else if (cball == "Level Ball") 
            {
                if (self_level > taret_level * 4) current_multi = 8.0f;
                else if (self_level > taret_level * 2) current_multi = 4.0f;
                else if (self_level > taret_level) current_multi = 2.0f;
                else current_multi = 1.0f;
            }
         
    }

    }

std::sort(candidatepool2.begin(), candidatepool2.end(), [](const best_ball& a, const best_ball& b)
{
return a.multi > b.multi; // '>' sorts from highest to lowest
});


for (best_ball bb : candidatepool2) 
{

if (topthree.size() >= 3) break; // We got our 3 balls

bool alreadypicked = false;

for (string b : usedballs) {
        if (b == bestball) {
            alreadypicked = true;
            break;
        }
    }

if (alreadypicked == false)
{
    topthree.push_back(bb);
}

};

cout<<"The best Pokeballs to catch this Pokemon :"<<pkspec<<" are:"<<endl;

for (int i = 0; i < topthree.size(); i++)
{
    cout<<topthree[i].ball_name<<endl;
    cout<<"With a multiplier of :"<<topthree[i].multi<<endl;
    cout<<"Because of :"<<topthree[i].reason<<endl;
}

};



void catch_rate_calc (int pokeid , int current_hp , int max_hp , int pokeball_id , string st_condition , int taret_level 
    , int self_level , int turns , bool night , int pmid , int pkweight , bool caught)
{
    string pktype;
    string pktype2;
    int pkspeed;
    float pkbase_catch_rate;
    bool pklegendary;

    string pokeball;
    float multi;
    float cmulti;


    float final_ball_multi;
    
    if (dex.PokedexByid.count(pokeid) > 0)
    {
        pktype = dex.PokedexByid[pokeid].type;
        pktype2 = dex.PokedexByid[pokeid].second_type;
        pkspeed = dex.PokedexByid[pokeid].speed;
        pkbase_catch_rate = dex.PokedexByid[pokeid].catch_rate;
    }

   if (set.pokeballsByid.count(pokeball_id) > 0)
    {
        pokeball = set.pokeballsByid[pokeball_id].ball_name;
        multi = set.pokeballsByid[pokeball_id].base_multi;
        cmulti = set.pokeballsByid[pokeball_id].conditional_multi;

        // Start with base multiplier
        final_ball_multi = multi;

        // Clean conditional logic check
        if (pokeball == "Master Ball" && pklegendary == true) {
            final_ball_multi = cmulti;
        }
        else if (pokeball == "Repeat Ball" && caught == true) {
            final_ball_multi = cmulti;
        }
        else if (pokeball == "Net Ball") {
            if (pktype == "Bug" || pktype == "Water" || pktype2 == "Bug" || pktype2 == "Water") {
                final_ball_multi = cmulti;
            }
        }
        else if (pokeball == "Quick Ball" && turns == 1) {
            final_ball_multi = cmulti;
        }
        else if (pokeball == "Dusk Ball" && night == true) {
            final_ball_multi = cmulti;
        }
        else if (pokeball == "Fast Ball" && pkspeed >= 100) {
            final_ball_multi = cmulti;
        }
        else if (pokeball == "Timer Ball") {
            float timer_calc = (turns + 10) / 10.0f;
            if (timer_calc > 4.0f) timer_calc = 4.0f;
            final_ball_multi = timer_calc;
        }
        else if (pokeball == "Level Ball") {
            if (self_level > taret_level * 4) final_ball_multi = 8.0f;
            else if (self_level > taret_level * 2) final_ball_multi = 4.0f;
            else if (self_level > taret_level) final_ball_multi = 2.0f;
            else final_ball_multi = 1.0f;
        }
    

    float catch_rate_multi;
    int max_hp_multi = 3*max_hp;
    int current_hp_multi = 2*current_hp;
    catch_rate_multi = final_ball_multi;

         
    if (st_condition == "Sleep" || st_condition == "Freeze")
    {
        catch_rate_multi = catch_rate_multi*2;
    }

    if (st_condition == "Poision" || st_condition == "Burn" || st_condition == "Paralysis")
    {
        catch_rate_multi = catch_rate_multi*1.5;
    }

    else
    {
        catch_rate_multi = catch_rate_multi*1;
    }
    
    
    float a;
    double b;

    a = ((max_hp_multi-current_hp_multi)*pkbase_catch_rate*catch_rate_multi) / (float)max_hp_multi;

    if (a >= 255)
    {
        cout<<"100% catch rate"<<endl;
    }
    
    else
    {
        b = 65536*sqrt(sqrt(a/255));
        double chance_of_shake = b/65536;
        double catch_percentage = pow(b/65536 , 4)*100;
               
        cout<<"The chance of ball shaking is "<<chance_of_shake<<endl;
        cout<<"The percentage of catching this pokemon is "<<catch_percentage<<endl;
    }
    
};
};

struct pokescored{
    int pkid;
    float score;
};
struct typefilter{
    string type;
    int score;
};

void party_builder(vector<Pokemon> Pparty , string permanent_member1 , string permanent_member2 , string permanent_member3 ,
string permanent_member4 , string permanent_member5 , int level_cap , int gen_cap , string preffered_stats)
{
    int idk = 0;
    float teammulti;
    string teamtype;
    string pkname;
    vector<string> eightormore_weak;//gg
    vector<string> six_weak;//☠️
    vector<string> four_weak; //💀
    vector<string> two_weak; //😨
    vector<string> resist;//🛡️
    vector<pokescored> pkcandidatepool;
    vector<pokescored> standing15;
    vector<pokescored> final5;
    vector<typefilter> e8x_map;
    unordered_map<string , float> the_map;
    

    for (string types : set.deftype)
    {
        the_map[types] = 1.0f;

        if (types == "Steel" || types == "Dragon")
        {
            e8x_map.push_back({types , 1});
        }

        else
        {
            e8x_map.push_back({types , 0});
        }
    }

    
    for (Pokemon pk : Pparty)
    {
        float currentmulti;
        string currenttype;
        unordered_map<string , float> temp_map;


        pkname = pk.name;

        temp_map = pokemon_typematchup_calc(pkname);

        for (auto const&pair : temp_map)
        {
            currenttype = pair.first;
            currentmulti = pair.second;

            if (currentmulti == 0.0f)
            {
             currentmulti = 0.125f;
            }

            the_map[currenttype] *= currentmulti;
        }
    }
        for (auto const&pair : the_map)
        {
            teamtype = pair.first;
            teammulti = pair.second;

            if (teammulti < 1.0f)
            {
             resist.push_back(teamtype);
            }
            
            else if (teammulti >= 7.9f)
            {
             eightormore_weak.push_back(teamtype);
            }

            else if (teammulti >= 5.9f)
            {
             six_weak.push_back(teamtype);
            }
     
            else if (teammulti >= 3.9f)
            {
             four_weak.push_back(teamtype);
            }

            else if (teammulti >= 1.9f)
            {
             two_weak.push_back(teamtype);
            }
    }


if (!eightormore_weak.empty())
{
    cout<<"Absolutly Cooked ☢️ your party it has 8x or more weakness to:"<<endl;
    for (string t : eightormore_weak)
    {
        float multi;
        string type;
        unordered_map<string , float> tempmap;
        
        tempmap = set.typechart[t];

        for (auto const&pair : tempmap)
        {
            type = pair.first;
            multi = pair.second;
            
            if (multi == 0.0f)
            {
                for(typefilter &tf : e8x_map)
                {
                    if (tf.type == type)
                    {
                        tf.score += 16;
                    }
                    
                }
            }
            
            else if (multi <= 0.6f)
            {
                for(typefilter &tf : e8x_map)
                {
                    if (tf.type == type)
                    {
                        tf.score += 8;
                    }
                    
                }
            }
        }
        cout<<t<<endl;
    }
}


else if (!six_weak.empty())
{
    cout<<"Critical danger ☣️ your party it has 6x weakness to:"<<endl;
    for (string t : six_weak)
    {
        float multi;
        string type;
        unordered_map<string , float> tempmap;
        
        tempmap = set.typechart[t];
        
        for (auto const&pair : tempmap)
        {
            type = pair.first;
            multi = pair.second;
            
            if (multi == 0.0f)
            {
                for(typefilter &tf : e8x_map)
                {
                    if (tf.type == type)
                    {
                        tf.score += 12;
                    }
                    
                }
            }
            
            if (multi <= 0.6f)
            {
                for(typefilter &tf : e8x_map)
                {
                    if (tf.type == type)
                    {
                        tf.score += 6;
                    }
                    
                }
            }
        }
        cout<<t<<endl;
    }
}

else if (!four_weak.empty())
{
    cout<<"High danger ⚠️ your party it has 4x weakness to:"<<endl;
    for (string t : four_weak)
    {
        float multi;
        string type;
        unordered_map<string , float> tempmap;
        
        tempmap = set.typechart[t];
        
        for (auto const&pair : tempmap)
        {
            type = pair.first;
            multi = pair.second;
            
            if (multi == 0.0f)
            {
                for(typefilter &tf : e8x_map)
                {
                    if (tf.type == type)
                    {
                        tf.score += 8;
                    }
                    
                }
            }
            
            if (multi <= 0.6f)
            {
                for(typefilter &tf : e8x_map)
                {
                    if (tf.type == type)
                    {
                        tf.score += 4;
                    }
                    
                }
            }
        }
        cout<<t<<endl;
    }
}

sort(e8x_map.begin(), e8x_map.end(), [](const typefilter& a, const typefilter& b)
{
return a.score > b.score; // '>' sorts from highest to lowest
});


if (!two_weak.empty())
{
    cout<<"Slight danger your party it has 2x weakness to:"<<endl;
    for (string t : two_weak)
    {
        cout<<t<<endl;
    } 
}


if (!eightormore_weak.empty() || !six_weak.empty() || !four_weak.empty())
{
    vector<int> pkids;
    vector<int> tempid_map;

       
    for (int i = 0; i < 3; i++)
    {
        if (e8x_map[i].score > 0)
        {
            tempid_map = dex.searchPokemon(e8x_map[i].type);
        }

        else
        {
            tempid_map = dex.searchPokemon(e8x_map[i].type);
        }

        for (int k : tempid_map)
        {
            pkids.push_back(k);
        }
    }


    for (int l : pkids)
    {
        int gen;
        int level;
        int a = dex.PokedexByid[l].attack;
        int d = dex.PokedexByid[l].defense;
        int h = dex.PokedexByid[l].health;
        int sa = dex.PokedexByid[l].sp_attack;
        int sd = dex.PokedexByid[l].sp_defense;
        int s = dex.PokedexByid[l].speed;
        float score = dex.PokedexByid[l].baserating;
        bool alreadyinparty = false;

        level = dex.PokedexByid[l].evo_level;
        gen = dex.PokedexByid[l].gen;

        for (Pokemon p : Pparty)
        {
            if (l == p.id) {
                alreadyinparty = true;
            }
        }

        for(pokescored k : pkcandidatepool)
        {
            if(k.pkid == l)
            {
                alreadyinparty = true;
            }
        }

        if (level_cap <= 60 && dex.PokedexByid[l].legendary == true || alreadyinparty == true)
        {
            continue;
        }
        
        // Filters
        if (level_cap != 0 && level <= level_cap) score += 60;
        if (gen_cap != 0 && gen == gen_cap) score += 60;
        if (!preffered_stats.empty())
        {
        if (preffered_stats == "Attack" && a>d && a>h && a>s && a>sa && a>sd)
        {
            score += 60;
        }
                 
        else if (preffered_stats == "Deffense" && d>a && d>h && d>s && d>sa && d>sd)
        {
            score += 60;
        }
                     
        else if (preffered_stats == "Health" && h>a && h>d && h>s && h>sa && h>sd)
        {
            score += 60;
        }
             
        else if (preffered_stats == "Speed" && s>a && s>d && s>h && s>sa && s>sd)
        {
            score += 60;
        }
                  
        else if (preffered_stats == "Sp_Attack" && sa>a && sa>d && sa>h && sa>s && sa>sd)
        {
            score += 60;
        }
                   
        else if (preffered_stats == "Sp_Defense" && sd>a && sd>d && sd>h && sd>s && sd>sa)
        {
            score += 60;
        }
      }   

    pkcandidatepool.push_back({l, score}); 
    }

    sort(pkcandidatepool.begin(), pkcandidatepool.end(), [](const pokescored& a, const pokescored& b) 
    {
    return a.score > b.score; // '>' sorts from highest to lowest
    }
    );
}


else{
    cout<<"You are chilling your party only got 2x weaknesses"<<endl;
}
       
for(pokescored pk : pkcandidatepool)
{
    if(standing15.size() >= 15) break;
               
    else{
        standing15.push_back(pk);
    }
}
          
for(pokescored &pk : standing15)
{
    string pkmonid;
    vector<scoredmove> pkmoves;
          
    pkmonid = to_string(pk.pkid);
                   
    tie(ignore, ignore, pkmoves) = findbestmoveset(pkmonid, level_cap);
             
    for(scoredmove sm : pkmoves)
    {
    pk.score += sm.score/2;
    }
}

sort(standing15.begin(), standing15.end(), [](const pokescored& a, const pokescored& b) 
{
return a.score > b.score; // '>' sorts from highest to lowest
}
);
              
for(pokescored pk : standing15)
{
    if(final5.size() >= 5) break;
             
    else{
        final5.push_back(pk);
    }
}
     
cout<<"The best pokemons to fill the gaps in your party as pre your preffrence are:"<<endl;
        
int i = 1;
                        
for(pokescored pk : final5)
{
    int pkeid;
    float rating;
           
    pkeid = pk.pkid;
    rating = pk.score;
                 
    cout<<"Candidate "<<i<<endl<<endl;
      
    cout<<"POKEMON: "<<dex.PokedexByid[pkeid].name<<endl;
    cout<<"POKEMON ID: "<<dex.PokedexByid[pkeid].id<<endl;
    cout<<"POKEMON First Type: "<<dex.PokedexByid[pkeid].type<<endl;
    cout<<"POKEMON Second Type: "<<dex.PokedexByid[pkeid].second_type<<endl;
    cout<<"POKEMON Catch Rate: "<<dex.PokedexByid[pkeid].catch_rate<<endl;
    cout<<"POKEMON RATING(according to your preferance if any): "<<rating<<endl;
             
    i++;
}
};
};

int main()
{
    // 1. Load data into your app
    Brain app;
    
    if (!app.init()) {
        return 1;
    }

    // 2. Initialize Raylib 60 FPS Window (800x450 resolution)
    InitWindow(800, 450, "SoulSilver Live Companion - Raylib Test");
    SetTargetFPS(60);

    // Fetch test Pokemon data once
    Pokemon totodile = app.dex.PokedexByid[158];

    // 3. The 60 FPS Graphical Loop
    while (!WindowShouldClose())
    {
        // --- DRAWING PHASE ---
        BeginDrawing();
            ClearBackground(RAYWHITE);

            // Title
            DrawText("SoulSilver Live Companion (Raylib 60 FPS)", 20, 20, 20, DARKGRAY);
            DrawLine(20, 50, 780, 50, LIGHTGRAY);

            // Pokemon Card Box
            DrawRectangle(20, 70, 350, 320, LIGHTGRAY);
            DrawRectangleLines(20, 70, 350, 320, DARKGRAY);

            // Render Pokemon Stats onto Screen
            DrawText(TextFormat("Name: %s (#%d)", totodile.name.c_str(), totodile.id), 40, 90, 20, BLACK);
            DrawText(TextFormat("Type: %s / %s", totodile.type.c_str(), totodile.second_type.c_str()), 40, 120, 18, DARKBLUE);
            DrawText(TextFormat("HP: %d", totodile.health), 40, 160, 18, RED);
            DrawText(TextFormat("Attack: %d", totodile.attack), 40, 185, 18, ORANGE);
            DrawText(TextFormat("Defense: %d", totodile.defense), 40, 210, 18, GOLD);
            DrawText(TextFormat("Sp. Atk: %d", totodile.sp_attack), 40, 235, 18, BLUE);
            DrawText(TextFormat("Sp. Def: %d", totodile.sp_defense), 40, 260, 18, GREEN);
            DrawText(TextFormat("Speed: %d", totodile.speed), 40, 285, 18, PURPLE);

            // Type Matchup Quick Test Box
            DrawRectangle(400, 70, 370, 150, SKYBLUE);
            DrawText("Type Matchup Calculator Test:", 410, 85, 18, DARKBLUE);
            DrawText("Electric VS Water/Flying (Gyarados)", 410, 120, 16, BLACK);
            DrawText("Multiplier: 4.0x (SUPER EFFECTIVE!)", 410, 150, 18, RED);

            // Instructions
            DrawText("Press ESC to close window", 20, 410, 16, GRAY);

        EndDrawing();
    }

    // 4. Cleanup
    CloseWindow();
    return 0;
};