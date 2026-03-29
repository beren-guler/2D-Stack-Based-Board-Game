#include "CharStack.h"
#include "Board.h"

#include <chrono>
#include <iostream>
#include <string>
#include <fstream>


using namespace std;

Node::Node():stack(0),right(nullptr), left(nullptr), down(nullptr), up(nullptr){}
Node::Node(int capacity):stack(capacity), right(nullptr), left(nullptr), down(nullptr), up(nullptr){}



//Public Member Functions of Board.h
Board::Board(ifstream & input): head(nullptr) {
    //Constructor: Takes an input file stream as reference parameter and
    //builds the 2D four-way linked list from that file stream as explained previously.
    string line;
    Node* PrevRowHead = nullptr;

    while (getline(input, line)) {
        Node * currentRowHead = nullptr;
        Node * lastAddedNode = nullptr;

        for (int i = 0; i < line.length(); i++) {
            int capacity = line[i] -'0';
            Node * currentNode = new Node(capacity);
            if (i == 0) {
                if (head == nullptr) head = currentNode;
                currentRowHead = currentNode;
                if (PrevRowHead != nullptr) {
                    PrevRowHead->down = currentRowHead;
                    currentRowHead->up = PrevRowHead;
                }
            }
            else {
                lastAddedNode->right = currentNode;// since i != 0, lastAddedNode is not nullptr so it is fine
                currentNode->left = lastAddedNode;
                if (PrevRowHead != nullptr) {

                    currentNode->up = lastAddedNode->up->right;
                    if (currentNode->up != nullptr) {
                        lastAddedNode->up->right->down = currentNode;
                    }
                }
            }
            lastAddedNode = currentNode;
        }
        PrevRowHead = currentRowHead;
    }
}

void Board::deleteAll() {
    //deleteAll: Deallocates all dynamically allocated nodes in the data structure and sets head to NULL.
    //I need to delete a matrix row by row in order to deletion be safe
    Node * current_row = head;

    while (current_row != nullptr) { // until all rows deleted
        Node * next_row = current_row->down;
        Node * current_node = current_row;

        //deleting the current row only goint to right
        while (current_node != nullptr) {
            Node * next_node = current_node->right;
            delete current_node;
            current_node = next_node;
        }
        current_row = next_row; // move to the next row
    }
     head = nullptr; // head to set zero for no memory leak
}
int Board::makeMove(char player, string path) {
    //Takes a player character and a path string as parameters.
    //Navigates the board from top-left according to the path and
    //attempts to push the player's piece onto the destination node's stack.
    //Returns an integer indicating the result:
    //0 if the piece is placed successfully,
    //1 if the destination stack is full,
    //2 if the destination node is flat, and
    //3 if the path goes out of the board bounds.
    Node* current = head;
    int len = path.length();
    for (int i = 0; i < len; i++) {
        char move = path[i];

        if (move == 'r') {
            if (current->right == nullptr) return 3;
            current = current->right;
        }
        else if (move == 'l') {
            if (current->left == nullptr) return 3;
            current = current->left;
        }
        else if (move == 'd') {
            if (current->down == nullptr) return 3;
            current = current->down;
        }
        else if (move == 'u') {
            if (current->up == nullptr) return 3;
            current = current->up;
        }

    }
    //is Stack Flat checkpoint
    if (current->stack.isEmpty() && current->stack.isFull()) return 2;
    //isFull checkpoint
    if (current->stack.isFull()) return 1;

    //now everythink is fine you can push
    current->stack.push(player);
    return 0;

}
bool Board::allFull() {
    //Returns true if stacks of all of the nodes in the board are full or flat, false otherwise.
    Node * currentRowHead = head;


    while (currentRowHead != nullptr) {
        Node * currentNode= currentRowHead;
        //checking if the CurrentRow isFull
        while (currentNode!= nullptr) {
            if (!currentNode->stack.isFull()) {


                return false;
            }
            currentNode = currentNode->right;
        }
        currentRowHead = currentRowHead->down;
    }
    return true;
}
void Board::displayNode(Node *currentNode) {
    // currentNode is flat
    if ((currentNode->stack).isEmpty() && (currentNode->stack).isFull()) {
        cout<< "X";
    }
    //currentNode is empty but can be filled
    else if ((currentNode->stack).isEmpty()) {
        cout << "-" ;
    }
    //currentNode is not empty so display the most recent char
    else {
        cout << whatIsTop(currentNode);

    }
}
char Board::whatIsTop(Node * currentNode) {
    char topPiece= ' ';

    if (currentNode->stack.pop(topPiece)){
        currentNode->stack.push(topPiece);//don't forget to add the top piece back
        return topPiece;// if top piece is white, otherwise black

    }
    return ' ';
}
void Board::display() {
    //Displays the current state of the board row by row.
    //Each node shows the top piece of its stack, or '-' if empty, or 'X' if originally flat.
    Node * currentRowhead = head;

    while (currentRowhead != nullptr) {
        Node * currentNode = currentRowhead;
        while (currentNode != nullptr) {
            displayNode(currentNode);
            currentNode = currentNode->right;
        }
        cout << endl;
        currentRowhead = currentRowhead->down;
    }
}
int Board::countTop(char player) {
    //Takes a player character as parameter and
    //returns the number of nodes whose stacks' top piece belongs to that player.

    int count = 0;
    Node * currentRowHead = head;
    while (currentRowHead != nullptr) {
        Node * currentNode = currentRowHead;
        while (currentNode != nullptr) {
            if (whatIsTop(currentNode) == player) {
                count++;
            }
            currentNode = currentNode->right;
        }
        currentRowHead = currentRowHead->down;
    }
    return count;
}
