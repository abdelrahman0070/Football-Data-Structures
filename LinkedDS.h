#pragma once
#include <iostream>
#include <string>
#include "Models.h"

using namespace std;

class SinglyEventList {
public:
    struct Node {
        MatchEvent data;
        Node* next = nullptr;
        Node(const MatchEvent& e) : data(e) {}
    };

private:
    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    ~SinglyEventList() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void pushBack(const MatchEvent& e) {
        Node* n = new Node(e);
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    bool deleteFirst() {
        if (!head) return false;
        Node* tmp = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete tmp;
        count--;
        return true;
    }

    Node* getHead() const { return head; }
    int size() const { return count; }
};

class DoublyRoundList {
public:
    struct Node {
        int roundNum;
        string summary;
        Node* prev = nullptr;
        Node* next = nullptr;
        Node(int r, string s) : roundNum(r), summary(s) {}
    };

private:
    Node* head = nullptr;
    Node* tail = nullptr;
    Node* current = nullptr;

public:
    ~DoublyRoundList() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void addRound(int r, string summary) {
        Node* n = new Node(r, summary);
        if (!head) head = tail = current = n;
        else {
            tail->next = n;
            n->prev = tail;
            tail = n;
            current = n;
        }
    }

    bool moveNext() {
        if (current && current->next) { current = current->next; return true; }
        return false;
    }

    bool movePrev() {
        if (current && current->prev) { current = current->prev; return true; }
        return false;
    }

    Node* getCurrent() const { return current; }
    Node* getHead() const { return head; }
};

class CircularFixtureList {
public:
    struct Node {
        string teamName;
        Node* next = nullptr;
        Node(string name) : teamName(name) {}
    };

private:
    Node* head = nullptr;
    Node* pointer = nullptr;
    int count = 0;

public:
    ~CircularFixtureList() {
        if (!head) return;
        Node* curr = head->next;
        while (curr != head) {
            Node* tmp = curr;
            curr = curr->next;
            delete tmp;
        }
        delete head;
    }

    void addTeam(string name) {
        Node* n = new Node(name);
        if (!head) {
            head = pointer = n;
            n->next = head;
        } else {
            Node* tail = head;
            while (tail->next != head) tail = tail->next;
            tail->next = n;
            n->next = head;
        }
        count++;
    }

    void rotateNext() {
        if (pointer) pointer = pointer->next;
    }

    Node* getHead() const { return head; }
    Node* getPointer() const { return pointer; }
    int size() const { return count; }
};
