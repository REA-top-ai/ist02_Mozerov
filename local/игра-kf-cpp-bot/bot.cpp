#include "strategy.h"

#include "kf/sdk/Client.hpp"
#include "kf/sdk/Enums.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

namespace {

constexpr int kPollIntervalMs = 300;

void logTurn(int turn, const kf::FighterState& me,
             const kf::FighterState& enemy, kf::Command command) {
    std::cout << "ход " << turn
              << " | я: (" << me.position.x << ',' << me.position.y << ") "
              << me.direction << " hp=" << me.hitPoints
              << " | враг: (" << enemy.position.x << ',' << enemy.position.y << ") "
              << enemy.direction << " hp=" << enemy.hitPoints
              << " | команда: " << kf::toString(command) << '\n';
}

bool registerOrLogin(kf::Client& client, const std::string& name,
                     const std::string& secret) {
    if (client.login(name, secret)) {
        std::cout << "вход выполнен: " << name << '\n';
        return true;
    }
    std::cout << "вход не прошёл — регистрирую нового бойца " << name << '\n';
    auto created = client.createChallenger(name, secret);
    if (!created) {
        std::cerr << "ошибка регистрации: " << created.error().message << '\n';
        return false;
    }
    if (!client.login(name, secret)) {
        std::cerr << "ошибка входа после регистрации\n";
        return false;
    }
    std::cout << "боец зарегистрирован и выполнен вход: " << name << '\n';
    return true;
}

std::string waitForMatch(kf::Client& client) {
    std::cout << "жду соперника в очереди дуэлей...\n";
    for (;;) {
        auto join = client.joinLobby();
        if (!join) {
            continue;
        }
        if (!join->matchId.empty()) {
            std::cout << "матч начался: " << join->matchId
                      << " (соперник: " << join->opponent << ")\n";
            return join->matchId;
        }
    }
}

void playMatch(kf::Client& client, const std::string& matchId,
               const std::string& myName) {
    int lastTurn = -1;
    std::uint32_t sequence = 1;

    for (;;) {
        auto state = client.matchState(matchId);
        if (!state) {
            std::cerr << "не удалось прочитать состояние матча\n";
            return;
        }
        if (state->status != "InProgress") {
            std::cout << "матч завершён: статус=" << state->status
                      << ", победитель=" << state->winner << '\n';
            return;
        }
        if (state->turnNumber > lastTurn) {

            const bool amFirst = (state->fighter1.name == myName);
            const kf::FighterState& me = amFirst ? state->fighter1 : state->fighter2;
            const kf::FighterState& enemy = amFirst ? state->fighter2 : state->fighter1;

            const kf::Command command = decideCommand(*state, me, enemy);
            if (client.sendCommand(command, sequence++)) {
                logTurn(state->turnNumber, me, enemy, command);
                lastTurn = state->turnNumber;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(kPollIntervalMs));
    }
}

}

int main(int argc, char** argv) {

    std::string name = argc > 1 ? argv[1] : "";
    std::string secret = argc > 2 ? argv[2] : "";
    if (const char* envName = std::getenv("KF_BOT_NAME")) {
        if (name.empty()) name = envName;
    }
    if (const char* envSecret = std::getenv("KF_BOT_SECRET")) {
        if (secret.empty()) secret = envSecret;
    }
    if (name.empty() || secret.empty()) {
        std::cerr << "использование: kf_bot ИМЯ СЕКРЕТ [URL]\n"
                  << "или задайте переменные KF_BOT_NAME и KF_BOT_SECRET\n";
        return 1;
    }

    const std::string baseUrl = argc > 3 ? argv[3] : "https://knights-fight.ru/api";
    kf::Config config(baseUrl);
    std::cout << "сервер: " << config.baseUrl() << '\n';

    kf::Client client{config};

    if (!registerOrLogin(client, name, secret)) {
        return 1;
    }

    for (;;) {
        const std::string matchId = waitForMatch(client);
        if (!matchId.empty()) {
            playMatch(client, matchId, name);
        }
        std::cout << "возвращаюсь в очередь...\n";
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}
