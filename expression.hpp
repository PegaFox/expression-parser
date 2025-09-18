#ifndef PEGAFOX_EXPRESSION_PARSER_EXPRESSION_HPP
#define PEGAFOX_EXPRESSION_PARSER_EXPRESSION_HPP

#include <cassert>
#include <cstdint>
#include <string>
#include <vector>
#include <regex>

struct Operator
{
  /*enum Type
  {
    Constant,
    Identifier,
    Add,
    Subtract,
    Multiply,
    Divide,
    None
  } type = None;*/
  uint16_t type = -1;

  struct StaticData
  {
    std::regex pattern = std::regex("^");
    bool hasChildren = false;

    uint8_t priority = 0;
    bool leftPriority = false;
  };
  
  std::string_view token;
  uint8_t leftIndex = -1;
  uint8_t rightIndex = -1;

  bool operator==(const Operator& rhs) const;

  bool operator!=(const Operator& rhs) const;

  static uint16_t parseType(const StaticData* types, uint16_t typeCount, const std::string& token);

  #ifdef NO_EXPRESSION_PARSER_PARSE_EXPRESSION_IMPLEMENTATION

  template <typename InputIterator>
  static std::vector<Operator> parseExpression(InputIterator begin, InputIterator end);

  #else

  template <typename InputIterator>
  static std::vector<Operator> parseExpression(const StaticData* types, uint16_t typeCount, InputIterator expressionBegin, InputIterator expressionEnd)
  {
    std::vector<Operator> storage;

    for (InputIterator str = expressionBegin; str != expressionEnd; str++)
    {
      storage.push_back(Operator{parseType(types, typeCount, *str), *str, uint8_t(-1), uint8_t(-1)});
    }

    uint8_t rootIndex = 0;
    bool changed = true;
    while (changed)
    {
      changed = false;
      for (uint8_t o = 0; o < storage.size(); o++)
      {
        if (isComplete(types, storage[o]) && (types[storage[o].type].hasChildren || (storage[o].leftIndex == uint8_t(-1) && storage[o].rightIndex == uint8_t(-1))))
        {
          uint8_t leftParentIndex = findLastParent(types, storage, o);
          uint8_t rightParentIndex = findNextParent(types, storage, o);

          bool leftAssociative = (leftParentIndex != uint8_t(-1) && types[storage[leftParentIndex].type].leftPriority) || (rightParentIndex != uint8_t(-1) && types[storage[rightParentIndex].type].leftPriority);
          uint8_t leftPriority = leftParentIndex != uint8_t(-1) ? types[storage[leftParentIndex].type].priority : 0;
          uint8_t rightPriority = rightParentIndex != uint8_t(-1) ? types[storage[rightParentIndex].type].priority : 0;

          if (leftPriority == 0 && rightPriority == 0)
          {
            continue;
          }

          if (leftPriority == rightPriority)
          {
            leftPriority += !leftAssociative;
            rightPriority += leftAssociative;
          }

          if (leftPriority > rightPriority)
          {
            storage[leftParentIndex].rightIndex = o;

            if (!types[storage[o].type].hasChildren)
            {
              storage[o].leftIndex = 0;
            }

            if (rootIndex == o)
            {
              rootIndex = leftParentIndex;
            }

            changed = true;
          } else
          {
            storage[rightParentIndex].leftIndex = o;

            if (!types[storage[o].type].hasChildren)
            {
              storage[o].rightIndex = 0;
            }

            if (rootIndex == o)
            {
              rootIndex = rightParentIndex;
            }

            changed = true;
          }
        }
      }
    }

    storage.insert(storage.begin(), storage[rootIndex]);
    storage.erase(storage.begin() + rootIndex+1);
    for (uint8_t o = 0; o < storage.size(); o++)
    {
      if (types[storage[o].type].hasChildren)
      {
        if (storage[o].leftIndex == rootIndex)
        {
          storage[o].leftIndex = 0;
        } if (storage[o].leftIndex < rootIndex)
        {
          storage[o].leftIndex++;
        }

        if (storage[o].rightIndex == rootIndex)
        {
          storage[o].rightIndex = 0;
        } if (storage[o].rightIndex < rootIndex)
        {
          storage[o].rightIndex++;
        }
      }
    }

    return storage;
  }

  #endif

private:
  // Returns one if there are no child nodes that need to be filled in
  static bool isComplete(const StaticData* types, Operator op);

  static uint8_t findNextParent(const StaticData* types, const std::vector<Operator>& storage, uint8_t childIndex);

  static uint8_t findLastParent(const StaticData* types, const std::vector<Operator>& storage, uint8_t childIndex);
};

#endif // PEGAFOX_EXPRESSION_PARSER_EXPRESSION_HPP
