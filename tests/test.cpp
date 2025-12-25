#include <gtest.h>
#include "TStack.h"
#include "TArithExpr.h"


TEST(TArithExprTest, ConstructorAndGetters)
{
  TArithExpr expr("1+2");
  EXPECT_EQ(expr.GetExpression(), "1+2");
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(TArithExprTest, SetExpression)
{
  TArithExpr expr;
  expr.SetExpression("3+4");
  EXPECT_EQ(expr.GetExpression(), "3+4");
}

TEST(TArithExprTest, GetErrorCountForValidExpression)
{
  TArithExpr expr("(1+2)*(3-4)");
  EXPECT_TRUE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(TArithExprTest, GetErrorCountForInvalidExpression)
{
  TArithExpr expr("(1+2*(3-4)");
  expr.CheckSyntax();
  EXPECT_GT(expr.GetErrorCount(), 0);
}

TEST(TArithExprTest, ConvertToPostfixSimple)
{
  TArithExpr expr("1+2");
  EXPECT_TRUE(expr.ConvertToPostfix());
  EXPECT_EQ(expr.GetPostfixForm(), "1 2 + ");
}

TEST(TArithExprTest, ConvertToPostfixComplex)
{
  TArithExpr expr("1+2*(3-2)-4");
  EXPECT_TRUE(expr.ConvertToPostfix());
  EXPECT_EQ(expr.GetPostfixForm(), "1 2 3 2 - * + 4 - ");
}

TEST(TArithExprTest, ConvertToPostfixReturnsFalseForInvalid)
{
  TArithExpr expr("(1+2*(3-4)");
  EXPECT_FALSE(expr.ConvertToPostfix());
}

TEST(TArithExprTest, CalculateSimple)
{
  TArithExpr expr("1+2");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 3.0);
}

TEST(TArithExprTest, CalculateComplex)
{
  TArithExpr expr("(2+3)*4-5/2");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 17.5);
}

TEST(TArithExprTest, CalculateWithParentheses)
{
  TArithExpr expr("((1+2)*3)/2");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 4.5);
}

TEST(TArithExprTest, CalculateDivisionByZeroThrows)
{
  TArithExpr expr("1/0");
  expr.ConvertToPostfix();
  EXPECT_THROW(expr.Calculate(), std::runtime_error);
}

TEST(TArithExprTest, InvalidExpressionThrowsOnCalculate)
{
  TArithExpr expr("1++1");
  expr.ConvertToPostfix();
  EXPECT_THROW(expr.Calculate(), std::runtime_error);
}

TEST(TArithExprTest, StaticInfixToPostfix)
{
  EXPECT_EQ(TArithExpr::InfixToPostfix("1+2"), "1 2 + ");
  EXPECT_EQ(TArithExpr::InfixToPostfix("(1+2)*3"), "1 2 + 3 * ");
}

TEST(TArithExprTest, StaticInfixToPostfixThrowsForInvalid)
{
  EXPECT_THROW(TArithExpr::InfixToPostfix("(1+2"), const char*);
}

TEST(TArithExprTest, StaticEvaluateExpression)
{
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("1+2"), 3.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("2*3+4"), 10.0);
}

TEST(TArithExprTest, StaticEvaluateExpressionThrowsForInvalid)
{
  EXPECT_THROW(TArithExpr::EvaluateExpression("1/0"), std::runtime_error);
  EXPECT_THROW(TArithExpr::EvaluateExpression("(1+2"), const char*);
}

TEST(TArithExprTest, PrintPostfixForm)
{
  TArithExpr expr("1+2");
  expr.ConvertToPostfix();

  std::stringstream ss;
  auto old_buf = std::cout.rdbuf(ss.rdbuf());

  expr.PrintPostfixForm();
  std::cout.rdbuf(old_buf);
  std::string output = ss.str();
  EXPECT_TRUE(output.find("Постфиксная форма:") != std::string::npos);
  EXPECT_TRUE(output.find("1 2 +") != std::string::npos);
}

