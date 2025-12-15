////////////////////////////////////////
// Noah Wanless, Noah Bleeker
// CS 171
// 12/12/2023
// Here we have the game of Minesweeper, where the player looks for mines by breaking and revealing tiles, flaging bombs, and revealing
// large number of blank spaces when a blank space is hit. The program also has other features like a move counter, score system and a score board,
// and a colored board for easier readablity.
////////////////////////////////////////

#include <iostream>
#include <ctime>
#include <random>
#include <cstdlib>  //adds operations like powers
#include <string>   //strings and manupluating them
#include <cctype>   // adds character manupulation functions
#include <stdio.h>  // colors? its one of these two
#include <stdlib.h> //adds colors for text
#include <fstream>  //addes file stuff, input and output from files
#include <iomanip>  // adds presion function and setw function and more
#include <vector>   //adds guess what, vectors
using namespace std;
const int boardSize = 15; // determines board size of the game, if this value is changed eveything elese will adapt to the change with no further changes to work

// Refrences:
/*
Reference #1:
all the file work (the entire 'fileEditor' function) and work with vectors (which was used in the 'exposingCoveredsquares' and 'fileEditor' function)
was done with help of the textbook (Introduction to Programming and Data Structures with c++ 5e), specficly chapters 13 (file input and output) and 12 (vectors)

Reference #2:
the work with changing the color of the console output was done with the help of cplusplus.com here:
https://cplusplus.com/forum/beginner/88433/

Reference #3:
the numersous times that we used stoi was done with the help of cplusplus.com here:
https://cplusplus.com/reference/string/stoi/?kw=stoi

Reference #4:
the few times we used to_string was done with the help of cplusplus.com here:
https://cplusplus.com/reference/string/to_string/
*/

void fill(int Array[boardSize][boardSize], int Num); // function: fills any array of boardsize by boardsize with num
// how we use it: used to fill all four of our starting arrays with zeros so they are intialized with a value that can be manupulated.
// and also because for the flags and coveredornot array's the starting state they should be in any given game should be filled with zeros

void displayArray(int Array[boardSize][boardSize]); // function: displays any arry of boardsize by boardsize
// how we use it: was used for testing purposes to see all arrays in there starting state, even those which are hidden from the user.

void bombField(int Array[boardSize][boardSize]); // function: takes the an array and randomly gives points values of one, while simultaniously increasing
// numberofbombstotal so the total bombs added is recorded to check win condition later.
// how we use it: is used to randomly add 1's to the bomb array to populate it with bombs, 0's are no bomb, 1's are a bomb

int countBombs(int Bombs[boardSize][boardSize]); //this function is used to count bombs after the first move is completed.

void dispBoard(int numbers[boardSize][boardSize], int Covered[boardSize][boardSize], int flags[boardSize][boardSize], int bombs[boardSize][boardSize], int Moves); // function: takes all array's for the program along with the number of moves the player has made, and reads what information should be displayed to the user or not, and then displays it
// how we use it: every turn this board is updated with the players most recent move, uses the coveredornotarray to see where it should display an entry from the bombs array or the flags array or the numbers array

void numField(int bombs[boardSize][boardSize], int numbers[boardSize][boardSize]); // function: fills number array for each entry with the number of bombs in the 8 squares around the same entry in the bomb array
// how we use it: used to make populate the number feild with the correct numbers based on bomb feild.

void exposingCoveredsquares(int numbers[boardSize][boardSize], int coveredOrNotArray[boardSize][boardSize], string userInputC, string userInputR); // function: increases the number of exposed squares if a user clicks on a blank space that has neither a bomb nor a number on them, revealing all the connected blank spaces by taking in the users input
// and searching from there, and updating the coveredornot array as it goes so the correct spaces will be revealed when dispboard is used

void switchUserinputTouseableForm(string userInputmain, string &putX, string &putY); // funciton: takes the var userInputmain, and splits it in two in a form the program can use
// how we use the function: we use it to take the userInputmain that the user inputs and turn it into a form that the program can use

