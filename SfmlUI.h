#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include "Models.h"
#include "ArrayDS.h"
#include "LinkedDS.h"

using namespace std;
using namespace sf;

struct UIButton {
    RectangleShape box;
    Text label;
    int actionId;

    UIButton(Font& font, string text, float x, float y, float w, float h, int id, Color bg = Color(36, 44, 66))
        : actionId(id) {
        box.setPosition(x, y);
        box.setSize({ w, h });
        box.setFillColor(bg);
        box.setOutlineThickness(1.5f);
        box.setOutlineColor(Color(70, 90, 130));

        label.setFont(font);
        label.setString(text);
        label.setCharacterSize(13);
        label.setFillColor(Color::White);
        FloatRect b = label.getLocalBounds();
        label.setPosition(x + (w - b.width) / 2.f - b.left, y + (h - b.height) / 2.f - b.top);
    }

    bool isClicked(Vector2f mousePos) const {
        return box.getGlobalBounds().contains(mousePos);
    }

    void draw(RenderWindow& win, Vector2f mousePos) {
        box.setOutlineColor(box.getGlobalBounds().contains(mousePos) ? Color(0, 220, 255) : Color(70, 90, 130));
        win.draw(box);
        win.draw(label);
    }
};

class SfmlUI {
public:
    Font font;
    int activeTab = 0;
    string inputText = "";
    bool inputFocused = false;
    RectangleShape inputBox;

    bool isAnimating = false;
    int currentStep = 0;
    Clock stepClock;
    float stepDelay = 0.32f;
    AlgoStats lastStats;
    float cardY[20];

    SfmlUI() {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            font.loadFromFile("C:/Windows/Fonts/segoeui.ttf");
        }
        for (int i = 0; i < 20; i++) cardY[i] = 135.f + i * 58.f;

