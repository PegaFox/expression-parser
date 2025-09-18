#include "expression.hpp"

/*const Operator::StaticData Operator::types[Operator::Type::None] = {
  [Constant] = {.pattern = std::regex("[0-9]+(\\.[0-9]+)?"), .hasChildren = false},
  [Identifier] = {.pattern = std::regex("[a-zA-Z_]\\w*\\b"), .hasChildren = false},
  [Add] = {.pattern = std::regex("\\+"), .hasChildren = true, .priority = 1, .leftPriority = false},
  [Subtract] = {.pattern = std::regex("\\-"), .hasChildren = true, .priority = 1, .leftPriority = false},
  [Multiply] = {.pattern = std::regex("\\*"), .hasChildren = true, .priority = 2, .leftPriority = false},
  [Divide] = {.pattern = std::regex("/"), .hasChildren = true, .priority = 2, .leftPriority = false}
};*/

bool Operator::operator==(const Operator& rhs) const
{
  return token == rhs.token && leftIndex == rhs.leftIndex && rightIndex == rhs.rightIndex;
}

bool Operator::operator!=(const Operator& rhs) const
{
  return !(*this == rhs);
}

uint16_t Operator::parseType(const StaticData* types, uint16_t typeCount, const std::string& token)
{
  for (uint16_t t = 0; t < typeCount; t++)
  {
    if (std::regex_match(token, types[t].pattern))
    {
      return t;
    }
  }

  return -1;
}

// Returns one if there are no child nodes that need to be filled in
bool Operator::isComplete(const StaticData* types, Operator op)
{
  return types[op.type].hasChildren == false || (op.leftIndex != uint8_t(-1) && op.rightIndex != uint8_t(-1));
}

uint8_t Operator::findNextParent(const StaticData* types, const std::vector<Operator>& storage, uint8_t childIndex)
{
  for (uint8_t o = childIndex+1; o < storage.size(); o++)
  {
    if (!isComplete(types, storage[o]))
    {
      return o;
    }
  }

  return -1;
}

uint8_t Operator::findLastParent(const StaticData* types, const std::vector<Operator>& storage, uint8_t childIndex)
{
  for (int16_t o = (int16_t)childIndex-1; o >= 0; o--)
  {
    if (!isComplete(types, storage[o]))
    {
      return o;
    }
  }

  return -1;
}
