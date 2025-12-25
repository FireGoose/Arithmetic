#pragma once

#include "TStack.h"
#include <string>
#include <vector>
#include <cmath>
#include <map>
#include <iomanip>
#include <iostream>

using namespace std;

class TArithExpr
{
private:
  string expression;
  string postfixForm;
  vector<pair<int, int>> bracketPairs;
  int errorCount;

  enum TokenType
  {
    NUMBER, OPERATOR, LEFT_PAREN, RIGHT_PAREN, FUNCTION, VARIABLE
  };

  struct Token
  {
    string value;
    TokenType type;
    int position;
  };

  static int GetPriority(char op);
  static bool IsOperator(char c);
  static bool IsDigit(char c);
  static bool IsLetter(char c);
  static bool IsFunction(const string& str);
  static bool IsNumber(const std::string& str);

  vector<Token> Tokenize(const string& expr) const;
  bool CheckBrackets(const string& expr);
  bool FullSyntaxCheck(const string& expr, string& errorMsg);
  string ToPostfix(const string& expr);
  double EvaluatePostfix(const string& postfix);
  double ApplyOperator(char op, double a, double b);
  double ApplyFunction(const string& func, double arg);

public:
  explicit TArithExpr(const string& expr = "");

  bool CheckSyntax();
  bool ConvertToPostfix();
  double Calculate();
  double CalculateWithVariables(const map<string, double>& variables);

  void SetExpression(const string& expr);
  string GetExpression() const;
  string GetPostfixForm() const;
  int GetErrorCount() const;
  void GetBracketPairs(vector<pair<int, int>>& pairs) const;
  
  void PrintPostfixForm() const;

  static void SolveHanoiTowers(int n, char from, char to, char aux);

  static string InfixToPostfix(const string& infix);
  static double EvaluateExpression(const string& expr);
};

int TArithExpr::GetPriority(char op)
{
  switch (op)
  {
    case '+':
    case '-':
      return 1;
    case '*':
    case '/':
      return 2;
    case '^':
      return 3;
    default:
      return 0;
  }
}

