#include <iostream>  
#include <cstdlib>    
#include <ctime>   
using namespace std;

//-------------Enums&Structures--------------

enum enDifficultyLevel { Easy = 1, Med = 2, Hard = 3, Mix = 4 };
enum enOperationTypes { Add = 1, Sub = 2, Mul = 3, Div = 4, MIX = 5 };
enum enAnswerStatus { Right = 1, Wrong = 2 };
enum enGameResult { Pass = 1, Fail = 2 };

struct stPlayerChoices
{
    short GameRounds = 0; // Total rounds
    enDifficultyLevel Difficulty;
    enOperationTypes Operation;
    string DifficultyName = "";
    string OperationName = "";
};
struct stQuizInfo
{
    short FirstOperand;
    short SecondOperand;
    enDifficultyLevel Difficulty;
    enOperationTypes Operation;
    short CorrectAnswer;
    string OperationName = "";
};
struct stRoundInfo
{
    short RoundNumber;
    stQuizInfo Quiz;
    short PlayerAnswer;
    enAnswerStatus Status;
    string StatusName;
};
struct stGameInfo
{
    stPlayerChoices Choices;
    short RightAnswerNumbers;
    short WrongAnswerNumbers;
    enGameResult Result;
    string ResultName = "";
};
//--------------------Functions & Procedures------------------------------
int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}
string DifficultyName(enDifficultyLevel Difficulty)
{
    string arrDifficultyLevels[4] = { "Easy", "Med", "Hard", "Mix"};
    return arrDifficultyLevels[Difficulty - 1];
}
string OperationName(enOperationTypes Operation)
{
    string arrOperationTypes[5] = { "+", "-", "*", "/","Mix"};
    return arrOperationTypes[Operation - 1];
}
short GetPlayerAnswer()
{
    short answer;
    cin >> answer;
    return answer;
}
string StatusName(enAnswerStatus Status)
{
    string arrStatusNames[2] = { "Right", "Wrong"};
    return arrStatusNames[Status - 1];
}
string FinalResultName(enGameResult Result)
{
    string arrFinalResultNames[2] = { "Pass", "Fail" };
    return arrFinalResultNames[Result - 1];
}
void GreenScreen()
{
    cout << "\033[42m";  
}
void RedScreen()
{
    cout << "\033[41m";
    cout << "\a";
}

stPlayerChoices ReadPlayerChoices()
{
    short RoundNumber=0,Difficulty=0;
    short Operation = 0;
    do
    {
        cout << "\nHow many question do you want to answer :  ";
        cin >> RoundNumber;
    } while (RoundNumber < 1);
    do
    {
        cout << "\nEnter question level [1]Easy [2]Med [3]Hard [4]Mix :  ";
        cin >> Difficulty;
    } while (Difficulty < 1 || Difficulty > 4);
    do
    {
        cout << "\nEnter Operation Type [1]Add [2]Sub [3]Mul [4]Div [5]Mix :  ";
        cin >> Operation;
    } while (Operation < 1 || Operation > 5);

    return { 
        RoundNumber ,(enDifficultyLevel) Difficulty ,(enOperationTypes) Operation ,
        DifficultyName((enDifficultyLevel)Difficulty),OperationName((enOperationTypes)Operation)};
}
enDifficultyLevel GetQuizDifficulty(stPlayerChoices PlayerChoices)
{
    if (PlayerChoices.Difficulty == enDifficultyLevel::Mix)
        return (enDifficultyLevel)RandomNumber(1, 3);
    return PlayerChoices.Difficulty;
}
short GetOperandForDifficulty(enDifficultyLevel Difficulty)
{
    switch (Difficulty)
    {
    case enDifficultyLevel::Easy:
        return RandomNumber(1, 9);
    case enDifficultyLevel::Med:
        return RandomNumber(10, 49);
    case enDifficultyLevel::Hard:
        return RandomNumber(50, 100);
    default :
        return RandomNumber(1, 9);
    }
}
enOperationTypes GetOperation(stPlayerChoices PlayerChoices)
{
    if (PlayerChoices.Operation == enOperationTypes::MIX)
    {
        return (enOperationTypes)RandomNumber(1, 4);
    }
        return PlayerChoices.Operation;
}

