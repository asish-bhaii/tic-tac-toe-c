
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

char board[3][3] = {
    {'A','B','C'},
    {'D','E','F'},
    {'G','H','I'}
};

// Display the board
void display()
{
    printf("\n");

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]=='X')
                printf(" ❌ ");
            else if(board[i][j]=='O')
                printf(" ⭕ ");
            else
                printf(" %c ",board[i][j]);

            if(j<2)
                printf("|");
        }

        printf("\n");

        if(i<2)
            printf("---------------\n");
    }
}

// Check winner
int checkWinner()
{
    for(int i=0;i<3;i++)
    {
        if(board[i][0]==board[i][1] &&
           board[i][1]==board[i][2])
            return 1;

        if(board[0][i]==board[1][i] &&
           board[1][i]==board[2][i])
            return 1;
    }

    if(board[0][0]==board[1][1] &&
       board[1][1]==board[2][2])
        return 1;

    if(board[0][2]==board[1][1] &&
       board[1][1]==board[2][0])
        return 1;

    return 0;
}

// Minimax algorithm
int minimax(int depth,int isComputer)
{
    if(checkWinner())
        return isComputer ? depth-10 : 10-depth;

    int empty=0;

    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j]!='X' && board[i][j]!='O')
                empty++;

    if(empty==0)
        return 0;

    if(isComputer)
    {
        int best=-1000;

        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j]!='X' && board[i][j]!='O')
                {
                    char temp=board[i][j];
                    board[i][j]='O';

                    int score=minimax(depth+1,0);

                    board[i][j]=temp;

                    if(score>best)
                        best=score;
                }
            }
        }

        return best;
    }
    else
    {
        int best=1000;

        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j]!='X' && board[i][j]!='O')
                {
                    char temp=board[i][j];
                    board[i][j]='X';

                    int score=minimax(depth+1,1);

                    board[i][j]=temp;

                    if(score<best)
                        best=score;
                }
            }
        }

        return best;
    }
}

// Find winning or blocking move
int winningMove(char mark)
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O')
            {
                char temp=board[i][j];
                board[i][j]=mark;

                int win=checkWinner();

                board[i][j]=temp;

                if(win)
                    return i*3+j;
            }
        }
    }

    return -1;
}

// Easy difficulty
void easyMove()
{
    int moves[9],n=0;

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O')
                moves[n++]=i*3+j;
        }
    }

    if(n>0)
    {
        int pos=moves[rand()%n];

        int r=pos/3;
        int c=pos%3;

        board[r][c]='O';

        printf("\nComputer selected %c\n",'A'+pos);
    }
}

// Medium difficulty
void mediumMove()
{
    int pos=winningMove('O');

    if(pos==-1)
        pos=winningMove('X');

    if(pos==-1)
    {
        easyMove();
        return;
    }

    int r=pos/3;
    int c=pos%3;

    board[r][c]='O';

    printf("\nComputer selected %c\n",'A'+pos);
}

// Hard difficulty
void hardMove()
{
    int best=-1000;
    int r=-1,c=-1;

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]!='X' && board[i][j]!='O')
            {
                char temp=board[i][j];
                board[i][j]='O';

                int score=minimax(0,0);

                board[i][j]=temp;

                if(score>best)
                {
                    best=score;
                    r=i;
                    c=j;
                }
            }
        }
    }

    if(r!=-1)
    {
        board[r][c]='O';

        printf("\nComputer selected %c\n",
               'A'+r*3+c);
    }
}

// Main function
int main()
{
    char choice;
    int row,col,count=0,level;

    srand(time(NULL));

    printf("\n");
    printf("================================\n");
    printf("       TIC TAC TOE GAME\n");
    printf("================================\n");

    printf("\nYOU = ❌ | COMPUTER = ⭕\n");

    printf("\nSelect Difficulty Level:\n");
    printf("1. EASY\n");
    printf("2. MEDIUM\n");
    printf("3. HARD\n");

    printf("\nEnter your choice: ");
    scanf("%d",&level);

    if(level<1 || level>3)
    {
        printf("Invalid difficulty level!\n");
        return 0;
    }

    if(level==1)
        printf("\nEASY MODE SELECTED!\n");
    else if(level==2)
        printf("\nMEDIUM MODE SELECTED!\n");
    else
        printf("\nHARD MODE SELECTED!\n");
    
    printf("\nEnter positions from A to I.\n");

    while(count<9)
    {
        display();

        printf("\nYour turn ❌ (A-I): ");
        scanf(" %c",&choice);

        choice=toupper(choice);

        if(choice<'A' || choice>'I')
        {
            printf("Invalid choice!\n");
            continue;
        }

        row=(choice-'A')/3;
        col=(choice-'A')%3;

        if(board[row][col]=='X' ||
           board[row][col]=='O')
        {
            printf("Position already occupied!\n");
            continue;
        }

        board[row][col]='X';
        count++;

        if(checkWinner())
        {
            display();
            printf("\n🎉 YOU WIN! 🎉\n");
            return 0;
        }

        if(count==9)
            break;

        if(level==1)
            easyMove();
        else if(level==2)
            mediumMove();
        else
            hardMove();

        count++;

        if(checkWinner())
        {
            display();
            printf("\nCOMPUTER WINS! BETTER LUCK NEXT TIME!\n");
            return 0;
        }
    }

    display();

    printf("\n🤝 GAME DRAW!\n");

    return 0;
}