        inputBox.setPosition(895.f, 425.f);
        inputBox.setSize({ 360.f, 38.f });
        inputBox.setFillColor(Color(20, 26, 42));
        inputBox.setOutlineThickness(2.f);
    }

    void resetPositions(int count) {
        for (int i = 0; i < count && i < 20; i++)
            cardY[i] = 135.f + i * 58.f;
    }

    void startAnimation(const AlgoStats& st, int totalSteps) {
        lastStats = st;
        currentStep = 0;
        isAnimating = (totalSteps > 0);
        stepClock.restart();
    }

    void handleTextEvent(Uint32 unicode) {
        if (!inputFocused) return;
        if (unicode == 8 && !inputText.empty()) {
            inputText.pop_back();
        } else if (unicode >= 32 && unicode < 127 && inputText.size() < 22) {
            inputText += static_cast<char>(unicode);
        }
    }

    void drawArrow(RenderWindow& win, Vector2f p1, Vector2f p2, Color col, bool doubleHead = false) {
        Vertex line[] = { Vertex(p1, col), Vertex(p2, col) };
        win.draw(line, 2, Lines);

        float angle = atan2(p2.y - p1.y, p2.x - p1.x);
        float headLen = 9.f;
        Vertex head1[] = { Vertex(p2, col), Vertex({ p2.x - headLen * cos(angle - 0.45f), p2.y - headLen * sin(angle - 0.45f) }, col) };
        Vertex head2[] = { Vertex(p2, col), Vertex({ p2.x - headLen * cos(angle + 0.45f), p2.y - headLen * sin(angle + 0.45f) }, col) };
        win.draw(head1, 2, Lines);
        win.draw(head2, 2, Lines);

        if (doubleHead) {
            Vertex back1[] = { Vertex(p1, col), Vertex({ p1.x + headLen * cos(angle - 0.45f), p1.y + headLen * sin(angle - 0.45f) }, col) };
            Vertex back2[] = { Vertex(p1, col), Vertex({ p1.x + headLen * cos(angle + 0.45f), p1.y + headLen * sin(angle + 0.45f) }, col) };
            win.draw(back1, 2, Lines);
            win.draw(back2, 2, Lines);
        }
    }

    void drawHeader(RenderWindow& win) {
        RectangleShape topBar({ 1280.f, 65.f });
        topBar.setFillColor(Color(24, 30, 48));
        win.draw(topBar);

        Text title("FOOTBALL TOURNAMENT & DATA STRUCTURES (CF216)", font, 19);
        title.setStyle(Text::Bold);
        title.setFillColor(Color(0, 225, 255));
        title.setPosition(25.f, 20.f);
        win.draw(title);
    }

    void drawSidePanel(RenderWindow& win, int cap, int len) {
        RectangleShape hud({ 360.f, 265.f });
        hud.setPosition(895.f, 135.f);
        hud.setFillColor(Color(25, 31, 48));
        hud.setOutlineThickness(2.f);
        hud.setOutlineColor(Color(155, 95, 235));
        win.draw(hud);

        Text hTitle("COMPLEXITY & MEMORY HUD", font, 15);
        hTitle.setStyle(Text::Bold);
        hTitle.setFillColor(Color(185, 130, 255));
        hTitle.setPosition(912.f, 146.f);
        win.draw(hTitle);

        auto drawLine = [&](string lbl, string val, float y, Color c) {
            Text t1(lbl, font, 14);
            t1.setFillColor(Color(170, 180, 200));
            t1.setPosition(912.f, y);
            win.draw(t1);

            Text t2(val, font, 14);
            t2.setStyle(Text::Bold);
            t2.setFillColor(c);
            t2.setPosition(1042.f, y);
            win.draw(t2);
        };

        drawLine("Algorithm:", lastStats.name.empty() ? "Ready" : lastStats.name, 180.f, Color(0, 225, 255));
        drawLine("Time Big-O:", lastStats.timeBigO.empty() ? "-" : lastStats.timeBigO, 212.f, Color(255, 210, 50));
        drawLine("Space Big-O:", lastStats.spaceBigO, 244.f, Color(50, 220, 120));
        drawLine("Stable:", lastStats.stable ? "YES" : "NO", 276.f, lastStats.stable ? Color(50, 220, 120) : Color(255, 80, 95));
        drawLine("Comparisons:", to_string(lastStats.comparisons), 308.f, Color(255, 210, 50));
        drawLine("Swaps/Shifts:", to_string(lastStats.swaps), 340.f, Color(255, 80, 95));
        drawLine("Array Cap/Len:", to_string(cap) + " / " + to_string(len), 370.f, Color::White);

        inputBox.setOutlineColor(inputFocused ? Color(0, 225, 255) : Color(70, 90, 130));
        win.draw(inputBox);

        string displayStr = inputText.empty()
            ? "Click here to type ID or Name..."
            : ("Target Input: " + inputText + (inputFocused ? "|" : ""));
        Text inTxt(displayStr, font, 13);
        inTxt.setFillColor(inputText.empty() ? Color(130, 145, 165) : Color(255, 215, 60));
        inTxt.setPosition(907.f, 435.f);
        win.draw(inTxt);
    }

    template <typename T>
    void drawAnimatedCards(RenderWindow& win, DynamicArray<T>& displayArr, const DynamicArray<T>& sourceArr,
                           function<int(const T&)> key, function<string(const T&)> titleFn,
                           function<string(const T&)> subFn) {
        int totalSteps = sourceArr.getStepCount();
        AnimStep activeStep;

        if (isAnimating && currentStep < totalSteps) {
            activeStep = sourceArr.getStep(currentStep);
            if (stepClock.getElapsedTime().asSeconds() >= stepDelay) {
                if (activeStep.action == AnimAction::SWAP && activeStep.a >= 0 && activeStep.b >= 0) {
                    swap(displayArr[activeStep.a], displayArr[activeStep.b]);
                    swap(cardY[activeStep.a], cardY[activeStep.b]);
                } else if (activeStep.action == AnimAction::SHIFT && activeStep.a >= 0 && activeStep.b >= 0) {
                    displayArr[activeStep.b] = displayArr[activeStep.a];
                }
                currentStep++;
                stepClock.restart();
                if (currentStep >= totalSteps) {
                    isAnimating = false;
                    displayArr = sourceArr;
                }
            }
        }

        int maxVal = 1;
        for (int i = 0; i < displayArr.getLength(); i++)
            maxVal = max(maxVal, key(displayArr[i]));

        for (int i = 0; i < displayArr.getLength() && i < 10; i++) {
            float targetY = 135.f + i * 58.f;
            cardY[i] += (targetY - cardY[i]) * 0.18f;

            Color borderCol(55, 70, 100);
            string badge = "";

            if (isAnimating) {
                if (activeStep.action == AnimAction::COMPARE && (i == activeStep.a || i == activeStep.b)) {
                    borderCol = Color(255, 210, 50); badge = "COMPARE";
                } else if (activeStep.action == AnimAction::SWAP && (i == activeStep.a || i == activeStep.b)) {
                    borderCol = Color(255, 75, 90); badge = "SWAP";
                } else if (activeStep.action == AnimAction::SHIFT && (i == activeStep.a || i == activeStep.b)) {
                    borderCol = Color(0, 220, 255); badge = "SHIFT";
                } else if (activeStep.action == AnimAction::PIVOT) {
                    if (i == activeStep.aux) { borderCol = Color(180, 110, 255); badge = "MID / PIVOT"; }
                    else if (i >= activeStep.a && i <= activeStep.b) { borderCol = Color(0, 170, 210); }
                } else if (activeStep.action == AnimAction::FOUND && i == activeStep.a) {
                    borderCol = Color(46, 213, 115); badge = "FOUND!";
                }
            } else if (lastStats.foundIndex == i) {
                borderCol = Color(46, 213, 115); badge = "FOUND!";
            }

            RectangleShape card({ 845.f, 48.f });
            card.setPosition(25.f, cardY[i]);
            card.setFillColor(Color(28, 35, 54));
            card.setOutlineThickness(2.2f);
            card.setOutlineColor(borderCol);
            win.draw(card);

            int v = key(displayArr[i]);
            float barW = max(8.f, (static_cast<float>(v) / maxVal) * 240.f);
            RectangleShape bar({ barW, 14.f });
            bar.setPosition(445.f, cardY[i] + 17.f);
            bar.setFillColor(borderCol == Color(55, 70, 100) ? Color(0, 190, 230) : borderCol);
            win.draw(bar);

            Text tMain(to_string(i + 1) + ".  " + titleFn(displayArr[i]), font, 14);
            tMain.setStyle(Text::Bold);
            tMain.setFillColor(Color::White);
            tMain.setPosition(40.f, cardY[i] + 6.f);
            win.draw(tMain);

            Text tSub(subFn(displayArr[i]), font, 12);
            tSub.setFillColor(Color(160, 175, 195));
            tSub.setPosition(40.f, cardY[i] + 27.f);
            win.draw(tSub);

            Text tVal(to_string(v), font, 15);
            tVal.setStyle(Text::Bold);
            tVal.setFillColor(Color(255, 215, 60));
            tVal.setPosition(700.f, cardY[i] + 14.f);
            win.draw(tVal);

            if (!badge.empty()) {
                Text tBadge(badge, font, 12);
                tBadge.setStyle(Text::Bold);
                tBadge.setFillColor(borderCol);
                tBadge.setPosition(750.f, cardY[i] + 15.f);
                win.draw(tBadge);
            }
        }
    }

    void drawLinkedListsView(RenderWindow& win, const SinglyEventList& events,
                             const DoublyRoundList& rounds, const CircularFixtureList& fixtures) {
        Text sTitle("1. SINGLY LINKED LIST (Live Match Timeline - O(1) Tail Insert)", font, 16);
        sTitle.setStyle(Text::Bold);
        sTitle.setFillColor(Color(255, 210, 50));
        sTitle.setPosition(25.f, 135.f);
        win.draw(sTitle);

        float x = 25.f, y = 170.f;
        auto eNode = events.getHead();
        while (eNode && x < 1100.f) {
            RectangleShape box({ 185.f, 55.f });
            box.setPosition(x, y);
            box.setFillColor(Color(28, 38, 60));
            box.setOutlineThickness(2.f);
            box.setOutlineColor(Color(0, 210, 255));
            win.draw(box);

            Text txt(to_string(eNode->data.minute) + "' " + eNode->data.type + "
" + eNode->data.player, font, 13);
            txt.setFillColor(Color::White);
            txt.setPosition(x + 10.f, y + 10.f);
            win.draw(txt);

            if (eNode->next) drawArrow(win, { x + 185.f, y + 27.f }, { x + 225.f, y + 27.f }, Color(0, 210, 255));
            else {
                Text nullTxt("NULL", font, 14);
                nullTxt.setFillColor(Color(255, 80, 95));
                nullTxt.setPosition(x + 195.f, y + 18.f);
                win.draw(nullTxt);
            }
            x += 225.f;
            eNode = eNode->next;
        }

        Text dTitle("2. DOUBLY LINKED LIST (Rounds History Browser - Prev <-> Next)", font, 16);
        dTitle.setStyle(Text::Bold);
        dTitle.setFillColor(Color(255, 210, 50));
        dTitle.setPosition(25.f, 265.f);
        win.draw(dTitle);

        x = 25.f; y = 300.f;
        auto rNode = rounds.getHead();
        while (rNode && x < 1100.f) {
            bool isCurr = (rNode == rounds.getCurrent());
            RectangleShape box({ 220.f, 60.f });
            box.setPosition(x, y);
            box.setFillColor(isCurr ? Color(35, 75, 65) : Color(28, 38, 60));
            box.setOutlineThickness(isCurr ? 3.f : 1.5f);
            box.setOutlineColor(isCurr ? Color(46, 213, 115) : Color(120, 135, 165));
            win.draw(box);

            Text txt("Round " + to_string(rNode->roundNum) + "
" + rNode->summary, font, 13);
            txt.setFillColor(Color::White);
            txt.setPosition(x + 10.f, y + 12.f);
            win.draw(txt);

            if (rNode->next) drawArrow(win, { x + 220.f, y + 30.f }, { x + 265.f, y + 30.f }, Color(46, 213, 115), true);
            x += 265.f;
            rNode = rNode->next;
        }

        Text cTitle("3. CIRCULAR LINKED LIST (Round-Robin Fixture Rotation Wheel)", font, 16);
        cTitle.setStyle(Text::Bold);
        cTitle.setFillColor(Color(255, 210, 50));
        cTitle.setPosition(25.f, 405.f);
        win.draw(cTitle);

        auto fHead = fixtures.getHead();
        int n = fixtures.size();
        if (fHead && n > 0) {
            Vector2f center(360.f, 565.f);
            float radius = 115.f;
            vector<Vector2f> pts;
            auto curr = fHead;

            for (int i = 0; i < n; i++) {
                float ang = -1.5708f + (2.f * 3.14159f * i) / n;
                pts.push_back({ center.x + radius * cos(ang), center.y + radius * sin(ang) });
                curr = curr->next;
            }
            for (int i = 0; i < n; i++) {
                drawArrow(win, pts[i], pts[(i + 1) % n], Color(180, 110, 255));
            }
            curr = fHead;
            for (int i = 0; i < n; i++) {
                bool active = (curr == fixtures.getPointer());
                RectangleShape nodeBox({ 125.f, 36.f });
                nodeBox.setPosition(pts[i].x - 62.f, pts[i].y - 18.f);
                nodeBox.setFillColor(active ? Color(120, 55, 190) : Color(28, 38, 60));
                nodeBox.setOutlineThickness(2.f);
                nodeBox.setOutlineColor(active ? Color(255, 210, 50) : Color(165, 94, 234));
                win.draw(nodeBox);

                Text t(curr->teamName, font, 13);
                t.setStyle(Text::Bold);
                t.setFillColor(Color::White);
                t.setPosition(pts[i].x - 52.f, pts[i].y - 10.f);
                win.draw(t);
                curr = curr->next;
            }
        }
    }
};
