#include "expression.hpp"

const Operator::StaticData Operator::operatorData[Operator::Type::None] = {
  [Constant] = {.pattern = std::regex("[0-9]+(\\.[0-9]+)?"), .hasChildren = false},
  [Identifier] = {.pattern = std::regex("[a-zA-Z_]\\w*\\b"), .hasChildren = false},
  [Add] = {.pattern = std::regex("\\+"), .hasChildren = true, .priority = 1, .leftPriority = false},
  [Subtract] = {.pattern = std::regex("\\-"), .hasChildren = true, .priority = 1, .leftPriority = false},
  [Multiply] = {.pattern = std::regex("\\*"), .hasChildren = true, .priority = 2, .leftPriority = false},
  [Divide] = {.pattern = std::regex("/"), .hasChildren = true, .priority = 2, .leftPriority = false}
};

bool Operator::operator==(const Operator& rhs) const
{
  return token == rhs.token && leftIndex == rhs.leftIndex && rightIndex == rhs.rightIndex;
}

bool Operator::operator!=(const Operator& rhs) const
{
  return !(*this == rhs);
}

Operator::Type Operator::parseType(const std::string& token)
{
  for (Type t = Type(0); t < Type::None; t = Type(t + 1))
  {
    if (std::regex_match(token, operatorData[t].pattern))
    {
      return t;
    }
  }

  return None;
}

// Returns one if there are no child nodes that need to be filled in
bool Operator::isComplete(Operator op)
{
  return operatorData[op.type].hasChildren == false || (op.leftIndex != uint8_t(-1) && op.rightIndex != uint8_t(-1));
}

uint8_t Operator::findNextParent(const std::vector<Operator>& storage, uint8_t childIndex)
{
  for (uint8_t o = childIndex+1; o < storage.size(); o++)
  {
    if (!isComplete(storage[o]))
    {
      return o;
    }
  }

  return -1;
}

uint8_t Operator::findLastParent(const std::vector<Operator>& storage, uint8_t childIndex)
{
  for (int16_t o = (int16_t)childIndex-1; o >= 0; o--)
  {
    if (!isComplete(storage[o]))
    {
      return o;
    }
  }

  return -1;
}
