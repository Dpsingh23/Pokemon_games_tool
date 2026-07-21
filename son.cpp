#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>
#include <sstream>
#include <cctype>
#include <vector>

using namespace std;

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

bool isInt(const string & str) 
{
 if (str.empty()) return false;

    for (char c : str) {
        if (!isdigit(c)) return false;
    }

    return true;
};

int main()
{
    unordered_map <string , Pokemon> PokedexByname;
    unordered_map <int , Pokemon> PokedexByid;
    unordered_map<string, unordered_map<string, float>> typechart;

    vector<string> deftype;

    int i;
    string n;
    string t;
    string st;
    int ts;
    int h;
    int a;
    int d;
    int sa;
    int sd;
    int s;
    int g;
    bool l;

    string ainput;
    bool booll;

    string binput;
    int searchid;
    
    string attype;

    string cinput;
    bool yehnah;


    ifstream pokemons("pokemon.csv");
    ifstream Chart ("Type_chart.csv");

    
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
            stringstream ss(line1);

            getline(ss, cell , ',');
            attype = cell ;

            int attyIndex = 0;

        while (getline(ss, cell ,','))
        {
            typechart[attype][deftype[attyIndex]] = stof(cell);

            ++attyIndex;
        }

        }


    }


    cout<<"Successfully loaded data into Pokedex!"<<endl;
    cout<<"Successfully loaded Pokemon Types into Pokedex!"<<endl;

    cout<<"Do you wish to search up a Pokemon's stats? (Yes/No): ";
    cin>>ainput;
        
        if (ainput == "yes" || ainput == "Yes") 
        {
            booll = true;  
        } 
    
        else 
        {
            booll = false; 
        }

    
    while (booll == true)
    {

        cout<<"Type The name or the pokedex number or / Name of the pokemon"<<endl;
        cin>>binput;


        if (isInt(binput))
        {
            searchid = stoi(binput);
        
            if (PokedexByid.count(searchid) > 0) 
            {
                cout<<"Found "<< PokedexByid[searchid].id<<"!"<<endl;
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
                cout << "Error: Pokemon"<<binput<<" not found in database." << endl;
            }

        }

            cout<<"Do you wish contiue to search up a Pokemon's stats on pokedex?(Yes or No)";
            cin>>ainput;

            if (ainput == "yes" || ainput == "Yes") 
                {
                booll = true;
                } 

            else if (ainput == "no" || ainput == "No")
                {
                booll = false;
                } 
            
            else
                {
                cout<<"Invalid input!"<<endl;
                }
    }
            
    
    cout<<"Do you wish to search up a Type matchups on pokedex?(Yes or No)";
    cin>>cinput;

    if (cinput == "yes" || cinput == "Yes") 
        {
        yehnah = true;
        } 

    else if (cinput == "no" || cinput == "No")
        {
        yehnah = false;
        } 
    
    else
        {
        cout<<"Invalid input!"<<endl;
        }
    
        

    while (yehnah == true)
    {
    string attcktype = "";
    string defendingtype = "";
    string defendingtypetwo = "";
    float multi1 = 1.0;
    float multi2 = 1.0;

    cout<<"What is the Type of Attacker Pokemon (Example: Fire , Water , Grass , etc) "<<endl;
    cin>>attcktype;

    cout<<"What is the Type of Defender Pokemon (Example: Fire , Water , Grass , etc) "<<endl;
    cin>>defendingtype;

    cout<<"What is the Second Type of Defender Pokemon (Type NO(In full caps) if there is only 1 Type for Defending Pokemon)"<<endl;
    cin>>defendingtypetwo;

        if (defendingtypetwo == "NO")
        {
            cout<<attcktype<<" VS "<<defendingtype<<" Multiplier is: "<<typechart[attcktype][defendingtype]<<endl;
        }

        else
        {
            multi1 = typechart[attcktype][defendingtype];
            multi2 =typechart[attcktype][defendingtypetwo];

            cout<<attcktype<<" VS "<<defendingtype<<"/"<<defendingtypetwo<<" Multiplier is: "<<multi1*multi2<<endl;
        }

        cout<<"Do you wish to look at more Type matchups on pokedex?(Yes or No)";
        cin>>cinput;

        if (cinput == "yes" || cinput == "Yes") 
            {
            yehnah = true;
            } 

        else if (cinput == "no" || cinput == "No")
            {
            yehnah = false;
            } 
        
        else
            {
            cout<<"Invalid input!"<<endl;
            }

    }
    

    return 0;
};