TEST(TArithExprTest, HanoiTowers)
{
  std::stringstream ss;
  auto old_buf = std::cout.rdbuf(ss.rdbuf());

  TArithExpr::SolveHanoiTowers(3, 'A', 'C', 'B');

  std::cout.rdbuf(old_buf);

  std::string output = ss.str();
  EXPECT_FALSE(output.empty());
  EXPECT_TRUE(output.find("Переместить диск") != std::string::npos);
  size_t pos = 0;
  int moveCount = 0;
  while ((pos = output.find("Переместить диск", pos)) != std::string::npos)
{
    moveCount++;
    pos += 16;
  }
  EXPECT_EQ(moveCount, 7);
}

TEST(BracketCheckTest, CheckSyntaxValidBrackets)
{
  TArithExpr expr("((1+2)*(3-4))");
  EXPECT_TRUE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxMissingClosingBracket)
{
  TArithExpr expr("(1+2*(3-4)");
  expr.CheckSyntax();
  EXPECT_GT(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxMissingOpeningBracket)
{
  TArithExpr expr("1+2)*3-4)");
  expr.CheckSyntax();
  EXPECT_GT(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxNestedBrackets)
{
  TArithExpr expr("(((1+2)*3)-4)");
  EXPECT_TRUE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxMultipleBracketPairs)
{
  TArithExpr expr("(1)+(2)+(3)");
  EXPECT_TRUE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxComplexBracketExpression)
{
  TArithExpr expr("((a+b)*(c-d))/(e+f)");
  EXPECT_TRUE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxEmptyExpression)
{
  TArithExpr expr("");
  EXPECT_FALSE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(BracketCheckTest, CheckSyntaxNoBrackets)
{
  TArithExpr expr("1+2*3");
  EXPECT_TRUE(expr.CheckSyntax());
  EXPECT_EQ(expr.GetErrorCount(), 0);
}

TEST(IntegrationTest, FullExpressionEvaluation)
{
  TArithExpr expr("((2+3)*4)/2");
  EXPECT_TRUE(expr.ConvertToPostfix());
  EXPECT_DOUBLE_EQ(expr.Calculate(), 10.0);
}

TEST(IntegrationTest, MultipleOperations)
{
  TArithExpr expr("1+2*3-4/2");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 5.0);
}

TEST(IntegrationTest, ComplexExpressionWithVariables)
{
  std::map<std::string, double> variables = {{"x", 2.0}, {"y", 3.0}, {"z", 4.0}};

  TArithExpr expr("x+y*z");
  expr.ConvertToPostfix();
  EXPECT_NO_THROW(expr.CalculateWithVariables(variables));
}

TEST(EdgeCaseTest, EmptyExpression)
{
  TArithExpr expr("");
  expr.ConvertToPostfix();
  EXPECT_THROW(expr.Calculate(), const char*);
}

TEST(EdgeCaseTest, SingleNumber)
{
  TArithExpr expr("42");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 42.0);
}

TEST(EdgeCaseTest, LargeExpression)
{
  std::string largeExpr;
  for (int i = 0; i < 10; i++)
{
    largeExpr += std::to_string(i) + "+";
  }
  largeExpr += "10";

  TArithExpr expr(largeExpr);
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 55.0);
}

TEST(EdgeCaseTest, ExpressionWithSpaces)
{
  TArithExpr expr("  ( 1 + 2 ) * 3  ");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 9.0);
}

TEST(EdgeCaseTest, DecimalNumbers)
{
  TArithExpr expr("1.5 + 2.5");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 4.0);
}

TEST(EdgeCaseTest, DivisionWithRemainder)
{
  TArithExpr expr("5/2");
  expr.ConvertToPostfix();
  EXPECT_DOUBLE_EQ(expr.Calculate(), 2.5);
}


TEST(ExceptionTest, DivisionByZero)
{
  TArithExpr expr("1/(3-3)");
  expr.ConvertToPostfix();
  EXPECT_THROW(expr.Calculate(), std::runtime_error);
}

TEST(ExceptionTest, InvalidOperatorSequence)
{
  TArithExpr expr("1++2");
  expr.ConvertToPostfix();
  EXPECT_THROW(expr.Calculate(), std::runtime_error);
}

TEST(ExceptionTest, UnbalancedBracketsInConvertToPostfix)
{
  TArithExpr expr("(1+2");
  EXPECT_FALSE(expr.ConvertToPostfix());
}


TEST(CalculationCorrectnessTest, BasicArithmetic)
{
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("2+3"), 5.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("5-2"), 3.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("3*4"), 12.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("10/2"), 5.0);
}

