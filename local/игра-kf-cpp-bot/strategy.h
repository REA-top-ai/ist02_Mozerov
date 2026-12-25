#ifndef KF_BOT_STRATEGY_H
#define KF_BOT_STRATEGY_H

#include "kf/sdk/Enums.hpp"
#include "kf/sdk/Models.hpp"

#include <set>
#include <utility>

using Cell = std::pair<int, int>;

std::pair<int, int> dirDelta(const std::string& direction);

Cell step(const Cell& pos, const std::string& direction);

int manhattan(const Cell& a, const Cell& b);

std::set<Cell> weaponCells(const kf::FighterState& fighter);

std::set<std::string> facingsThatHit(const kf::FighterState& me,
                                     const kf::FighterState& enemy);

std::string turnTowards(const std::string& current, const std::string& wanted);

int bonusWeight(const std::string& type);

kf::Command decideCommand(const kf::MatchState& state,
                          const kf::FighterState& me,
                          const kf::FighterState& enemy);

#endif
