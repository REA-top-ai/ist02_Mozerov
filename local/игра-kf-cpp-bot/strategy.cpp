#include "strategy.h"

#include <deque>
#include <map>

namespace {

const char* const kClockwise[4] = {"North", "East", "South", "West"};

int dirIndex(const std::string& direction) {
    for (int i = 0; i < 4; ++i) {
        if (direction == kClockwise[i]) return i;
    }
    return -1;
}

bool fighterAt(const kf::MatchState& state, const Cell& pos) {
    if (state.fighter1.isAlive &&
        state.fighter1.position.x == pos.first &&
        state.fighter1.position.y == pos.second) return true;
    if (state.fighter2.isAlive &&
        state.fighter2.position.x == pos.first &&
        state.fighter2.position.y == pos.second) return true;
    return false;
}

bool inBounds(const kf::MatchState& state, const Cell& pos) {
    return pos.first >= state.boundsMin.x && pos.first <= state.boundsMax.x &&
           pos.second >= state.boundsMin.y && pos.second <= state.boundsMax.y;
}

kf::Command bfsFirstTurn(const kf::MatchState& state,
                         const kf::FighterState& me,
                         const std::set<Cell>& goals) {
    if (goals.empty()) return kf::Command::Move;

    const Cell start{me.position.x, me.position.y};
    if (goals.count(start)) return kf::Command::Move;

    std::map<Cell, Cell> cameFrom;
    std::deque<Cell> queue;
    queue.push_back(start);
    cameFrom[start] = start;

    Cell found{0, 0};
    bool reached = false;
    while (!queue.empty() && !reached) {
        const Cell cur = queue.front();
        queue.pop_front();

        static const char* const kDirs[4] = {"North", "East", "South", "West"};
        for (const char* d : kDirs) {
            const Cell next = step(cur, d);
            if (!inBounds(state, next)) continue;
            if (cameFrom.count(next)) continue;
            if (fighterAt(state, next)) continue;
            cameFrom[next] = cur;
            if (goals.count(next)) {
                found = next;
                reached = true;
                break;
            }
            queue.push_back(next);
        }
    }
    if (!reached) return kf::Command::Move;

    Cell stepCell = found;
    while (cameFrom[stepCell] != start) stepCell = cameFrom[stepCell];

    std::string wanted;
    static const char* const kDirs[4] = {"North", "East", "South", "West"};
    for (const char* d : kDirs) {
        if (step(start, d) == stepCell) { wanted = d; break; }
    }

    const std::string turn = turnTowards(me.direction, wanted);
    if (turn == "right") return kf::Command::TurnRight;
    if (turn == "left") return kf::Command::TurnLeft;
    return kf::Command::Move;
}

std::set<Cell> attackCells(const kf::MatchState& state, const kf::FighterState& enemy) {
    std::set<Cell> cells;
    for (int dx = -4; dx <= 4; ++dx) {
        for (int dy = -4; dy <= 4; ++dy) {
            const Cell c{enemy.position.x + dx, enemy.position.y + dy};
            if (!inBounds(state, c)) continue;

            kf::FighterState pretend = enemy;
            pretend.position.x = c.first;
            pretend.position.y = c.second;

            for (int i = 0; i < 4; ++i) {
                pretend.direction = kClockwise[i];
                if (weaponCells(pretend).count({enemy.position.x, enemy.position.y})) {
                    cells.insert(c);
                    break;
                }
            }
        }
    }
    return cells;
}

}

std::pair<int, int> dirDelta(const std::string& direction) {
    if (direction == "North") return {0, -1};
    if (direction == "East") return {1, 0};
    if (direction == "South") return {0, 1};
    if (direction == "West") return {-1, 0};
    return {0, 0};
}

Cell step(const Cell& pos, const std::string& direction) {
    const auto [dx, dy] = dirDelta(direction);
    return {pos.first + dx, pos.second + dy};
}

int manhattan(const Cell& a, const Cell& b) {
    return std::abs(a.first - b.first) + std::abs(a.second - b.second);
}

std::string turnTowards(const std::string& current, const std::string& wanted) {
    const int from = dirIndex(current);
    const int to = dirIndex(wanted);
    if (from < 0 || to < 0 || from == to) return "";
    const int diff = (to - from + 4) % 4;
    return diff == 1 ? "right" : "left";
}

