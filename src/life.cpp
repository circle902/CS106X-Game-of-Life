/**
 * File: life.cpp
 * --------------
 * Implements the Game of Life.
 */

#include <iostream>  // for cout
#include <fstream>
#include <string>
using namespace std;

#include "console.h" // required of all files that contain the main function
#include "simpio.h"  // for getLine
#include "gevent.h" // for mouse event detection
#include "gtimer.h"
#include "strlib.h"
#include "grid.h"
#include "life-constants.h"  // for kMaxAge
#include "life-graphics.h"   // for class LifeDisplay


static void welcome() {
    cout << "Welcome to the game of Life, a simulation of the lifecycle of a bacteria colony." << endl;
    cout << "Cells live and die by the following rules:" << endl << endl;
    cout << "\tA cell with 1 or fewer neighbors dies of loneliness" << endl;
    cout << "\tLocations with 2 neighbors remain stable" << endl;
    cout << "\tLocations with 3 neighbors will spontaneously create life" << endl;
    cout << "\tLocations with 4 or more neighbors die of overcrowding" << endl << endl;
    cout << "In the animation, new cells are dark and fade to gray as they age." << endl << endl;
    getLine("Hit [enter] to continue....   ");
}

string dicChoose(){
    cout << "You can start your colony with random cells or read from a prepared file." << endl;
    cout << "Enter name of colony file (or RETURN to seed randomly): " << endl;
    string address;
    getline(cin,address);
    return address;
}
/**
 *依据用户选择的模式进行文件打开或随机grid生成。
 * 将grid作为引用参数返回。
 */
void GridGeneration(Grid<int>& grid, string address){
    ifstream input;
    input.open("res/files/" + address);
    while(input.fail() && address != ""){
        cout << "Wrong! There is no this dic, please again" << endl;
        address = dicChoose();
        input.open("res/files/" + address);
    }
    if(address == ""){
        int row = randomInteger(40,60);
        int col = randomInteger(40,60);
        grid.resize(row,col);
        for(int i =0; i < row; i++){
            for(int j = 0; j < col; j++){
                grid[i][j] = randomInteger(0,1);
            }
        }

    }else{
            string line;
            while (getline(input, line)){
            int row;
            int col;
            if (line[0] == '#'){
                continue;
            }else if(isdigit(line[0])){
                row = stoi(line);
                getline(input, line);
                col = stoi(line);
                grid.resize(row,col);
            }else{
                for(int i = 0; i < row; i++){
                    for(int j = 0; j < col; j++){
                        if(line[j] != '-'){
                            grid[i][j] = 1;
                        }
                    }
                 getline(input, line);
                }
            }
        }

    }
        input.close();
}
/**
 * 遍历grid内容并进行二维打印
 */
void showGrid(const Grid<int>& grid){
    string str = grid.toString2D();
    cout << str << "\n" << endl;

}
/**
 * 使用display相关功能进行绘图
 */
void displayGrid(Grid<int> &grid, LifeDisplay &display){
    display.repaint();
    for(int i = 0; i < grid.numRows(); i++){
        for(int j = 0; j < grid.numCols(); j++){
            display.drawCellAt(i, j, grid[i][j]);
        }
    }
}

int isCell(int i){
    return i != 0;
}

int neighborNumber(const Grid<int> &grid, int i, int j){
    int num = -isCell(grid[i][j]);
    for(int a = i-1; a <= i+1; a++){
        for(int b = j-1; b <= j+1; b++){
            if(grid.inBounds(a,b)){
                num += isCell(grid[a][b]);
            }
        }
    }
    return num;
}

/**
 * 繁殖函数，计算下一代并进行返回。
 */
int Breeding(Grid<int>& oldgrid, Grid<int>& newgrid) {
    int flag;
    for(int i = 0; i < oldgrid.numRows(); i++){
        for(int j = 0; j < oldgrid.numCols(); j++){
            if(neighborNumber(oldgrid,i,j) <= 1){
                newgrid[i][j] = 0;
            }else if(neighborNumber(oldgrid,i,j) == 2 && isCell(oldgrid[i][j])){
                newgrid[i][j] += 1;
            }else if(neighborNumber(oldgrid,i,j) == 3){
                newgrid[i][j] += 1;
            }else if(neighborNumber(oldgrid,i,j) >= 4){
                newgrid[i][j] = 0;
            }
            if(newgrid[i][j] > kMaxAge){
                newgrid[i][j] = 13;
            }
        }
    }
    flag = (newgrid != oldgrid);
    oldgrid = newgrid;
    return flag;
}




/**
 * Function: main
 * --------------
 * Provides the entry point of the entire program.
 */


static void runAnimation(LifeDisplay& display, Grid<int>& grid, Grid<int>& newgrid, int ms) {
    int flag = 0;
    if(ms == 0){
        ms = 100;
        flag = 1;
    }
    GTimer timer(ms);
    timer.start();
    while (true) {
        GEvent event = waitForEvent(TIMER_EVENT + MOUSE_EVENT);
        if (event.getEventClass() == TIMER_EVENT){
            if(!Breeding(grid, newgrid)){
                break;
            }
            if(flag == 1){
                string a;
                cout << "Please return to advance [or type out 'quit' to end]: " << endl;
                getline(cin,a);
                if(a == "quit"){
                    break;
                }
            }
            // showGrid(newgrid);
            displayGrid(newgrid, display);
        } else if (event.getEventType() == MOUSE_PRESSED) {
            break;
        }
    }
    timer.stop();
}

int modeChoose(){
    int a;
    int b;
    cout << "You choose how fast to run the simulation." << endl;
    cout << "1 = As fast as this chip can go!" << endl;
    cout << "2 = Not too fast, this is a school zone."  << endl;
    cout << "3 = Nice and slow so I can watch everything that happens." << endl;
    cout << "4 = Require enter key be pressed before advancing to next generation."  << endl;
    cout << "Enter an integer: " << endl;
    cin >> a;
    cout << "Your choice: " << a << endl;
    do{
        if(a == 1){
            b = 100;
        }else if(a == 2){
            b = 500;
        }else if (a == 3){
            b = 1000;
        }else if(a == 4){
            b = 0;
        }else{
            cout << "Please enter a number between 1 and 4!" << endl;
            cin >> a;
        }
    }while(a < 1 || a > 4);
    return b;
}

string continueSet(){
    string str;
    cout << "Would you like to run another? " << endl;
    cin >> str;
    do{
        if(str != "no" && str != "yes"){
            cout << "Please enter 'yes' or 'no'." << endl;
            cin >> str;
        }
    }while(str != "no" && str != "yes");
        return str;
}
int main() {
    string str = "yes";
    LifeDisplay display;
    display.setTitle("Game of Life");
    welcome();
    while(str == "yes"){
        Grid<int> grid;
        GridGeneration(grid, dicChoose());
        int row = grid.numRows();
        int col = grid.numCols();
        Grid<int> newgrid(row,col);
        display.setDimensions(row, col);
        displayGrid(grid, display);
        runAnimation(display, grid, newgrid, modeChoose());
        str = continueSet();
    }
    return 0;
}