void fileEditor(int gameScore, string userName); // function: takes the gamescore and username and adds it to the score board file while also displaying it to the user
// how we use the function: takes the gamescore and username for each game played, and adds it to the scorebaord file, replacing a different entry in that file if it finds that the name is a repeat of one already entered

int main()
{
    bool playanother = true;
    while (playanother == true)
    {
        string userName;                     // user name for score board
        int numberOfbombsGuessedcorrect = 0; // if this var and the one bellow are equal then all bombs quessed correctly
        int numberOfbombsTotal = 0;
        cout << "Please enter your Name:";
        cin >> userName; // user inputs name
        string userInputC, userInputR;
        srand(time(NULL));
        double gameStarttime;
        double moveReal;
        int bombs[boardSize][boardSize];             // feild of bombs, 0 is no bomb, 1 is a bomb
        int numbers[boardSize][boardSize];           // feild of numbers based on bombs, each entry is the number of bombs found in the 8 squares around the same entry in bomb array
        int coveredOrNotArray[boardSize][boardSize]; // array of whether a spaces should be revealed to the user or not
        int flags[boardSize][boardSize];             // array of whether the user as flagged a certain space or not
        fill(bombs, 0);                              // makes bomb feild with 0's ie no starting bombs
        fill(numbers, 0);                            // fill numberfeild with 0's
        fill(flags, 0);                              // fill flags with 0's  ie not starting flags
        fill(coveredOrNotArray, 0);                  // fill covered with 0's, ie no square is uncovered
        bombField(bombs);        // adds bombs to the bomb field
        bool Stop = false;
        while (Stop == false)
        { // while stop is not true
            bool win = false;
            for (int move = 0; win == false; move++)
            { // increases move for score purposes and will end when win is set to true
                cout << endl;
                for (int i = 0; i < 20; i++)
                { // large number of new lines so the screen is full of old boards
                    cout << "\n";
                }
                dispBoard(numbers, coveredOrNotArray, flags, bombs, move); // displays board
                gameStarttime = time(0);                                   // start time is determined by current time
                cout << endl;
                cout << "Press F to flag/remove flag." << endl;
                cout << "Otherwise, input ' x ' coordinate and ' y ' coordinate ex: a07 " << endl; // user prompts
                cout << endl;
                string userInputmain; // user input
                string putX, putY;
                cin >> userInputmain; // example is a07,   column a, row 07
                bool flaggin = false;
                if ((userInputmain == "F") || (userInputmain == "f"))
                { // if user is flaging it switchs flaging to true and then asks user for input for the coordinate
                    flaggin = true;
                    cout << "Where do you want to put/remove the flag?" << endl;
                    cin >> userInputmain; // what collumn(for the flag)
                }
                switchUserinputTouseableForm(userInputmain, putX, putY); // user input is then placed into a form that the program can use in its functions
                //----------------------- end of loop conition checking and updating based on user input

                //the numersous times that we used stoi bellow was done with the help of cplusplus.com here:
                //https://cplusplus.com/reference/string/stoi/?kw=stoi

                if (move == 0)//It functions to move a 3x3 square of bombs to the top left so that the first selection will always be good.
                {
                    for (int y = (stoi(putY) - 1); y <= (stoi(putY) + 1); y++)
                    {
                        for (int x = (stoi(putX) - 1); x <= (stoi(putX) + 1); x++)
                        {
                            if (bombs[y][x] == 1)
                            {
                                bombs[y][x] = 0; // if the player is on the first move and selects a bomb, then that position is changed to not a bomb, and the bomb is moved to the top left corner. 
                                //this goes for the whole radius right around it.
                                bombs[(y - (stoi(putY))) + 1][(x - (stoi(putX))) + 1] = 1;
                            }
                        }
                    }
                    numberOfbombsTotal = countBombs(bombs);//estabelish win condition
                    numField(bombs, numbers);//create field of numbers to be uncovered.
                }
                if (flaggin == true)
                { // if user wants to flag a point
                    if (flags[stoi(putY)][stoi(putX)] == 0)
                    {
                        flags[stoi(putY)][stoi(putX)] = 1;
                    }
                    else
                    {
                        flags[stoi(putY)][stoi(putX)] = 0;
                    } // sets point on the flag array to flagged
                    if (bombs[stoi(putY)][stoi(putX)] == 1)
                    { // if it is on a point that is a bomb, then the number of correctly quessed bombs increases
                        numberOfbombsGuessedcorrect++;
                    }
                }
                else if (bombs[stoi(putY)][stoi(putX)] == 1)
                { // if user selected point is a bomb, ends game
                    cout << "Game Over!" << endl;
                    for (int y = 0; y < boardSize; y++)
                    {
                        for (int x = 0; x < boardSize; x++)
                        {
                            if (bombs[x][y] == 1)
                            { // goes through every position of the bomb array and if it is a bomb it reveals it for hte coveredornot array
                                coveredOrNotArray[x][y] = 1;
                            }
                        }
                    }
                    dispBoard(numbers, coveredOrNotArray, flags, bombs, move); // displays bomb with all bombs revealed
                    Stop = true;                                               // sets stop condition to true
                    break;                                                     // breaks out
                }
                else if ((numbers[stoi(putY)][stoi(putX)] != 0) && (bombs[stoi(putY)][stoi(putX)] == 0))
                {                                                  // if the user selected space is not a bomb and not a blank space then its a number
                    coveredOrNotArray[stoi(putY)][stoi(putX)] = 1; // then covered or not array is updated
                }
                else if ((numbers[stoi(putY)][stoi(putX)]) == 0)
                { // if a blank space then calls exposing blank squares
                    exposingCoveredsquares(numbers, coveredOrNotArray, putX, putY);
                }
                moveReal = move; // real move updated for score purposes
                if (numberOfbombsGuessedcorrect == numberOfbombsTotal)
                { // checks if game is over
                    cout << "Good job, you won the game!" << endl;
                    Stop = true; // sets these to true to end game and then breaks out
                    win = true;
                    break;
                }
                //----------------------- end of checking conditions and whatnot
            }
        }                                                      //----------------------- end of loop
        double gameStoptime = time(0);                         // the time the game stops is found
        double timeTakentoPlay = gameStoptime - gameStarttime; // finds total time to play
        double gameScore = (timeTakentoPlay)*moveReal;         // score is then calcuated and given to gamescore
        cout << "You scored: " << gameScore << " points" << endl;
        //----------------------------------- now that the game is done it displays and updates the score board
        fileEditor(gameScore, userName); // displays the score board, and adds the new players score to the score board
        //----------------------------------- end of game
        cout << "Would you like to play another game y or n?" << endl; // checks if player wants to play again
        string maybe;
        cin >> maybe;
        if ((maybe == "yes") || (maybe == "y") || (maybe == "Y") || (maybe == "Yes"))
        { // if player says yes, nothing happens
            cout << "Alright, getting that ready for you!" << endl;
        }
        else
        {
            playanother = false;
            cout << "Have a good day!" << endl; // if they say false, which is anything other then the cases said above, playanother is set to false and the program ends
        }
    }
}

