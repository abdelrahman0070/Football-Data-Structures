#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Models.h"
#include "ArrayDS.h"
#include "LinkedDS.h"
#include "SfmlUI.h"

using namespace std;
using namespace sf;

int parseIntOrDefault(const string& s, int defVal) {
    try { return s.empty() ? defVal : stoi(s); }
    catch (...) { return defVal; }
}

void seedData(DynamicArray<Team>& teams, DynamicArray<Player>& players,
              SinglyEventList& events, DoublyRoundList& rounds, CircularFixtureList& fixtures) {
    teams.append(Team(101, "Real Madrid", 7, 2, 1, 22, 9));
    teams.append(Team(102, "Liverpool",   8, 1, 1, 24, 8));
    teams.append(Team(103, "Man City",    6, 3, 1, 21, 11));
    teams.append(Team(104, "Arsenal",     6, 2, 2, 18, 10));
    teams.append(Team(105, "Barcelona",   7, 1, 2, 25, 13));
    teams.append(Team(106, "Bayern",      5, 3, 2, 20, 14));

    players.append(Player(10, "M. Salah",      "Liverpool",   11, Position::FWD, 14, 8, 86.5f));
    players.append(Player(12, "E. Haaland",    "Man City",     9, Position::FWD, 16, 3, 79.2f));
    players.append(Player(15, "J. Bellingham", "Real Madrid",  5, Position::MID,  9, 7, 91.4f));
    players.append(Player(18, "L. Yamal",      "Barcelona",   19, Position::FWD,  8, 11, 88.0f));
    players.append(Player(21, "Alisson",       "Liverpool",    1, Position::GK,   0, 1, 42.0f));
    players.append(Player(25, "B. Saka",       "Arsenal",      7, Position::FWD,  9, 9, 87.3f));

    events.pushBack({ 14, "GOAL", "M. Salah", "Liverpool" });
    events.pushBack({ 39, "YELLOW", "R. Araujo", "Barcelona" });
    events.pushBack({ 67, "GOAL", "J. Bellingham", "Real Madrid" });

    rounds.addRound(1, "Liverpool 3-1 Arsenal");
    rounds.addRound(2, "Real Madrid 2-2 Man City");
    rounds.addRound(3, "Barcelona 4-1 Bayern");

    for (int i = 0; i < teams.getLength(); i++) fixtures.addTeam(teams[i].name);
}