bool TArithExpr::IsOperator(char c)
{
  return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

bool TArithExpr::IsDigit(char c)
{
  return c >= '0' && c <= '9';
}

bool TArithExpr::IsLetter(char c)
{
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool TArithExpr::IsFunction(const string& str)
{
  static const vector<string> functions = {
          "sin", "cos", "tan", "log", "ln", "exp", "sqrt"
  };
  for (const auto& func : functions)
  {
    if (str == func)
    {
      return true;
    }
  }
  return false;
}

static bool IsNumber(const std::string& str)
{
  if (str.empty())
  {
    return false;
  }

  bool hasDecimalPoint = false;
  for (size_t i = 0; i < str.length(); i++)
  {
    if (i == 0 && str[i] == '-')
    {
      continue; // Разрешаем отрицательные числа
    }

    if (str[i] == '.')
    {
      if (hasDecimalPoint)
      {
        return false; // Больше одной точки
      }
      hasDecimalPoint = true;
    }
    else if (!isdigit(str[i]))
    {
      return false;
    }
  }
  return true;
}

TArithExpr::TArithExpr(const string& expr) : expression(expr), errorCount(0), postfixForm("") {}

void TArithExpr::SetExpression(const string& expr)
{
  expression = expr;
  postfixForm = "";
  errorCount = 0;
  bracketPairs.clear();
}

string TArithExpr::GetExpression() const
{
  return expression;
}

string TArithExpr::GetPostfixForm() const
{
  return postfixForm;
}

int TArithExpr::GetErrorCount() const
{
  return errorCount;
}

void TArithExpr::GetBracketPairs(vector<pair<int, int>>& pairs) const
{
  pairs = bracketPairs;
}

vector<TArithExpr::Token> TArithExpr::Tokenize(const string& expr) const
{
  vector<Token> tokens;
  int pos = 0;
  int len = expr.length();

  while (pos < len)
  {
    char c = expr[pos];

    if (isspace(c))
    {
      pos++;
      continue;
    }

    if (IsDigit(c) || c == '.')
    {
      string num;
      while (pos < len && (IsDigit(expr[pos]) || expr[pos] == '.'))
      {
        num += expr[pos];
        pos++;
      }
      tokens.push_back({num, NUMBER, pos - (int)num.length()});
      continue;
    }

    if (IsLetter(c))
    {
      string word;
      while (pos < len && IsLetter(expr[pos]))
      {
        word += expr[pos];
        pos++;
      }

      if (IsFunction(word))
      {
        tokens.push_back({word, FUNCTION, pos - (int)word.length()});
      }
      else
      {
        tokens.push_back({word, VARIABLE, pos - (int)word.length()});
      }
      continue;
    }

    if (c == '(')
    {
      tokens.push_back({string(1, c), LEFT_PAREN, pos});
      pos++;
      continue;
    }

    if (c == ')')
    {
      tokens.push_back({string(1, c), RIGHT_PAREN, pos});
      pos++;
      continue;
    }

    if (IsOperator(c))
    {
      tokens.push_back({string(1, c), OPERATOR, pos});
      pos++;
      continue;
    }

    tokens.push_back({string(1, c), OPERATOR, pos});
    pos++;
  }

  return tokens;
}

bool TArithExpr::CheckBrackets(const string& expr)
{
  TStack<int> stack(expr.length());
  bracketPairs.clear();
  errorCount = 0;

  for (int i = 0; i < (int)expr.length(); i++)
  {
    if (expr[i] == '(')
    {
      stack.Push(i + 1);
    }
    else if (expr[i] == ')')
    {
      if (stack.IsEmpty())
      {
        bracketPairs.push_back({0, i + 1});
        errorCount++;
      }
      else
      {
        int openPos = stack.Pop();
        bracketPairs.push_back({openPos, i + 1});
      }
    }
  }

  while (!stack.IsEmpty())
  {
    int openPos = stack.Pop();
    bracketPairs.push_back({openPos, 0});
    errorCount++;
  }

  return errorCount == 0;
}

bool TArithExpr::FullSyntaxCheck(const string& expr, string& errorMsg)
{
  if (expr.empty())
  {
    errorMsg = "Empty expression";
    return false;
  }

  for (char c : expr)
  {
    if (!IsDigit(c) && !IsOperator(c) && !IsLetter(c) &&
        c != '(' && c != ')' && c != '.' && c != ' ' && c != ',')
    {
      errorMsg = "Invalid character: " + string(1, c);
      return false;
    }
  }

  if (!CheckBrackets(expr))
  {
    errorMsg = "Unbalanced brackets";
    return false;
  }

  return true;
}

bool TArithExpr::CheckSyntax()
{
  string errorMsg;
  return FullSyntaxCheck(expression, errorMsg);
}

string TArithExpr::ToPostfix(const string& expr)
{
  TStack<char> ops(expr.length());
  string postfix;
  vector<Token> tokens = Tokenize(expr);

  for (const auto& token : tokens)
  {
    if (token.type == NUMBER || token.type == VARIABLE)
    {
      postfix += token.value + " ";
    }
    else if (token.type == FUNCTION)
    {
      ops.Push('F');
    }
    else if (token.type == LEFT_PAREN)
    {
      ops.Push('(');
    }
    else if (token.type == RIGHT_PAREN)
    {
      while (!ops.IsEmpty() && ops.Peek() != '(')
      {
        postfix += string(1, ops.Pop()) + " ";
      }
      if (!ops.IsEmpty() && ops.Peek() == '(')
      {
        ops.Pop();
      }
    }
    else if (token.type == OPERATOR)
    {
      char op = token.value[0];
      while (!ops.IsEmpty() && GetPriority(ops.Peek()) >= GetPriority(op))
      {
        postfix += string(1, ops.Pop()) + " ";
      }
      ops.Push(op);
    }
  }

  while (!ops.IsEmpty())
  {
    postfix += string(1, ops.Pop()) + " ";
  }

  return postfix;
}

bool TArithExpr::ConvertToPostfix()
{
  if (!CheckSyntax())
  {
    return false;
  }

  postfixForm = ToPostfix(expression);
  return true;
}

double TArithExpr::ApplyOperator(char op, double a, double b)
{
  switch (op)
  {
    case '+':
      return a + b;
    case '-':
      return a - b;
    case '*':
      return a * b;
    case '/':
      if (b == 0)
      {
        throw runtime_error("Division by zero");
      }
      return a / b;
    case '^':
      return pow(a, b);
    default:
      throw runtime_error("Unknown operator");
  }
}

double TArithExpr::ApplyFunction(const string& func, double arg)
{
  if (func == "sin")
  {
    return sin(arg);
  }
  if (func == "cos")
  {
    return cos(arg);
  }
  if (func == "tan")
  {
    return tan(arg);
  }
  if (func == "log")
  {
    return log10(arg);
  }
  if (func == "ln")
  {
    return log(arg);
  }
  if (func == "exp")
  {
    return exp(arg);
  }
  if (func == "sqrt")
  {
    return sqrt(arg);
  }
  throw runtime_error("Unknown function");
}

double TArithExpr::EvaluatePostfix(const string& postfix)
{
  TStack<double> stack(postfix.length());
  istringstream iss(postfix);
  string token;

  while (iss >> token)
  {
    if (IsDigit(token[0]) || (token[0] == '-' && token.length() > 1 && IsDigit(token[1])))
    {
      stack.Push(stod(token));
    }
    else if (IsFunction(token))
    {
      if (stack.IsEmpty())
      {
        throw runtime_error("Insufficient operands for function");
      }
      double arg = stack.Pop();
      double result = ApplyFunction(token, arg);
      stack.Push(result);
    }
    else if (IsOperator(token[0]))
    {
      if (stack.GetSize() < 2)
      {
        throw runtime_error("Insufficient operands");
      }
      double b = stack.Pop();
      double a = stack.Pop();
      double result = ApplyOperator(token[0], a, b);
      stack.Push(result);
    }
    else
    {
      throw runtime_error("Unknown token: " + token);
    }
  }

  if (stack.GetSize() != 1)
  {
    throw runtime_error("Invalid expression");
  }

  return stack.Pop();
}

double TArithExpr::Calculate()
{
  if (postfixForm.empty() && !ConvertToPostfix())
  {
    throw "Cannot convert to postfix form";
  }

  return EvaluatePostfix(postfixForm);
}

double TArithExpr::CalculateWithVariables(const map<string, double>& variables)
{
  string substitutedExpression = expression;

  for (const auto& var : variables)
  {
    size_t pos = substitutedExpression.find(var.first);
    while (pos != string::npos)
    {
      bool isStartOk = (pos == 0 || !IsLetter(substitutedExpression[pos - 1]));
      bool isEndOk = (pos + var.first.length() >= substitutedExpression.length() ||
                      !IsLetter(substitutedExpression[pos + var.first.length()]));

      if (isStartOk && isEndOk)
      {
        string valueStr = to_string(var.second);
        substitutedExpression.replace(pos, var.first.length(), valueStr);
        pos = substitutedExpression.find(var.first, pos + valueStr.length());
      }
      else
      {
        pos = substitutedExpression.find(var.first, pos + 1);
      }
    }
  }

  TArithExpr substitutedExpr(substitutedExpression);
  substitutedExpr.ConvertToPostfix();
  return substitutedExpr.Calculate();
}

void TArithExpr::PrintPostfixForm() const
{
  cout << "Постфиксная форма: " << postfixForm << endl;
}

void TArithExpr::SolveHanoiTowers(int n, char from, char to, char aux)
{
  if (n == 1)
  {
    cout << "Переместить диск 1 с " << from << " на " << to << endl;
    return;
  }

  SolveHanoiTowers(n - 1, from, aux, to);
  cout << "Переместить диск " << n << " с " << from << " на " << to << endl;
  SolveHanoiTowers(n - 1, aux, to, from);
}

string TArithExpr::InfixToPostfix(const string& infix)
{
  TArithExpr expr(infix);
  if (expr.ConvertToPostfix())
  {
    return expr.GetPostfixForm();
  }
  throw "Invalid expression";
}

double TArithExpr::EvaluateExpression(const string& expr)
{
  TArithExpr arithExpr(expr);
  return arithExpr.Calculate();
}