void fill(int Array[boardSize][boardSize], int Num)
{
    for (int x = 0; x < boardSize; x++)
    { // for each entry in array, set the value of the entry to num, which is passed in
        for (int y = 0; y < boardSize; y++)
        {
            Array[x][y] = Num;
        }
    }
}

void displayArray(int Array[boardSize][boardSize])
{
    for (int x = 0; x < boardSize; x++)
    {
        for (int y = 0; y < boardSize; y++)
        { // for each entry in the array,
            if (Array[x][y] == 1)
            {                       // checks what number its trying to display and depending on what number it is it changes the cout color to a different color
                cout << "\x1b[31m"; // the work with changing the color of the console output was done with the help of cplusplus.com here:
                                    // https://cplusplus.com/forum/beginner/88433/
            }
            else if (Array[x][y] == 2)
            {
                cout << "\x1b[91m";
            }
            else if (Array[x][y] == 3)
            {
                cout << "\x1b[33m";
            }
            else if (Array[x][y] == 4)
            {
                cout << "\x1b[92m";
            }
            else if (Array[x][y] == 5)
            {
                cout << "\x1b[32m";
            }
            else if (Array[x][y] == 6)
            {
                cout << "\x1b[35m";
            }
            else if (Array[x][y] == 7)
            {
                cout << "\x1b[36m";
            }
            else if (Array[x][y] == 8)
            {
                cout << "\x1b[94m";
            }
            cout << Array[x][y] << " "; // dislpays the array value
            cout << "\x1b[0m";          // resets the color for cout to white
        }
        cout << endl;
    }
}

