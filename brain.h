#pragma once
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

//Main data structs

struct Pokemon {
    int id;
    std::string name;
    std::string type;
    std::string second_type;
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
    std::string ability;
    std::string second_ability;
    int baserating;
    int evo_level;
    std::string discription;
};

struct Moves {
    int id;
    std::string name;
    std::string type;
    std::string category;
    int power;
    int accuracy;
    int pp;
    float rating;
    int priority;
    std::string discription;
};

struct Movesets {
    int pid;
    int mid;
    std::string learn_methord;
    int level;
};

struct Pokeballs {
    int ball_id;
    std::string ball_name;
    std::string effect_type;
    float base_multi;
    float conditional_multi;
    std::string condition;
};

struct evo_tree {
    int tree_id;
    int from_id;
    int to_id;
    std::string catylist;
    int level_req;
    std::string item;
    std::string conditions;
};

struct Pkinfo {
    int pid;
    float height;
    float weight;
    std::string genus;
    std::string color;
    std::string habitat;
    int happiness;
    std::string growth_rate;
};

struct abilitydis {
    std::string abname;
    std::string discription; 
};

//the creator & helper functions

Pokemon createPokemon(int idt, std::string namet, std::string typet, std::string second_typet,
                      int tot_statst, int healtht, int attackt, int defenset, int sp_attackt,
                      int sp_defenset, int speedt, int gent, bool legendaryt, int catch_ratet,
                      std::string abilityt, std::string second_abilityt, int baseratingt, int evo_levelt , std::string discription);

Moves createmove(int idte, std::string namete, std::string typete, std::string categoryte,
                 int powerte, int accuracyte, int ppte, float ratingte, int priorityte , std::string discription);

Movesets createmoveset(int pidt, int midt, std::string learn_methordt, int levelt);

Pokeballs createpokeballs(int ball_idt, std::string ball_namet, std::string effect_typet,
                          float base_multit, float conditional_multit, std::string conditiont);

evo_tree createevotree(int tree_idt , int from_idt , int to_idt , std::string catylistt , int level_reqt , std::string itemt , std::string conditiont);

Pkinfo createinfo(int pidt , float heightt , float weightt , std::string genust,
    std::string colort , std::string habitatt ,int happinesst , std::string growth_ratet);

abilitydis createdis(std::string , std::string discription);

bool isInt(const std::string& str);

//struct data and the functions used in brain.cpp

struct Pokeset {

    std::unordered_map<int, Pokemon> PokedexByid;
    std::unordered_map<std::string, Pokemon> PokedexByname;
    std::unordered_map<std::string, std::vector<int>> PokedexBytype;

    std::unordered_map<std::string, std::unordered_map<std::string, float>> typechart;
    std::vector<std::string> deftype;

    std::unordered_map<std::string, Moves> movesByname;
    std::unordered_map<int, Moves> movesByid;

    std::unordered_map<std::string, std::vector<Movesets>> movesetBypokename;
    std::unordered_map<int, std::vector<Movesets>> movesetBypokeid;

    std::unordered_map<std::string, Pokeballs> pokeballsByname;
    std::unordered_map<int, Pokeballs> pokeballsByid;

    std::unordered_map<int, int> pokeToTreeId;
    std::unordered_map<int, std::vector<evo_tree>> evotreeByTreeId;

    std::unordered_map<int , Pkinfo> infobyid;

    std::unordered_map<std::string , abilitydis> disbypid;

    bool loadData();
};

struct Brain {

    Pokeset set;

    //nessary struct used in brain.cpp
    struct scoredmove {
        float score;
        Moves move;
        int level_learned;
    };

    struct best_ball {
        std::string ball_name;
        float multi;
        std::string reason;
    };

    struct pokescored {
        int pkid;
        float score;
    };

    struct typefilter {
        std::string type;
        int score;
    };

    //functions of barin.cpp
    bool init();

    std::vector<int> searchPokemon(std::string ainput);
    void searchMove(std::string binput);
    void searchball(std::string finput);
    void searchinfo(std::string kinput);
    void searchdis(std::string jinput);

    void printmoveset(std::string cinput);
    void searchEvo_tree(std::string linput);

    std::unordered_map<std::string, float> pokemon_typematchup_calc(std::string pokename);
    void print_pokematchup(std::string pokname);

    std::tuple<std::vector<scoredmove>, std::vector<scoredmove>, std::vector<scoredmove>>
    findbestmoveset(std::string dinput, int lcap);

    void printbestmovest(std::string pname, int levcap);

    void best_pkball_calc(int pmid, int pkweight, bool caught, std::vector<Pokeballs> Pinventory,
                          int taret_level, int self_level, int turns, bool night);

    void catch_rate_calc(int pokeid, int current_hp, int max_hp, int pokeball_id,
                         std::string st_condition, int taret_level, int self_level,
                         int turns, bool night, int pmid, int pkweight, bool caught);

    void party_builder(std::vector<Pokemon> Pparty, std::string permanent_member1,
                       std::string permanent_member2, std::string permanent_member3,
                       std::string permanent_member4, std::string permanent_member5,
                       int level_cap, int gen_cap, std::string preffered_stats);

    std::vector<int> filter_search(const std::string& input1);

};