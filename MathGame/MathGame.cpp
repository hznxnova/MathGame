#include <iostream>
#include <cstdlib>

using namespace std;

enum enQuestionLevel{ EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4};
enum enOperationType{Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5};

string GetOpTypesSymbol(enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return "+";
    case enOperationType::Sub:
        return "-";
    case enOperationType::Mult:
        return "*";
    case enOperationType::Div:
        return "/";
    default:
        return "Mix";
    }
}

string GetQuesionsLevelText(enQuestionLevel QuestionLevel)
{
    string arrQuestionLevelText[4] = { "Easy","Med","Hard","Mix" };
    return arrQuestionLevelText[QuestionLevel - 1];
}

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

void SetScreenColor(bool Right)
{
    if (Right)
        system("color 2F");
    else
    {
        system("color 4F");
        cout << "\a";
    }
}

int ReadHowManyQuestions()
{
    int Number = 0;

    do
    {
        cout << "How Many Questions do you want to play? ";
        cin >> Number;
    } while (Number <= 0);

    return Number;
}

enQuestionLevel ReadQuestionsLevel()
{
    short Choice;

    do
    {
        cout << "\nPlease enter your choice [1]:Easy, [2]:Med, [3]:Hard, [4]:Mix ? ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 4);
    return (enQuestionLevel)Choice;
}

enOperationType ReadOperationType()
{
    short Choice;

    do
    {
        cout << "\nPlease enter your choice [1] Add, [2] Subb, [3] Mul, [4] Div, [5] Mix? ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 5);

    return (enOperationType)Choice;

}

struct stQuesion
{
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionLevel QuesionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult;
};

struct stQuizz
{
    stQuesion QuestionList[100];
    short NumberOfQuesions = 0;
    enQuestionLevel QuesionLevel;
    enOperationType OpType;
    short NumberOfRightAnswers = 0;
    short NumberOfWrongAnswers = 0;
    bool isPass = false;
};

int SimpleCalculator(int Number1, int Number2, enOperationType OpType)
{
    switch (OpType)
    {
    case enOperationType::Add:
        return Number1 + Number2;
    case enOperationType::Sub:
        return Number1 - Number2;
    case enOperationType::Mult:
        return Number1 * Number2;
    case enOperationType::Div:
        return Number1 / Number2;
    default:
        return Number1 + Number2;
    }
}

enOperationType GetRandomOperationType()
{
    short Op = RandomNumber(1, 4);
    return (enOperationType)Op;
}

stQuesion GenerateQuesion(enQuestionLevel QuesionLevel, enOperationType OpType)
{
    stQuesion Question;

    if (QuesionLevel == enQuestionLevel::Mix)
    {
        QuesionLevel = (enQuestionLevel)RandomNumber(1, 3);
    }

    if (OpType == enOperationType::MixOp)
    {
        OpType = GetRandomOperationType();
    }

    Question.OperationType = OpType;

    switch (QuesionLevel)
    {
    case enQuestionLevel::EasyLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);

        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuesionLevel = QuesionLevel;
        return Question;

    case enQuestionLevel::MedLevel:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);

        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuesionLevel = QuesionLevel;
        return Question;

    case enQuestionLevel::HardLevel:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);

        Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, Question.OperationType);
        Question.QuesionLevel = QuesionLevel;
        return Question;
    }

    return Question;
}

void GenerateQuizzQuestions(stQuizz& Quizz)
{
    for (short Question = 0; Question < Quizz.NumberOfQuesions; Question++)
    {
        Quizz.QuestionList[Question] = GenerateQuesion(Quizz.QuesionLevel, Quizz.OpType);
    }
}

int ReadPositiveNumber(string Message)
{
    int Number = 0;

    do
    {
        cout << Message << endl;
        cin >> Number;
    } while (Number <= 0);

    return Number;
}

int ReadQuestionAnswer()
{
    int Answer = 0;
    cin >> Answer;
    return Answer;
}

void PrintTheQuestion(stQuizz& Quizz, short QuestionNumber)
{
    cout << "\n";
    cout << "Question [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuesions << "]\n\n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << endl;
    cout << Quizz.QuestionList[QuestionNumber].Number2 << "";
    cout << GetOpTypesSymbol(Quizz.QuestionList[QuestionNumber].OperationType);
    cout << "\n________________" << endl;
}

void CorrectTheQuestionlistAnswers(stQuizz& Quizz, short QuestionNumber)
{
    if (Quizz.QuestionList[QuestionNumber].PlayerAnswer != Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        Quizz.NumberOfWrongAnswers++;

        cout << "Wrong Answer :-( \n";
        cout << "The right answer is :";
        cout << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
        cout << "\n";
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.NumberOfRightAnswers++;

        cout << "Right Answer :-) \n";
    }
    cout << endl;

    SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);
}

void AskAndCorrectQuestionListAnswer(stQuizz& Quizz)
{

    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuesions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);

        Quizz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();

        CorrectTheQuestionlistAnswers(Quizz, QuestionNumber);
    }

    Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);

}

string GetFinalResultsText(bool Pass)
{
    if (Pass)
        return "Pass :-)";
    else
        return "Fail :-(";
}

void PrintQuizzResults(stQuizz Quizz)
{
    cout << "\n";
    cout << "______________________________\n\n";
    cout << "Final Result : " << GetFinalResultsText(Quizz.isPass);
    cout << "\n______________________________\n\n";

    cout << "Number of questions: " << Quizz.NumberOfQuesions << endl;
    cout << "Question Level     : " << GetQuesionsLevelText(Quizz.QuesionLevel) << endl;
    cout << "OpType             : " << GetOpTypesSymbol(Quizz.OpType) << endl;
    cout << "Number of Right Answers: " << Quizz.NumberOfRightAnswers << endl;
    cout << "Number of Wrong Answers: " << Quizz.NumberOfWrongAnswers << endl;
    cout << "______________________________\n";
}

void PlayMathGame()
{
    stQuizz Quizz;
    Quizz.NumberOfQuesions = ReadHowManyQuestions();
    Quizz.QuesionLevel = ReadQuestionsLevel();
    Quizz.OpType = ReadOperationType();

    GenerateQuizzQuestions(Quizz);
    AskAndCorrectQuestionListAnswer(Quizz);
    PrintQuizzResults(Quizz);
    
}

void ResetScreen()
{
    system("cls");
    system("color 0F");
}

void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        ResetScreen();
        PlayMathGame();
        cout << "Do you want to play again? Y/N";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
    //Seeds the random number Generator in C++, called only once.
    srand((unsigned)time(NULL));

    StartGame();


}