std::set<Cell> weaponCells(const kf::FighterState& fighter) {
    const Cell pos{fighter.position.x, fighter.position.y};
    const auto fwd = dirDelta(fighter.direction);

    const int idx = dirIndex(fighter.direction);
    const auto left = dirDelta(kClockwise[(idx + 3) % 4]);
    const auto right = dirDelta(kClockwise[(idx + 1) % 4]);

    std::set<Cell> cells;
    if (fighter.mainWeapon == "Sword") {

        cells.insert(step(pos, fighter.direction));
        cells.insert({pos.first + fwd.first + left.first,
                      pos.second + fwd.second + left.second});
        cells.insert({pos.first + fwd.first + right.first,
                      pos.second + fwd.second + right.second});
    } else if (fighter.mainWeapon == "Spear") {

        cells.insert(step(pos, fighter.direction));
        cells.insert({pos.first + fwd.first * 2, pos.second + fwd.second * 2});
    } else if (fighter.mainWeapon == "Bow") {

        for (const char* d : kClockwise) {
            const auto delta = dirDelta(d);
            cells.insert({pos.first + delta.first * 3, pos.second + delta.second * 3});
            cells.insert({pos.first + delta.first * 4, pos.second + delta.second * 4});
        }
    }
    return cells;
}

std::set<std::string> facingsThatHit(const kf::FighterState& me,
                                     const kf::FighterState& enemy) {
    std::set<std::string> result;
    const Cell enemyPos{enemy.position.x, enemy.position.y};
    for (const char* d : kClockwise) {
        kf::FighterState pretend = me;
        pretend.direction = d;
        if (weaponCells(pretend).count(enemyPos)) result.insert(d);
    }
    return result;
}

int bonusWeight(const std::string& type) {
    if (type == "Heart") return 10;
    if (type == "Bolt") return 7;
    if (type == "Horse") return 6;
    if (type == "Tp") return 5;
    if (type == "Ring") return 4;
    if (type == "Storm") return 2;
    return 1;
}

kf::Command decideCommand(const kf::MatchState& state,
                          const kf::FighterState& me,
                          const kf::FighterState& enemy) {
    const Cell myPos{me.position.x, me.position.y};
    const Cell enemyPos{enemy.position.x, enemy.position.y};
    const bool enemyAlive = enemy.isAlive;

    if (enemyAlive && weaponCells(me).count(enemyPos)) {
        return kf::Command::HitMain;
    }

    if (enemyAlive && !facingsThatHit(me, enemy).empty()) {
        const std::string wanted = *facingsThatHit(me, enemy).begin();
        const std::string turn = turnTowards(me.direction, wanted);
        if (turn == "right") return kf::Command::TurnRight;
        if (turn == "left") return kf::Command::TurnLeft;
    }

    if (enemyAlive && me.offhandItem == "Shield" && enemy.mainWeapon != "Bow" &&
        weaponCells(enemy).count(myPos)) {
        return kf::Command::HitOff;
    }

    if (!state.bonuses.empty()) {
        const kf::BonusState* best = nullptr;
        int bestScore = -1000000;
        for (const auto& bonus : state.bonuses) {
            if (bonus.isCollected || bonus.isDestroyed || bonus.hitPoints <= 0) {
                continue;
            }
            if (bonus.type == "Storm" && me.hitPoints <= 1) {
                continue;
            }
            const int score = bonusWeight(bonus.type) -
                manhattan(myPos, {bonus.position.x, bonus.position.y});
            if (score > bestScore) {
                bestScore = score;
                best = &bonus;
            }
        }
        if (best != nullptr) {
            return bfsFirstTurn(state, me, {{best->position.x, best->position.y}});
        }
    }

    if (enemyAlive) {
        const std::set<Cell> cells = attackCells(state, enemy);
        if (!cells.empty()) {

            Cell target = *cells.begin();
            int bestDist = 1000000;
            for (const Cell& c : cells) {
                const int dist = manhattan(myPos, c);
                if (dist < bestDist) {
                    bestDist = dist;
                    target = c;
                }
            }
            return bfsFirstTurn(state, me, {target});
        }
    }

    return kf::Command::Move;
}