short CalculateCorrectAnswer(stQuizInfo Quiz)
{
    switch (Quiz.Operation)
    {
    case enOperationTypes::Add:
        return Quiz.FirstOperand + Quiz.SecondOperand;
    case enOperationTypes::Sub:
        return Quiz.FirstOperand - Quiz.SecondOperand;
    case enOperationTypes::Mul:
        return Quiz.FirstOperand * Quiz.SecondOperand;
    case enOperationTypes::Div:
        return Quiz.FirstOperand / Quiz.SecondOperand;
    }
}
stQuizInfo CreateQuiz(stPlayerChoices PlayerChoices)
{
    stQuizInfo Quiz;
    Quiz.Difficulty = GetQuizDifficulty(PlayerChoices);
    Quiz.FirstOperand = GetOperandForDifficulty(Quiz.Difficulty);
    Quiz.SecondOperand = GetOperandForDifficulty(Quiz.Difficulty);
    Quiz.Operation = GetOperation(PlayerChoices);
    Quiz.OperationName = OperationName(Quiz.Operation);
    Quiz.CorrectAnswer = CalculateCorrectAnswer(Quiz);
    return Quiz;
}
enAnswerStatus VerifyPlayerAnswer(stRoundInfo Round)
{
    if (Round.PlayerAnswer==Round.Quiz.CorrectAnswer)
    {
        return enAnswerStatus::Right;
    }
    return enAnswerStatus::Wrong;
}

void PrintRoundResult(stRoundInfo Round)
{

    if (Round.Status == enAnswerStatus::Wrong)
    {
        RedScreen();
        cout << "\nWrong Answer :-( \nThe Right answer is " << Round.Quiz.CorrectAnswer;
        cout << "\033[0m";
    }
    else
    {
        GreenScreen();
        cout << "\nRight Answer :-) ";
        cout << "\033[0m";
    }
    
}
void PrintQuiz(stRoundInfo Round,short RoundsNumber)
{
    cout << endl << "Question [" << Round.RoundNumber << "/" << RoundsNumber << "] :";
    cout << "\n  " << Round.Quiz.FirstOperand;
    cout << "\n"+Round.Quiz.OperationName <<" "<< Round.Quiz.SecondOperand;
    cout << "\n____________\n= ";
}

enGameResult IsPlayerWon(short RightAnswer, short WrongAnswer)
{
    if (RightAnswer >= WrongAnswer)
        return enGameResult::Pass;
    return enGameResult::Fail;
}
stGameInfo PlayGame(stPlayerChoices PlayerChoices)
{
    short RightAnswers = 0, WrongAnswers = 0;
    for (size_t roundNum = 1; roundNum <= PlayerChoices.GameRounds; roundNum++)
    {
        stRoundInfo Round;
        Round.Quiz = CreateQuiz(PlayerChoices);
        Round.RoundNumber = roundNum;
        PrintQuiz(Round, PlayerChoices.GameRounds);
        Round.PlayerAnswer = GetPlayerAnswer();
        Round.Status = VerifyPlayerAnswer(Round);
        if (Round.Status == enAnswerStatus::Right)
            RightAnswers++;
        else
            WrongAnswers++;
        Round.StatusName = StatusName(Round.Status);
        PrintRoundResult(Round);
    }
  
    enGameResult FinalResult = IsPlayerWon(RightAnswers, WrongAnswers);
    return { PlayerChoices, RightAnswers, WrongAnswers, FinalResult, FinalResultName(FinalResult) };
}
void PrintGameSammury(stGameInfo Game)
{
    if (Game.Result == enGameResult::Pass)
        GreenScreen();
    else
        RedScreen();
    cout << "\n------------------------------------------------";
    cout << "\n  Final Result is " + Game.ResultName;
    cout << "\n------------------------------------------------";
    cout << "\n Number of question is          : " << Game.Choices.GameRounds;
    cout << "\n Question's Level is            : " << Game.Choices.DifficultyName;
    cout << "\n Operation Type   is            : " << Game.Choices.OperationName;
    cout << "\n Number of rigth answers        : " << Game.RightAnswerNumbers;
    cout << "\n Number of wrong answers        : " << Game.WrongAnswerNumbers;
    cout << "\n------------------------------------------------";
    cout << "\033[0m";
}
void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        system("cls");  // Clear the screen before starting a new game.
        stPlayerChoices PlayerChoices = ReadPlayerChoices();
        stGameInfo result = PlayGame(PlayerChoices);
        PrintGameSammury(result);
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));
    StartGame();
    return 0;
}
