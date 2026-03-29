#ifndef BOARD_H
#define BOARD_H

#include <iosfwd>
#include <fstream>
#include "CharStack.h"
using namespace std;



struct Node
{
    CharStack stack;
    Node *right;
    Node *left;
    Node *down;
    Node *up;
    Node();
    Node(int capacity);

};

class Board {
    private:
        Node * head;
        void displayNode(Node*currentNode);
        char whatIsTop(Node * currentNode);

    public:
        Board(ifstream & input);
        void deleteAll();
        int makeMove(char player, string path);
        bool allFull();
        void display();
        int countTop(char player);






};

#endif //BOARD_H