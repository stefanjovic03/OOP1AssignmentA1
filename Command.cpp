#include "Command.hpp"
#include <algorithm>
#include <cctype>

Command::Command(std::vector<std::string>& input)
{
  if (input.empty())
  {
    type_ = CommandType::INVALID;
    return;
  }

  std::string cmd = input[0];
  std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::tolower);

  if (cmd == "shop")
  {
    type_ = CommandType::SHOP;
  }
  else if (cmd == "info")
  {
    type_ = CommandType::INFO;
  }
  else if (cmd == "map")
  {
    type_ = CommandType::MAP;
  }
  else if (cmd == "build")
  {
    type_ = CommandType::BUILD;
  }
  else if (cmd == "buy")
  {
    type_ = CommandType::BUY;
  }
  else if (cmd == "quit")
  {
    type_ = CommandType::QUIT;
  }
  else if (cmd == "rate")
  {
    type_ = CommandType::RATE;
  }
  else
  {
    type_ = CommandType::INVALID;
  }
  
  input.erase(input.begin());
  parameters_ = input;
}

Command::Command(CommandType type) : type_{type} {}

bool Command::isQuit() const
{
  return type_ == CommandType::QUIT;
}

CommandType Command::getType() const
{
  return type_;
}

std::vector<std::string>& Command::getParameters()
{
  return parameters_;
}

void Command::setType(CommandType type)
{
  type_ = type;
}

int Command::getArgumentCount() const
{
  return static_cast<int>(parameters_.size());
}

std::string Command::getArgument(int index) const
{
  if (index < 0 || index >= static_cast<int>(parameters_.size()))
  {
    return "";
  }
  return parameters_[index];
}

std::string Command::getName() const
{
  switch(type_)
  {
    case CommandType::SHOP:
    {
      return "shop";
    }
    case CommandType::INFO:
    {
      return "info";
    }
    case CommandType::MAP:
    {
      return "map";
    }
    case CommandType::BUILD:
    {
      return "build";
    }
    case CommandType::BUY:
    {
      return "buy";
    }
    case CommandType::QUIT:
    {
      return "quit";
    }
    case CommandType::RATE:
    {
      return "rate";
    }
    case CommandType::WRONG_PARAM:
    {
      return "wrong_param";
    }
    default:
    {
      return "invalid";
    }
  }
}