void bombField(int Bombs[boardSize][boardSize])
{
    // for each number of bomb we want to add, which is based on boardsize
    for (int bombs = 0; bombs <= (boardSize * 2.2); bombs++)
    {                                  // note this is 2.5 the common number of bombs for a boardsize seems to be 2.5 times the length of the board
        int posx = rand() % boardSize; // gets a random position for the x and y coordinate to put a bomb at
        int posy = rand() % boardSize;
        Bombs[posx][posy] = 1; // sets that position to a bomb
    }
}

int countBombs(int Bombs[boardSize][boardSize]){
    int count = 0;
    for (int x = 0; x <= boardSize; x++){
        for (int y = 0; y <= boardSize; y++){
            if (Bombs[x][y] == 1){
                count++;  // updates total number of bombs
            }
    }
}
return count;
}

void switchUserinputTouseableForm(string userInputmain, string &putX, string &putY)
{
    //the few times we used to_string in this function was done with the help of cplusplus.com here:
    //https://cplusplus.com/reference/string/to_string/
    string tempputX, tempputY;         // temperary strings made
    char tempUserx = userInputmain[0]; // gets the char form of the first letter of coordinate
    int userTempX2 = tempUserx - 97;   // minus 97 so it gets it to the correct number form, ie a = 0, b = 1 etc
    putX = to_string(userTempX2);      // turns it into a string
    string tempStrforZero = "";        // starting string for a zero if it is needed
    if (userTempX2 <= 9)
    {                         // if the coordinate is not 2 digit it adds the zero to the front
        tempStrforZero = "0"; // makes 0
    }
    putX = tempStrforZero + putX;   // adds zero if it was added
    putY = "";                      // empty y coordinate string
    putY = userInputmain[1];        // adds the first componet from index 1 of the string of the user input, ie if they put a06, this gets the '0'
    putY = putY + userInputmain[2]; // then adds the index 2, and now the coordinates are ready to be called into a function
}

