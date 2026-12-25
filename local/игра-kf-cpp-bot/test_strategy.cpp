#include "strategy.h"

#include <iostream>
#include <string>

namespace {

int gOk = 0;
int gFail = 0;

void check(const std::string& name, bool ok) {
    if (ok) {
        ++gOk;
        std::cout << "OK   " << name << '\n';
    } else {
        ++gFail;
        std::cout << "FAIL " << name << '\n';
    }
}

kf::FighterState fighter(int x, int y, const std::string& dir,
                         const std::string& weapon, const std::string& offhand,
                         int hp = 3) {
    kf::FighterState f;
    f.id = "x";
    f.name = "x";
    f.position = {x, y};
    f.direction = dir;
    f.hitPoints = hp;
    f.maxHitPoints = 3;
    f.isAlive = true;
    f.isShieldActive = false;
    f.mainWeapon = weapon;
    f.offhandItem = offhand;
    f.bufferedMovesCount = 0;
    return f;
}

kf::MatchState state(const kf::FighterState& me, const kf::FighterState& foe) {
    kf::MatchState s;
    s.status = "InProgress";
    s.turnNumber = 3;
    s.boundsMin = {0, 0};
    s.boundsMax = {19, 19};
    s.fighter1 = me;
    s.fighter2 = foe;
    return s;
}

void addBonus(kf::MatchState& s, const std::string& type, int x, int y) {
    kf::BonusState b;
    b.type = type;
    b.position = {x, y};
    b.hitPoints = 1;
    s.bonuses.push_back(b);
}

}

int main() {

    kf::MatchState s = state(fighter(5, 5, "North", "Sword", "Shield"),
                             fighter(5, 4, "South", "Spear", "Hammer"));
    check("меч бьёт врага спереди",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::HitMain);

    s = state(fighter(5, 5, "North", "Sword", "Shield"),
              fighter(6, 4, "South", "Spear", "Hammer"));
    check("меч бьёт врага по диагонали",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::HitMain);

    s = state(fighter(5, 5, "East", "Spear", "Shield"),
              fighter(7, 5, "West", "Sword", "Shield"));
    check("копьё бьёт на 2 клетки",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::HitMain);

    s = state(fighter(5, 5, "East", "Spear", "Shield"),
              fighter(6, 4, "West", "Sword", "Shield"));
    check("копьё не бьёт по диагонали",
          decideCommand(s, s.fighter1, s.fighter2) != kf::Command::HitMain);

    s = state(fighter(5, 5, "West", "Spear", "Shield"),
              fighter(6, 6, "West", "Sword", "Shield"));
    check("щит активируется под угрозой",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::HitOff);

    s = state(fighter(5, 5, "East", "Bow", "Shield"),
              fighter(8, 5, "West", "Sword", "Shield"));
    check("лук бьёт на 3 клетки",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::HitMain);

    s = state(fighter(5, 5, "North", "Sword", "Shield"),
              fighter(15, 15, "North", "Sword", "Shield"));
    addBonus(s, "Heart", 8, 5);
    check("разворот к бонусу (восток = right)",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::TurnRight);

    s = state(fighter(5, 5, "East", "Sword", "Shield"),
              fighter(15, 15, "North", "Sword", "Shield"));
    addBonus(s, "Heart", 8, 5);
    check("шаг к бонусу лицом",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::Move);

    s = state(fighter(5, 5, "East", "Bow", "Shield"),
              fighter(6, 5, "North", "Sword", "Shield"));
    addBonus(s, "Heart", 8, 5);
    const kf::Command c9 = decideCommand(s, s.fighter1, s.fighter2);
    check("обход врага (не шаг в занятую клетку)",
          c9 == kf::Command::TurnLeft || c9 == kf::Command::TurnRight);

    s = state(fighter(5, 5, "East", "Sword", "Shield"),
              fighter(15, 15, "North", "Sword", "Shield"));
    s.fighter1.hitPoints = 1;
    addBonus(s, "Storm", 6, 5);
    addBonus(s, "Bolt", 12, 12);
    check("при 1 HP Гроза игнорируется",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::Move);

    s = state(fighter(5, 5, "North", "Spear", "Shield"),
              fighter(10, 5, "West", "Sword", "Shield"));
    check("погоня за врагом (поворот на восток)",
          decideCommand(s, s.fighter1, s.fighter2) == kf::Command::TurnRight);

    check("поворот N->E это right", turnTowards("North", "East") == "right");
    check("поворот N->W это left", turnTowards("North", "West") == "left");
    check("N->N пусто (уже смотрим)", turnTowards("North", "North").empty());

    std::cout << "\nИТОГО: OK=" << gOk << ", FAIL=" << gFail << '\n';
    return gFail == 0 ? 0 : 1;
}
