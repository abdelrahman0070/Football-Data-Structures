#pragma once
#include <iostream>
#include <string>

using namespace std;

enum class Position { GK, DEF, MID, FWD };
enum class AnimAction { NONE, COMPARE, SWAP, SHIFT, PIVOT, FOUND };

// Union (Lec 2): Shares the same 4 bytes of memory based on player role
union RoleStat {
    int saves = 0;       // Used if Position == GK
    float passAccuracy;  // Used if Position != GK
};

struct Player {
    int id = 0;
    string name = "";
    string team = "";
    int jersey = 0;
    Position pos = Position::MID;
    int goals = 0;
    int assists = 0;
    RoleStat extra; // Union member

    Player() = default;
    Player(int _id, string _n, string _t, int _j, Position _p, int _g, int _a, float _val)
        : id(_id), name(_n), team(_t), jersey(_j), pos(_p), goals(_g), assists(_a) {
        if (pos == Position::GK) extra.saves = (int)_val;
        else extra.passAccuracy = _val;
    }

    int contribution() const { return goals + assists; }
    string posStr() const {
        if (pos == Position::GK) return "GK";
        if (pos == Position::DEF) return "DEF";
        if (pos == Position::MID) return "MID";
        return "FWD";
    }
};

struct Team {
    int id = 0;
    string name = "";
    int won = 0, drawn = 0, lost = 0;
    int gf = 0, ga = 0;

    Team() = default;
    Team(int _id, string _n, int _w, int _d, int _l, int _gf, int _ga)
        : id(_id), name(_n), won(_w), drawn(_d), lost(_l), gf(_gf), ga(_ga) {}

    int played() const { return won + drawn + lost; }
    int points() const { return (won * 3) + drawn; }
    int gd() const { return gf - ga; }
};

struct MatchEvent {
    int minute = 0;
    string type = "";   // GOAL, YELLOW, RED, SUB
    string player = "";
    string team = "";
};

struct AnimStep {
    AnimAction action = AnimAction::NONE;
    int a = -1, b = -1, aux = -1; // aux stores mid / pivot / low / high
};

struct AlgoStats {
    string name = "";
    string timeBigO = "";
    string spaceBigO = "O(1)";
    bool stable = true;
    int comparisons = 0;
    int swaps = 0;
    int foundIndex = -1;
};