void dispBoard(int numbers[boardSize][boardSize], int Covered[boardSize][boardSize], int flags[boardSize][boardSize], int bombs[boardSize][boardSize], int Moves)
{
    cout << "Minesweeper";
    for (int i = 0; i < (boardSize)-4; i++)
    { // space formating
        cout << "  ";
    }
    cout << "Moves: " << Moves << endl; // displays user moves
    cout << "Y ]";
    cout << endl;
    for (int x = 0; x < boardSize; x++)
    { // displays the left most column of numbers
        if (x < 10)
        {
            cout << "0"; // gives it a zero if the number is single digit
            cout << x << "{";
        }
        else
        {
            cout << x << "{";
        }
        for (int y = 0; y < boardSize; y++)               // then starts displaying the numbers
        {                                                 // it checks the various 4 arrays to see what type of symbol it should display to the user for each particular coordinate
            if (bombs[x][y] == 1 && (Covered[x][y] != 0)) // the work with changing the color of the console output was done with the help of cplusplus.com here:
                                                          // https://cplusplus.com/forum/beginner/88433/
            {
                cout << "\x1b[31m"; // if bomb array is a bomb and covered shows it should be displaued then shows X
                cout << " X ";
                cout << "\x1b[0m";
            }
            else if (flags[x][y] == 1) // if a flag is on that space from flag array, then shows flag
            {
                cout << "\x1b[91m";
                cout << " P ";
                cout << "\x1b[0m";
            }
            else if (Covered[x][y] == 0) // if its not uncovered in covered array, shows a [ ]
            {
                cout << "\x1b[90m";
                cout << "[ ]";
                cout << "\x1b[0m";
            }
            else if (numbers[x][y] == 0) // if in numebrs array it has a zero, then shows -
            {
                cout << "\x1b[37m";
                cout << " - ";
                cout << "\x1b[0m";
            }
            else if (bombs[x][y] != 1) // if its not a bomb from bomb array and not a blank from number array then numebr
            {
                if (numbers[x][y] == 1) // displays the number in a different color depending on what number it is
                {
                    cout << "\x1b[31m";
                }
                else if (numbers[x][y] == 2)
                {
                    cout << "\x1b[94m";
                }
                else if (numbers[x][y] == 3)
                {
                    cout << "\x1b[33m";
                }
                else if (numbers[x][y] == 4)
                {
                    cout << "\x1b[92m";
                }
                else if (numbers[x][y] == 5)
                {
                    cout << "\x1b[32m";
                }
                else if (numbers[x][y] == 6)
                {
                    cout << "\x1b[35m";
                }
                else if (numbers[x][y] == 7)
                {
                    cout << "\x1b[36m";
                }
                else if (numbers[x][y] == 8)
                {
                    cout << "\x1b[91m";
                }
                cout << " " << numbers[x][y] << " ";
                cout << "\x1b[0m";
            }
        }
        cout << endl;
    }
    cout << "Y ]";
    char indx = 'a'; // starting letter for the top row
    for (int ix = 0; ix < boardSize; ix++)
    { // for each number of columns or the boardsize, it displays what indx its on as a letter
        cout << " " << indx << " ";
        indx = indx + 1; // increases the letter to the next for the next row
    }
    cout << "}-X" << endl;
}

void numField(int bombs[boardSize][boardSize], int numbers[boardSize][boardSize])
{
    int Count;                          // count for how many bombs are around a point on the bomb array that will be given to the numebr array
    bool rEdge, lEdge, tEdge, bEdge;    // edge checking devices
    for (int x = 0; x < boardSize; x++) // for each point on the bomb array
    {
        for (int y = 0; y < boardSize; y++)
        {
            if (x == 0) // first finds if the point it is considering is a edge or not, if it is, a bool is set to true to indicate that it is a edge of that type
            {
                lEdge = true;
            }
            else
            {
                lEdge = false;
            }
            if (x == (boardSize - 1))
            {
                rEdge = true;
            }
            else
            {
                rEdge = false;
            }
            if (y == 0)
            {
                tEdge = true;
            }
            else
            {
                tEdge = false;
            }
            if (y == (boardSize - 1))
            {
                bEdge = true;
            }
            else
            {
                bEdge = false;
            }
            Count = 0;
            for (int r = 0; r < 8; r++) // then starts considering the points around the coordinate its considering in the bomb array
            {                           // depending on what r is, it considers a different point around the main coordinate
                if (r == 0)             // this looks like a lot but its just going in a "circle" or 8 squares surrounding <the> square
                {
                    if ((bombs[x - 1][y - 1] == 1) && (lEdge == false) && (tEdge == false)) // if there is a bomb in the top left corner and the main point is not on the top or left edge
                    {
                        Count++; // then counter is increased
                    }
                } // this process is repeated for the other 7 points around the main coordinate, the only difference being what point it is considering
                else if (r == 1)
                {
                    if ((bombs[x][y - 1] == 1) && (tEdge == false))
                    {
                        Count++;
                    }
                }
                else if (r == 2)
                {
                    if ((bombs[x + 1][y - 1] == 1) && (rEdge == false) && (tEdge == false))
                    {
                        Count++;
                    }
                }
                else if (r == 3)
                {
                    if ((bombs[x + 1][y] == 1) && (rEdge == false))
                    {
                        Count++;
                    }
                }
                else if (r == 4)
                {
                    if ((bombs[x + 1][y + 1] == 1) && (rEdge == false) && (bEdge == false))
                    {
                        Count++;
                    }
                }
                else if (r == 5)
                {
                    if ((bombs[x][y + 1] == 1) && (bEdge == false))
                    {
                        Count++;
                    }
                }
                else if (r == 6)
                {
                    if ((bombs[x - 1][y + 1] == 1) && (lEdge == false) && (bEdge == false))
                    {
                        Count++;
                    }
                }
                else if (r == 7)
                {
                    if ((bombs[x - 1][y] == 1) && (lEdge == false))
                    {
                        Count++;
                    }
                }
            }
            numbers[x][y] = Count; // in the end counter is given to the coordinate in the number array that the program is considering
        }
    }
}

