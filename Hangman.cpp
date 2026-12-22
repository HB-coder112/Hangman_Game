#include <iostream>
#include <conio.h>
const int SIZEMAX = 20;
using namespace std;
struct game
{
    char word[SIZEMAX];
    char guess[SIZEMAX];
    char wrong[6];
    int size, mistakes;
    char c = ' ', rope = ' ', head = ' ', body = ' ', lArm = ' ', rArm = ' ', lLeg = ' ', rLeg = ' ';
    int choices;
    int wins[2] = {0};
    int losses[2] = {0};
};
void display()
{
    cout << "🤗🤗🤗🤗-------Welcome to Hangman-------🤗🤗🤗🤗\nPlayer 1 enters a secret word\nPlayer 2 guesses it\nTotal 6 wrong choices " << endl;
}
void clear(game &data)
{

    data.size = 0;
    data.mistakes = 0;
    data.choices = 6;
    for (int i = 0; i < 6; i++)
        data.wrong[i] = ' ';
    for (int i = 0; i < 20; i++)
    {
        data.guess[i] = '_';
        data.word[i] = ' ';
    }
}
void getSecretWord(game &data)
{
    cout << "\n\tPlayer 1 turn 🤗🤗\nEnter any word of maximum length 20:  ";
    for (int i = 0; i < 20; i++)
    {
        char c;
        c = getch();
        if (c == '\r')
            break;
        else
        {
            c = toupper(c);
            data.word[i] = c;
            data.size++;
        }
    }
}
void displayHangMan(game &data, bool a)
{
    data.rope = (data.mistakes >= 1) ? '|' : ' ';
    data.head = (data.mistakes >= 2) ? 'O' : ' ';
    data.body = (data.mistakes >= 3) ? '|' : ' ';
    data.lArm = (data.mistakes >= 4) ? '/' : ' ';
    data.lLeg = (data.mistakes >= 6) ? '/' : ' ';
    data.rArm = (data.mistakes >= 5) ? '\\' : ' ';
    data.rLeg = (data.mistakes >= 6) ? '\\' : ' ';
    cout << "\t+---------------" << endl;
    cout << "\t|\t" << " " << data.rope << "\t\t   " << ((a) ? " " : "Wrong charcter entered or already entered") << endl;
    cout << "\t|\t " << data.head << "\t\t O" << endl;
    cout << "\t|\t" << data.lArm << data.body << data.rArm << "\t\t/|\\" << endl;
    cout << "\t|\t" << data.lLeg << ' ' << data.rLeg << "\t\t/ \\" << endl;
    cout << "\t|" << "+-------------+" << endl;
    cout << "\t|" << endl;
    cout << "\t|" << endl;
}
int guessWords(game &data, bool &a)
{
    char c;
    for (int i = data.choices; i > 0;)
    {
        a = false;
        cout << "\nWrong choices left: " << i << endl;
        cout << "Wrong characters entered: ";
        for (int w = 0; w < data.mistakes; w++)
        {
            cout << data.wrong[w] << ' ';
        }
        cout << endl;
        cout << "\nEnter character: ";
        c = getche();
        if (c == '\r')
            continue;
        else
        {
            c = toupper(c);
            for (int j = 0; j < data.size; j++)
            {
                if (data.word[j] == c)
                {
                    data.guess[j] = c;
                    a = true;
                }
            }
            bool alreadyWrong = false;
            for (int k = 0; k < data.mistakes; k++)
            {
                if (data.wrong[k] == c)
                {
                    alreadyWrong = true;
                    break;
                }
            }
            if (!a && !alreadyWrong)
            {
                i--;
                data.choices--;
                data.wrong[data.mistakes] = c;
                data.mistakes++;
            }
            cout << endl;
        }
        displayHangMan(data, a);
        cout << "\nWord to be guessed: ";
        cout << endl
             << "\t\t";
        for (int i = 0; i < data.size; i++)
            cout << data.guess[i] << ' ';
        if (data.mistakes >= 6)
        {
            cout << "\nPlayer 1 wins \nPlayer 2 loses";
            cout << "\nThe secret word was : ";
            for (int s = 0; s < data.size; s++)
                cout << data.word[s] << ' ';
            cout << ' ' << "😎";
            return 1;
        }
        int count = 0;
        for (int m = 0; m < data.size; m++)
        {
            if (data.word[m] == data.guess[m])
            {
                count++;
            }
        }
        if (count == data.size)
        {
            cout << "\nPlayer 2 wins 🎉🎉🎉🎉\nPlayer 1 loses 😢😢😢😢 ";
            return 2;
        }
    }
    return 0;
}
int main()
{
    display();
    int total = 0;
    int w;
    char u = 'Y';
    game g;
    while (u != 'N')
    {
        bool flag = true;
        clear(g);
        getSecretWord(g);
        cout << "\n\tPlayer 2 Turn: " << endl;
        displayHangMan(g, flag);
        cout << "Number of characters: " << g.size << endl;
        cout << "\nWord to be guessed: ";
        cout << endl
             << "\t\t";

        for (int i = 0; i < g.size; i++)
            cout << g.guess[i] << ' ';
        cout << endl;
        w = guessWords(g, flag);
        if (w == 1)
        {
            g.wins[0]++;
            g.losses[1]++;
        }
        else if (w == 2)
        {
            g.wins[1]++;
            g.losses[0]++;
        }
        cout << "\n😎 Do you want to continue: y / n";
        u = getch();
        u = toupper(u);
        total++;
    }

    cout << "\n-----Summary------" << endl;
    cout << "Total game played: " << total << endl;
    cout << "Player 1 wins for times: " << g.wins[0] << endl;
    cout << "Player 2 wins for times: " << g.wins[1] << endl;
    return 0;
}