int main() {
    RenderWindow window(VideoMode(1280, 720), "Football Data Structures - CF216 (SFML Animated UI)");
    window.setFramerateLimit(60);

    DynamicArray<Team> teams(6);
    DynamicArray<Player> players(6);
    SinglyEventList events;
    DoublyRoundList rounds;
    CircularFixtureList fixtures;
    seedData(teams, players, events, rounds, fixtures);

    DynamicArray<Team> dispTeams = teams;
    DynamicArray<Player> dispPlayers = players;
    SfmlUI ui;

    vector<UIButton> navButtons = {
        UIButton(ui.font, "1. League Standings", 650.f, 15.f, 185.f, 36.f, 100, Color(0, 120, 160)),
        UIButton(ui.font, "2. Players & Search", 850.f, 15.f, 185.f, 36.f, 101),
        UIButton(ui.font, "3. Linked Lists Hub", 1050.f, 15.f, 185.f, 36.f, 102)
    };

    vector<UIButton> toolbarButtons = {
        UIButton(ui.font, "Bubble Sort",    25.f,  80.f, 125.f, 36.f, 1),
        UIButton(ui.font, "Selection Sort", 160.f, 80.f, 135.f, 36.f, 2),
        UIButton(ui.font, "Insertion Sort", 305.f, 80.f, 135.f, 36.f, 3),
        UIButton(ui.font, "Merge Sort",     450.f, 80.f, 120.f, 36.f, 4),
        UIButton(ui.font, "Quick Sort",     580.f, 80.f, 120.f, 36.f, 5),
        UIButton(ui.font, "Insert (Shift)", 720.f, 80.f, 130.f, 36.f, 6, Color(110, 75, 35)),
        UIButton(ui.font, "Erase Idx 1",    860.f, 80.f, 120.f, 36.f, 7, Color(125, 45, 55)),
        UIButton(ui.font, "Fast Erase O(1)",990.f, 80.f, 135.f, 36.f, 8, Color(125, 45, 55)),
        UIButton(ui.font, "Reverse",        1135.f,80.f, 120.f, 36.f, 9)
    };

    vector<UIButton> searchButtons = {
        UIButton(ui.font, "Linear Search (Name)",     895.f, 475.f, 175.f, 38.f, 11, Color(40, 100, 130)),
        UIButton(ui.font, "Binary Search (Iter ID)",  1080.f,475.f, 175.f, 38.f, 12, Color(40, 110, 75)),
        UIButton(ui.font, "Binary Search (Rec ID)",   895.f, 523.f, 175.f, 38.f, 13, Color(40, 110, 75)),
        UIButton(ui.font, "First Occur (Dup Goals)",  1080.f,523.f, 175.f, 38.f, 14, Color(100, 65, 145))
    };

    vector<UIButton> llButtons = {
        UIButton(ui.font, "+ Add Goal Event (Singly)", 25.f,  80.f, 220.f, 36.f, 201, Color(40, 110, 75)),
        UIButton(ui.font, "- Undo First (Singly)",     260.f, 80.f, 200.f, 36.f, 202, Color(125, 45, 55)),
        UIButton(ui.font, "< Prev Round (Doubly)",     480.f, 80.f, 195.f, 36.f, 203),
        UIButton(ui.font, "Next Round > (Doubly)",     690.f, 80.f, 195.f, 36.f, 204),
        UIButton(ui.font, "Rotate Fixture (Circular)", 905.f, 80.f, 225.f, 36.f, 205, Color(100, 55, 160))
    };

    auto ptsKey = [](const Team& t) { return t.points(); };
    auto goalKey = [](const Player& p) { return p.goals; };

    while (window.isOpen()) {
        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
        Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == Event::Closed) window.close();
            if (ev.type == Event::TextEntered) ui.handleTextEvent(ev.text.unicode);

            if (ev.type == Event::MouseButtonPressed && ev.mouseButton.button == Mouse::Left) {
                ui.inputFocused = ui.inputBox.getGlobalBounds().contains(mousePos);

                for (auto& b : navButtons) {
                    if (b.isClicked(mousePos)) {
                        ui.activeTab = b.actionId - 100;
                        ui.isAnimating = false;
                        ui.lastStats = AlgoStats();
                    }
                }

                if (ui.activeTab == 0 || ui.activeTab == 1) {
                    vector<UIButton*> allBtns;
                    for (auto& b : toolbarButtons) allBtns.push_back(&b);
                    for (auto& b : searchButtons) allBtns.push_back(&b);

                    for (auto* b : allBtns) {
                        if (!b->isClicked(mousePos)) continue;

                        if (ui.activeTab == 0) {
                            dispTeams = teams;
                            ui.resetPositions(teams.getLength());
                            AlgoStats st;
                            if (b->actionId == 1) st = teams.bubbleSort(ptsKey, true);
                            else if (b->actionId == 2) st = teams.selectionSort(ptsKey, true);
                            else if (b->actionId == 3) st = teams.insertionSort(ptsKey, true);
                            else if (b->actionId == 4) st = teams.mergeSort(ptsKey, true);
                            else if (b->actionId == 5) st = teams.quickSort(ptsKey, true);
                            else if (b->actionId == 6) {
                                teams.insert(1, Team(107, "Inter Milan", 6, 3, 1, 19, 9));
                                st = { "Array::insert (Right Shift)", "O(n)", "O(1)", true, 0, teams.getStepCount(), 1 };
                            }
                            else if (b->actionId == 7 && teams.getLength() > 2) {
                                teams.erase(1);
                                st = { "Array::erase (Left Shift)", "O(n)", "O(1)", true, 0, teams.getStepCount(), -1 };
                            }
                            else if (b->actionId == 8 && teams.getLength() > 2) {
                                teams.eraseUnordered(1);
                                st = { "Array::eraseUnordered", "O(1)", "O(1)", false, 0, teams.getStepCount(), -1 };
                            }
                            else if (b->actionId == 9) {
                                teams.reverse();
                                st = { "Array::reverse", "O(n)", "O(1)", true, 0, teams.getStepCount(), -1 };
                            }
                            else if (b->actionId == 11) {
                                string q = ui.inputText.empty() ? "Arsenal" : ui.inputText;
                                st = teams.linearSearch([&](const Team& t) { return t.name.find(q) != string::npos; });
                            }
                            else if (b->actionId == 12 || b->actionId == 13) {
                                teams.quickSort([](const Team& t) { return t.id; }, false);
                                dispTeams = teams;
                                int targetId = parseIntOrDefault(ui.inputText, 104);
                                st = (b->actionId == 12) ? teams.binarySearchIter(targetId, [](const Team& t) { return t.id; })
                                                         : teams.binarySearchRec(targetId, [](const Team& t) { return t.id; });
                            }
                            else if (b->actionId == 14) {
                                teams.mergeSort(ptsKey, false);
                                dispTeams = teams;
                                int targetPts = parseIntOrDefault(ui.inputText, 21);
                                st = teams.firstOccurrence(targetPts, ptsKey);
                            }
                            ui.startAnimation(st, teams.getStepCount());
                        }
                        else if (ui.activeTab == 1) {
                            dispPlayers = players;
                            ui.resetPositions(players.getLength());
                            AlgoStats st;
                            if (b->actionId == 1) st = players.bubbleSort(goalKey, true);
                            else if (b->actionId == 2) st = players.selectionSort(goalKey, true);
                            else if (b->actionId == 3) st = players.insertionSort(goalKey, true);
                            else if (b->actionId == 4) st = players.mergeSort(goalKey, true);
                            else if (b->actionId == 5) st = players.quickSort(goalKey, true);
                            else if (b->actionId == 6) {
                                players.insert(1, Player(30, "Vini Jr", "Real Madrid", 7, Position::FWD, 12, 6, 89.1f));
                                st = { "Array::insert (Right Shift)", "O(n)", "O(1)", true, 0, players.getStepCount(), 1 };
                            }
                            else if (b->actionId == 7 && players.getLength() > 2) {
                                players.erase(1);
                                st = { "Array::erase (Left Shift)", "O(n)", "O(1)", true, 0, players.getStepCount(), -1 };
                            }
                            else if (b->actionId == 8 && players.getLength() > 2) {
                                players.eraseUnordered(1);
                                st = { "Array::eraseUnordered", "O(1)", "O(1)", false, 0, players.getStepCount(), -1 };
                            }
                            else if (b->actionId == 9) {
                                players.reverse();
                                st = { "Array::reverse", "O(n)", "O(1)", true, 0, players.getStepCount(), -1 };
                            }
                            else if (b->actionId == 11) {
                                string q = ui.inputText.empty() ? "Salah" : ui.inputText;
                                st = players.linearSearch([&](const Player& p) { return p.name.find(q) != string::npos; });
                            }
                            else if (b->actionId == 12 || b->actionId == 13) {
                                players.quickSort([](const Player& p) { return p.id; }, false);
                                dispPlayers = players;
                                int targetId = parseIntOrDefault(ui.inputText, 18);
                                st = (b->actionId == 12) ? players.binarySearchIter(targetId, [](const Player& p) { return p.id; })
                                                         : players.binarySearchRec(targetId, [](const Player& p) { return p.id; });
                            }
                            else if (b->actionId == 14) {
                                players.mergeSort(goalKey, false);
                                dispPlayers = players;
                                int targetGoals = parseIntOrDefault(ui.inputText, 9);
                                st = players.firstOccurrence(targetGoals, goalKey);
                            }
                            ui.startAnimation(st, players.getStepCount());
                        }
                    }
                }
                else if (ui.activeTab == 2) {
                    for (auto& b : llButtons) {
                        if (!b.isClicked(mousePos)) continue;
                        if (b.actionId == 201) events.pushBack({ 82, "GOAL", "Vini Jr", "Real Madrid" });
                        else if (b.actionId == 202) events.deleteFirst();
                        else if (b.actionId == 203) rounds.movePrev();
                        else if (b.actionId == 204) rounds.moveNext();
                        else if (b.actionId == 205) fixtures.rotateNext();
                    }
                }
            }
        }

        window.clear(Color(16, 20, 32));
        ui.drawHeader(window);
        for (auto& b : navButtons) b.draw(window, mousePos);

        if (ui.activeTab == 0) {
            for (auto& b : toolbarButtons) b.draw(window, mousePos);
            for (auto& b : searchButtons) b.draw(window, mousePos);
            ui.drawAnimatedCards<Team>(window, dispTeams, teams, ptsKey,
                [](const Team& t) { return t.name + "  (ID: " + to_string(t.id) + ")"; },
                [](const Team& t) {
                    return "MP: " + to_string(t.played()) + " | W: " + to_string(t.won) +
                           "  D: " + to_string(t.drawn) + "  L: " + to_string(t.lost) +
                           " | GD: " + to_string(t.gd());
                });
            ui.drawSidePanel(window, teams.getSize(), teams.getLength());
        }
        else if (ui.activeTab == 1) {
            for (auto& b : toolbarButtons) b.draw(window, mousePos);
            for (auto& b : searchButtons) b.draw(window, mousePos);
            ui.drawAnimatedCards<Player>(window, dispPlayers, players, goalKey,
                [](const Player& p) { return p.name + "  [" + p.posStr() + " | ID: " + to_string(p.id) + "]"; },
                [](const Player& p) {
                    string uStat = (p.pos == Position::GK)
                        ? ("Union Saves: " + to_string(p.extra.saves))
                        : ("Union Pass: " + to_string((int)p.extra.passAccuracy) + "%");
                    return p.team + " | Goals: " + to_string(p.goals) + " | Assists: " + to_string(p.assists) + " | " + uStat;
                });
            ui.drawSidePanel(window, players.getSize(), players.getLength());
        }
        else {
            for (auto& b : llButtons) b.draw(window, mousePos);
            ui.drawLinkedListsView(window, events, rounds, fixtures);
        }

        window.display();
    }
    return 0;
}