void exposingCoveredsquares(int numbers[boardSize][boardSize], int coveredOrNotArray[boardSize][boardSize], string userInputC, string userInputR)
{
    // all the file work of this funciton and work with vectors within this function
    // was done with help of the textbook (Introduction to Programming and Data Structures with c++ 5e), specficly chapters 13 (file input and output) and 12 (vectors)

    //the times we used to_string in this function was done with the help of cplusplus.com here:
    //https://cplusplus.com/reference/string/to_string/

    //the numersous times that we used stoi in the function below was done with the help of cplusplus.com here:
    //https://cplusplus.com/reference/string/stoi/?kw=stoi

    vector<string> listTocheck; // makes the list of coordinates to check
    int i = 0;
    string firstPointtoCheck = userInputC + userInputR; // makes then strings which are the combined two corrdinates the user inputs
    listTocheck.push_back(firstPointtoCheck);           // pushs the first coordinate we want to check ie the user input to the list
    bool rEdge, lEdge, tEdge, bEdge;
    while (!listTocheck.empty())
    {                                             // while the list to check is not empty
        string columnFromcoordinateAsstring = ""; // creates an empty string to hold the column coordinate and row coordinate
        string rowFromcoordinateAsstring = "";
        columnFromcoordinateAsstring = columnFromcoordinateAsstring + listTocheck[i][0] + listTocheck[i][1]; // adds the right numbers to each coordinate from the listTocheck of the index that is being considered
        rowFromcoordinateAsstring = rowFromcoordinateAsstring + listTocheck[i][2] + listTocheck[i][3];
        int columnFromcoordinateAsInt = stoi(columnFromcoordinateAsstring); // stoi is string to integer function
        int rowFromcoordinateAsInt = stoi(rowFromcoordinateAsstring);       // and turns the coordinates into a integer that the progrom can use, but now split into its respective parts
        if (columnFromcoordinateAsInt == 0)                                 // checks if its on an edge of the point its considering, and does it for all four edges
        {
            lEdge = true;
        }
        else
        {
            lEdge = false;
        }
        if (columnFromcoordinateAsInt == (boardSize - 1))
        {
            rEdge = true;
        }
        else
        {
            rEdge = false;
        }
        if (rowFromcoordinateAsInt == 0)
        {
            tEdge = true;
        }
        else
        {
            tEdge = false;
        }
        if (rowFromcoordinateAsInt == (boardSize - 1))
        {
            bEdge = true;
        }
        else
        {
            bEdge = false;
        }
        string tempColumncoordinateAsstr = ""; // intializes so vars that will be used to check points
        string tempRowcoordinateAsstr = "";
        string finalCoordinates = "";
        if (numbers[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt] == 0 && coveredOrNotArray[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt] != 1 && bEdge == false)
        {                                   // if the spot bellow it is clear and it is not on the bottom edge
            tempColumncoordinateAsstr = ""; // two internal strings to hold the individual row and column coordinates its trying to add are set to blank
            tempRowcoordinateAsstr = "";
            finalCoordinates = ""; // and the final together coordinate to then be added to the list
            if ((rowFromcoordinateAsInt + 1) <= 9)
            {                                                                                            // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                            // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt + 1); // then the number/coordinate is added on to the zero so it is formated correctly as a string
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt + 1); // else it just makes it the correct number (ie the coordinate that it found to be a blank), but made a into string
            }
            if ((columnFromcoordinateAsInt) <= 9)
            { // the same is done for the column coordinate, if its single digit a zero is added
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt);
            }                                                                      // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr; // adds the coordinates together into a single var
            listTocheck.push_back(finalCoordinates);                               // and this final coordinate that has been found has been pushed to the listTocheck so it can check it later
        }
        // this is then repeated for all the other points it can check around the coordinate it is considering
        if (numbers[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt] == 0 && coveredOrNotArray[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt] != 1 && tEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt - 1) <= 9)
            {                                                                                            // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                            // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt - 1); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt - 1); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            listTocheck.push_back(finalCoordinates);
        }
        if (numbers[rowFromcoordinateAsInt][columnFromcoordinateAsInt + 1] == 0 && coveredOrNotArray[rowFromcoordinateAsInt][columnFromcoordinateAsInt + 1] != 1 && rEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt) <= 9)
            {                                                                                        // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                        // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt + 1) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt + 1);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt + 1);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            // cout << finalCoordinates << endl;
            listTocheck.push_back(finalCoordinates);
        }
        if (numbers[rowFromcoordinateAsInt][columnFromcoordinateAsInt - 1] == 0 && coveredOrNotArray[rowFromcoordinateAsInt][columnFromcoordinateAsInt - 1] != 1 && lEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt) <= 9)
            {                                                                                        // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                        // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt - 1) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt - 1);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt - 1);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            // cout << finalCoordinates << endl;
            listTocheck.push_back(finalCoordinates);
        }

        if (numbers[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt - 1] == 0 && coveredOrNotArray[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt - 1] != 1 && tEdge == false && lEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt - 1) <= 9)
            {                                                                                            // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                            // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt - 1); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt - 1); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt - 1) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt - 1);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt - 1);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            // cout << finalCoordinates << endl;
            listTocheck.push_back(finalCoordinates);
        }
        if (numbers[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt + 1] == 0 && coveredOrNotArray[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt + 1] != 1 && bEdge == false && rEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt + 1) <= 9)
            {                                                                                            // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                            // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt + 1); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt + 1); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt + 1) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt + 1);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt + 1);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            // cout << finalCoordinates << endl;
            listTocheck.push_back(finalCoordinates);
        }
        if (numbers[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt + 1] == 0 && coveredOrNotArray[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt + 1] != 1 && tEdge == false && rEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt - 1) <= 9)
            {                                                                                            // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                            // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt - 1); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt - 1); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt + 1) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt + 1);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt + 1);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            // cout << finalCoordinates << endl;
            listTocheck.push_back(finalCoordinates);
        }
        if (numbers[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt - 1] == 0 && coveredOrNotArray[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt - 1] != 1 && bEdge == false && lEdge == false)
        {
            tempColumncoordinateAsstr = ""; // makes two internal strings to hold stuff
            tempRowcoordinateAsstr = "";
            finalCoordinates = "";
            if ((rowFromcoordinateAsInt + 1) <= 9)
            {                                                                                            // if the coordinate its trying to add to the list is less then 9 ie one digit
                tempRowcoordinateAsstr = "0";                                                            // the temp var is first given a zero
                tempRowcoordinateAsstr = tempRowcoordinateAsstr + to_string(rowFromcoordinateAsInt + 1); // then the number/coordinate is added on
            }
            else
            {
                tempRowcoordinateAsstr = to_string(rowFromcoordinateAsInt + 1); // else it just makes it the correct number, but made a string
            }
            if ((columnFromcoordinateAsInt - 1) <= 9)
            { // the same is done for the column coordinate
                tempColumncoordinateAsstr = "0";
                tempColumncoordinateAsstr = tempColumncoordinateAsstr + to_string(columnFromcoordinateAsInt - 1);
            }
            else
            {
                tempColumncoordinateAsstr = to_string(columnFromcoordinateAsInt - 1);
            } // then in makes the final coordinate to add to the list and pushs it to the list
            finalCoordinates = tempColumncoordinateAsstr + tempRowcoordinateAsstr;
            // cout << finalCoordinates << endl;
            listTocheck.push_back(finalCoordinates);
        }
        //------------------      makes the places on the covered/not array cleared
        coveredOrNotArray[rowFromcoordinateAsInt][columnFromcoordinateAsInt] = 1; // then sets all 8 points around the coordinate bing considered
        //(along with the point itself) to clear (save when its on an egde based on the edge vars that where determined for the point being considered earlier, then it doesnt)
        if (bEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt] = 1;
        }
        if (tEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt] = 1;
        }
        if (rEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt][columnFromcoordinateAsInt + 1] = 1;
        }
        if (lEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt][columnFromcoordinateAsInt - 1] = 1;
        }
        if (bEdge == false && rEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt + 1] = 1;
        }
        if (tEdge == false && lEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt - 1] = 1;
        }
        if (bEdge == false && lEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt + 1][columnFromcoordinateAsInt - 1] = 1;
        }
        if (tEdge == false && rEdge == false)
        {
            coveredOrNotArray[rowFromcoordinateAsInt - 1][columnFromcoordinateAsInt + 1] = 1;
        }
        //------------------
        listTocheck.erase(listTocheck.begin() + i); // erases the entry it just checked from the list to check
    }
}

