#include <iostream>  
#include <cstdlib>    
#include <ctime>   
using namespace std;
//-------------Enums&Structures------------------------------------------
enum enDifficultyLevel { Easy = 1, Med = 2, Hard = 3, Mix = 4 };
enum enOperationTypes { Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5 };

struct stQuestion
{
    enDifficultyLevel Level;
    enOperationTypes Operation;
    short Num1 = 0;
    short Num2 = 0;
    short CorrectAnswer;
    short PlayerAnswer;
    bool isRight = false;
};

struct stQuiz
{
    short NumberOfQuestions = 0;
    stQuestion QuestionsList[100];
    enDifficultyLevel Level;
    enOperationTypes Operation;
    short RightAnswers = 0;
    short WrongAnswers = 0;
    bool IsPass = false;
};

//----------------Functions-----------------------------------------------
int RandomNumber(int From, int To)
{
    return rand() % (To - From + 1) + From;
}
short ReadPlayerAnswer()
{
    short answer;
    cout << endl;
    cin >> answer;
    cout << endl;
    return answer;
}
short ReadQuestionNumber()
{
    short RoundNumber = 0;
    do
    {
        cout << "\nHow many question do you want to answer :  ";
        cin >> RoundNumber;
    } while (RoundNumber < 1);
    return RoundNumber;
}
enDifficultyLevel ReadDifficultyLevel()
{
    short Difficulty = 0;
    do
    {
        cout << "\nEnter question level [1]Easy [2]Med [3]Hard [4]Mix :  ";
        cin >> Difficulty;
    } while (Difficulty < 1 || Difficulty > 4);
    return (enDifficultyLevel) Difficulty;
}
enOperationTypes ReadOperationType()
{
    short Operation = 0;
    do
    {
        cout << "\nEnter Operation Type [1]Add [2]Sub [3]Mul [4]Div [5]Mix :  ";
        cin >> Operation;
    } while (Operation < 1 || Operation > 5);

    return (enOperationTypes) Operation;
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
enDifficultyLevel GetRandomDifficultyLevel()
{
    return (enDifficultyLevel) RandomNumber(1, 3);
}

short GenerateOperand(enDifficultyLevel Level)
{

    switch (Level)
    {
    case enDifficultyLevel::Easy:
        return RandomNumber(1, 9);
    case enDifficultyLevel::Med:
        return RandomNumber(10, 49);
    case enDifficultyLevel::Hard:
        return RandomNumber(50, 100);
    default:
        return RandomNumber(1, 9);
    }
}

short SimpleCalculator(enOperationTypes Operation ,short Num1, short Num2)
{

    switch (Operation)
    {
    case enOperationTypes::Add:
        return Num1 + Num2;
    case enOperationTypes::Sub:
        return Num1 - Num2;
    case enOperationTypes::Mul:
        return Num1 * Num2;
    case enOperationTypes::Div:
        return Num1 / Num2;
    }
}

stQuestion GenerateQuestion(stQuiz Quiz)
{
    stQuestion Question;
    if (Quiz.Level == enDifficultyLevel::Mix)
        Question.Level = GetRandomDifficultyLevel();//Easy
    else
        Question.Level = Quiz.Level;//Easy

    if (Quiz.Operation == enOperationTypes::MixOp)
        Question.Operation = (enOperationTypes)RandomNumber(1, 4);//Easy
    else
        Question.Operation = Quiz.Operation;//Easy

    Question.Num1 = GenerateOperand(Question.Level);//Easy
    Question.Num2 = GenerateOperand(Question.Level);//Easy
    Question.CorrectAnswer = SimpleCalculator(Question.Operation, Question.Num1, Question.Num2);//Easy
    return Question;
}

void  GenerateQuestions(stQuiz& Quiz)
{
    for (int QuestionNumber = 0; QuestionNumber < Quiz.NumberOfQuestions; QuestionNumber++)
    {
        Quiz.QuestionsList[QuestionNumber] = GenerateQuestion(Quiz);
    }
}
string GetOpTypeSymbol(enOperationTypes OpType)
{
    switch (OpType)
    {
    case enOperationTypes::Add:
        return "+";
    case enOperationTypes::Sub:
        return "-";
    case enOperationTypes::Mul:
        return "x";
    case enOperationTypes::Div:
        return "/";
    default:
        return "Mix";
    }
}
string GetLevelName(enDifficultyLevel Level)
{
    switch (Level)
    {
    case enDifficultyLevel::Easy:
        return "Easy";
    case enDifficultyLevel::Med:
        return "Med";
    case enDifficultyLevel::Hard:
        return "Hard";
    case enDifficultyLevel::Mix:
        return "Mix";
    default:
        return "Mix";
    }
}

void PrintQuesion(stQuestion question ,short questionNumber)
{ 
    cout << endl << "Question : " << questionNumber;
    cout << endl << question.Num1;
    cout << endl << question.Num2;
    cout << "  " + GetOpTypeSymbol(question.Operation);
    cout << endl << "_________";
}

void AskAndCorrectQuestionList(stQuiz& Quiz)
{
    short RightAnswers = 0, WrongAnswers = 0;
    for (int QuestionNumber = 0; QuestionNumber < Quiz.NumberOfQuestions; QuestionNumber++)
    {
        PrintQuesion(Quiz.QuestionsList[QuestionNumber], QuestionNumber);
        Quiz.QuestionsList[QuestionNumber].PlayerAnswer = ReadPlayerAnswer();
        Quiz.QuestionsList[QuestionNumber].isRight = (Quiz.QuestionsList[QuestionNumber].PlayerAnswer == Quiz.QuestionsList[QuestionNumber].CorrectAnswer);
        if (Quiz.QuestionsList[QuestionNumber].isRight)
        {
            RightAnswers++;
            GreenScreen();
            cout << "Correct!\n";
            cout << "\033[0m";

        }
        else
        {
            WrongAnswers++;
            RedScreen();
            cout << "Wrong! Correct Answer: " << Quiz.QuestionsList[QuestionNumber].CorrectAnswer << endl;
            cout << "\033[0m";

        }
    }
    Quiz.RightAnswers = RightAnswers;
    Quiz.WrongAnswers = WrongAnswers;
    Quiz.IsPass = (RightAnswers >= WrongAnswers);
}
stQuiz PlayMathQuiz()
{
    stQuiz Quiz;
    Quiz.NumberOfQuestions = ReadQuestionNumber();//Easy
    Quiz.Level = ReadDifficultyLevel();//Easy
    Quiz.Operation = ReadOperationType();//Easy

    GenerateQuestions(Quiz);//Passing by reference
    AskAndCorrectQuestionList(Quiz);//by reference
    return Quiz;
}
void ResetScreen()
{
    system("cls");
    system("color 0F");
}
void PrintGameSammury(stQuiz Quiz)
{
    if (Quiz.IsPass)
        GreenScreen();
    else
        RedScreen();
    cout << "\n------------------------------------------------";
    cout << "\n  Final Result is " << Quiz.IsPass;
    cout << "\n------------------------------------------------";
    cout << "\n Number of question is          : " << Quiz.NumberOfQuestions;
    cout << "\n Question's Level is            : " << GetLevelName(Quiz.Level);
    cout << "\n Operation Type   is            : " << GetOpTypeSymbol(Quiz.Operation);
    cout << "\n Number of rigth answers        : " << Quiz.RightAnswers;
    cout << "\n Number of wrong answers        : " << Quiz.WrongAnswers;
    cout << "\n------------------------------------------------";
    cout << "\033[0m";
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
  
        ResetScreen();
        stQuiz Quiz = PlayMathQuiz();
        PrintGameSammury(Quiz);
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