TEST(CalculationCorrectnessTest, OperatorPrecedence)
{
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("2+3*4"), 14.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("2*3+4"), 10.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("10/2+3"), 8.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("10+2/2"), 11.0);
}

TEST(CalculationCorrectnessTest, ParenthesesPrecedence)
{
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("(2+3)*4"), 20.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("2*(3+4)"), 14.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("(10+2)/2"), 6.0);
}

TEST(CalculationCorrectnessTest, ComplexExpressions)
{
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("2+3*4-5/2"), 11.5);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("(2+3)*(4-1)/2"), 7.5);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("10-2*3+4/2"), 6.0);
}

TEST(CalculationCorrectnessTest, MultipleParentheses)
{
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("((2+3)*4)-5"), 15.0);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("(2+(3*4))/(5-1)"), 3.5);
  EXPECT_DOUBLE_EQ(TArithExpr::EvaluateExpression("((1+2)*(3+4))/2"), 10.5);
}


TEST(TStackTest, DefaultConstructor)
{
  TStack<int> stack;
  EXPECT_EQ(stack.GetSize(), 0);
  EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStackTest, ParameterizedConstructor)
{
  TStack<int> stack(5);
  EXPECT_EQ(stack.GetSize(), 0);
  EXPECT_TRUE(stack.IsEmpty());
  EXPECT_FALSE(stack.IsFull());
}

TEST(TStackTest, CopyConstructor)
{
  TStack<int> stack1(3);
  stack1.Push(1);
  stack1.Push(2);

  TStack<int> stack2(stack1);
  EXPECT_EQ(stack2.GetSize(), 2);
  EXPECT_EQ(stack2.Pop(), 2);
  EXPECT_EQ(stack2.Pop(), 1);
}

TEST(TStackTest, AssignmentOperator)
{
  TStack<int> stack1(3);
  stack1.Push(1);
  stack1.Push(2);

  TStack<int> stack2(1);
  stack2 = stack1;
  EXPECT_EQ(stack2.GetSize(), 2);
  EXPECT_EQ(stack2.Pop(), 2);
  EXPECT_EQ(stack2.Pop(), 1);
}

TEST(TStackTest, PushAndPop)
{
  TStack<int> stack(3);
  stack.Push(10);
  stack.Push(20);
  stack.Push(30);

  EXPECT_EQ(stack.GetSize(), 3);
  EXPECT_TRUE(stack.IsFull());

  EXPECT_EQ(stack.Pop(), 30);
  EXPECT_EQ(stack.Pop(), 20);
  EXPECT_EQ(stack.Pop(), 10);
  EXPECT_TRUE(stack.IsEmpty());
}

TEST(TStackTest, Peek)
{
  TStack<int> stack(3);
  stack.Push(10);
  stack.Push(20);

  EXPECT_EQ(stack.Peek(), 20);
  EXPECT_EQ(stack.GetSize(), 2);
}

TEST(TStackTest, PopEmptyStackThrows)
{
  TStack<int> stack;
  EXPECT_THROW(stack.Pop(), const char*);
}

TEST(TStackTest, PeekEmptyStackThrows)
{
  TStack<int> stack;
  EXPECT_THROW(stack.Peek(), const char*);
}

TEST(TStackTest, PushFullStackThrows)
{
  TStack<int> stack(2);
  stack.Push(1);
  stack.Push(2);
  EXPECT_THROW(stack.Push(3), const char*);
}

TEST(TStackTest, ConstructWithInvalidSizeThrows)
{
  EXPECT_THROW(TStack<int> stack(0), const char*);
  EXPECT_THROW(TStack<int> stack(-1), const char*);
}

TEST(TStackTest, TemplateWithDifferentTypes)
{
  TStack<double> stack1(2);
  stack1.Push(1.5);
  stack1.Push(2.7);
  EXPECT_DOUBLE_EQ(stack1.Pop(), 2.7);
  EXPECT_DOUBLE_EQ(stack1.Pop(), 1.5);

  TStack<std::string> stack2(2);
  stack2.Push("hello");
  stack2.Push("world");
  EXPECT_EQ(stack2.Pop(), "world");
  EXPECT_EQ(stack2.Pop(), "hello");
}