void fileEditor(int gameScore, string userName)
{
    // all the file work of this funciton and work with vectors within this function
    // was done with help of the textbook (Introduction to Programming and Data Structures with c++ 5e), specficly chapters 13 (file input and output) and 12 (vectors)

    ofstream addTofile;          // creates an object to add to the file for highscores
    ifstream getFile;            // creates an onject to read from the file for high scoores
    vector<string> fileContents; // vector which will hold the lines from the file
    string line;
    getFile.open("highScores.txt");
    if (getFile.fail())
    {
        cout << "Error" << endl;
    }
    while (getline(getFile, line))
    { // while we have not reached the end of the file
        // note getline auto goes through the lines in chromilogical order, ie first time called its 1, then 2 etc
        if (getFile.eof())
        { // checks again if they have reached the end of the file then breaks out of the loop just in case it has copied in a blank line
            break;
        }
        fileContents.push_back(line); // then it pushs the line to the filecontents vector
    }
    cout << "Here are the most recent scores of your fellow players:" << endl;
    cout << "\n";
    for (int i = 0; i < fileContents.size(); i++)
    { // displays contents of filecontents vector
        cout << fileContents[i] << endl;
    }
    getFile.close();                                           // close object that got the file contents from
    addTofile.open("highScores.txt");                          // opens the file so it can add contents to it
    string newEntry = userName + " " + (to_string(gameScore)); // the new score entry made up of the users name and score
    int nameChecker = 0;                                       // name checker inramentor, checks first 3 letters, if they match, then removes that entry, so no person has duplicate entrys just most recent
    for (int i = 0; i < fileContents.size(); i++)
    { // for each vector in fiel contents
        nameChecker = 0;
        for (int k = 0; k < 3; k++)
        { // goes through first 3 letters
            if (newEntry[k] == fileContents[i][k])
            { // if they match, inc ticker
                nameChecker++;
            }
        }
        if (nameChecker >= 3)
        { // if tick gets all three removes the vector of that entry
            fileContents.erase(fileContents.begin() + i);
            break; // and breaks out of the loop
        }
    }
    fileContents.push_back(newEntry); // pushs new entry into file contents
    for (int i = 0; i < fileContents.size(); i++)
    { // then for each entry in file contents
        if (fileContents[i][1] > 64 && fileContents[i][1] < 123)
        {                                         // checking again that its not a blank space by seeing if its a letter
            addTofile << fileContents[i] << endl; // adds it to the file
        }
    }
    addTofile.close(); // then closes the file
}