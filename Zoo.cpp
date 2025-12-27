#include "Zoo.hpp"
#include "Command.hpp"
#include "Enclosure.hpp"
#include "Savanna.hpp"
#include "Forest.hpp"
#include "Aquarium.hpp"
#include <iostream>
#include <algorithm>
#include <cctype>
#include "Utils.hpp"

Zoo::Zoo(std::string name, Shop& shop, int money, int width, int height)
    : name_{std::move(name)},
      shop_{shop},
      money_{money},
      width_{width},
      height_{height},
      map_active_{true},
      enclosures_(height, std::vector<Enclosure*>(width, nullptr))
{
  std::cout << "\nWelcome to your Zoo \"" << name_ << "\"!\n";
  std::cout << "This zoo has a size of " << width_ << " x " << height_ << "!\n\n";
  for (int r = 0; r < height_; ++r)
  {
    for (int c = 0; c < width_; ++c)
    {
      enclosures_[r][c] = empty;
    }
  }
  printMap();
}

Zoo::~Zoo()
{
  std::vector<Enclosure *> deleted;
  for (int r = 0; r < height_; ++r)
  {
    for (int c = 0; c < width_; ++c)
    {
      Enclosure *e = enclosures_[r][c];
      if (e && std::find(deleted.begin(), deleted.end(), e) == deleted.end())
      {
        deleted.push_back(e);
        delete e;
      }
    }
  }

  if (empty && std::find(deleted.begin(), deleted.end(), empty) == deleted.end())
  {
    delete empty;
  }
}

std::string Zoo::getName() const
{
  return name_;
}

int Zoo::getMoney() const
{
  return money_;
}

int Zoo::getWidth() const
{
  return width_;
}

int Zoo::getHeight() const
{
  return height_;
}

bool Zoo::isMapActive() const
{
  return map_active_;
}

void Zoo::toggleMap()
{
  map_active_ = !map_active_;
  if (map_active_)
  {
    std::cout << std::endl;
    printMap();
  }
}

void Zoo::printMap() const
{
  if (!map_active_)
  {
    return;
  }

  std::cout << "   ";

  for (int c = 1; c <= width_; c++)
  {
    std::cout << " " << c << "  ";
  }
  std::cout << "\n";

  std::cout << "  +";
  for (int c = 0; c < width_; c++)
  {
    std::cout << "---+";
  }
  std::cout << "\n";

  for (int r = 0; r < height_; r++)
  {
    std::cout << r + 1 << " |";

    for (int c = 0; c < width_; c++)
    {
      Enclosure *e = enclosures_[r][c];
      if (e)
      {
        std::cout << e->getFieldString(c, r);
      }
      else
      {
        std::cout << "   ";
      }
      if (c != width_ - 1)
      {
        if (c < width_ - 1)
        {
          Enclosure *current = enclosures_[r][c];
          Enclosure *right = enclosures_[r][c + 1];
          if (current != right)
          {
            std::cout << "|";
          }
          else
          {
            std::cout << " ";
          }
        }
        else
        {
          std::cout << " ";
        }
      }
    }

    std::cout << "|\n";

    std::cout << "  +";
    for (int c = 0; c < width_; c++)
    {
      if (r < height_ - 1)
      {
        Enclosure *current = enclosures_[r][c];
        Enclosure *bottom = enclosures_[r + 1][c];
        if (current != bottom)
        {
          std::cout << "---+";
        }
        else
        {
          std::cout << "   +";
        }
      }
      else if (r == height_ - 1)
      {
        std::cout << "---+";
      }
      else
      {
        std::cout << "   +";
      }
    }
    std::cout << "\n";
  }
}

void Zoo::addEnclosure(Enclosure *enclosure)
{
  int col = enclosure->getBaseColumn();
  int row = enclosure->getBaseRow();
  int w = enclosure->getWidth();
  int h = enclosure->getHeight();

  for (int r = row; r < row + h; ++r)
  {
    for (int c = col; c < col + w; ++c)
    {
      enclosures_[r][c] = enclosure;
    }
  }
}

Enclosure *Zoo::getEnclosureAt(int column, int row) const
{
  if (column < 0 || column >= width_ || row < 0 || row >= height_)
  {
    return nullptr;
  }

  Enclosure* enclosure = enclosures_[row][column];
  if (!enclosure || enclosure->getType() == EnclosureType::Empty)
  {
    return nullptr;
  }
  return enclosure;
}

void Zoo::decreaseMoney(int amount)
{
  money_ -= amount;
}

void Zoo::increaseMoney(int amount)
{
  money_ += amount;
}

int Zoo::countNeighboringForests(const Enclosure &enclosure) const
{
  std::vector<Enclosure *> neighbors;
  int r1 = enclosure.getBaseRow();
  int r2 = r1 + enclosure.getHeight();
  int c1 = enclosure.getBaseColumn();
  int c2 = c1 + enclosure.getWidth();

  for (int r = r1 - 1; r <= r2; ++r)
  {
    for (int c = c1 - 1; c <= c2; ++c)
    {
      if (r < 0 || r >= height_ || c < 0 || c >= width_)
      {
        continue;
      }

      Enclosure *neighbor = enclosures_[r][c];

      if (neighbor && neighbor != &enclosure &&
          neighbor->getType() == EnclosureType::Forest &&
          std::find(neighbors.begin(), neighbors.end(), neighbor) == neighbors.end())
      {
        neighbors.push_back(neighbor);
      }
    }
  }
  return static_cast<int>(neighbors.size());
}

void Zoo::processCommand(const Command &command)
{
  std::string name = command.getName();
  std::transform(name.begin(), name.end(), name.begin(), ::tolower);

  if (command.getType() == CommandType::WRONG_PARAM)
  {
    return;
  }

  if (name == "quit")
  {
    return;
  }
  else if (name == "map")
  {
    if (command.getArgumentCount() != 0)
    {
      return;
    }
    toggleMap();
  }
  else if (name == "shop")
  {
    if (command.getArgumentCount() != 0)
    {
      return;
    }
    shop_.printInfo();
  }
  else if (name == "info")
  {
    if (command.getArgumentCount() == 0)
    {
      int animals = 0, empty_fields = 0, empty_enclosures = 0;
      std::vector<Enclosure *> seen;

      for (int r = 0; r < height_; ++r)
      {
        for (int c = 0; c < width_; ++c)
        {
          Enclosure *e = enclosures_[r][c];

          if (e->getType() == EnclosureType::Empty)
          {
            ++empty_fields;
            continue;
          }

          if (std::find(seen.begin(), seen.end(), e) == seen.end())
          {
            seen.push_back(e);

            if (e->getAnimals().empty())
            {
              ++empty_enclosures;
            }
            animals += static_cast<int>(e->getAnimals().size());
          }
        }
      }
      std::cout << "Zoo Name: " << name_ << "\n";
      std::cout << "Money: " << money_ << " coin(s)\n";
      std::cout << "Number of Animals: " << animals << "\n";
      std::cout << "Empty fields: " << empty_fields << "\n";
      std::cout << "Empty enclosures: " << empty_enclosures << "\n";
    }
    else if (command.getArgumentCount() == 2)
    {
      int col, row;
      if (!Utils::decimalStringToInt(command.getArgument(0), col) ||
          !Utils::decimalStringToInt(command.getArgument(1), row) ||
          col < 1 || col > width_ || row < 1 || row > height_)
      {
        std::cout << "[ERROR] Invalid field position!\n";
        return;
      }

      Enclosure *e = getEnclosureAt(col - 1, row - 1);
      if (!e)
      {
        std::cout << "[ERROR] Field is not part of an enclosure!\n";
        return;
      }

      std::cout << "Enclosure: " << e->getDisplayString() << "\n";
      const auto &animals = e->getAnimals();
      std::cout << "List of inhabitants:\n";
      if (!animals.empty())
      {
        for (Animal *a : animals)
          a->printInformation();
      }
    }
  }
  else if (name == "build")
  {
    if (command.getArgumentCount() != 5)
    {
      return;
    }

    std::string type = command.getArgument(0);
    std::transform(type.begin(), type.end(), type.begin(), ::tolower);

    int cost;
    Enclosure *e = nullptr;

    if (type == "savanna")
    {
      cost = 1000;
    }
    else if (type == "forest")
    {
      cost = 3000;
    }
    else if (type == "aquarium")
    {
      cost = 10000;
    }
    else
    {
      std::cout << "[ERROR] No enclosure with given type!\n";
      return;
    }

    int col, row, w, h;

    if (!Utils::decimalStringToInt(command.getArgument(1), col) ||
        !Utils::decimalStringToInt(command.getArgument(2), row))
    {
      std::cout << "[ERROR] Invalid field position!\n";
      return;
    }

    if (!Utils::decimalStringToInt(command.getArgument(3), w) || w <= 0 ||
        !Utils::decimalStringToInt(command.getArgument(4), h) || h <= 0)
    {
      std::cout << "[ERROR] Invalid width or height!\n";
      return;
    }

    if (type == "savanna")
    {
      e = new Savanna(col - 1, row - 1, w, h);
    }
    else if (type == "forest")
    {
      e = new Forest(col - 1, row - 1, w, h);
    }
    else if (type == "aquarium")
    {
      e = new Aquarium(col - 1, row - 1, w, h);
    }

    if (col < 1 || col > width_ || row < 1 || row > height_)
    {
      delete e;
      std::cout << "[ERROR] Invalid field position!\n";
      return;
    }

    int total = cost * w * h;

    if (money_ < total)
    {
      delete e;
      std::cout << "[ERROR] There is not enough money!\n";
      return;
    }

    if (col - 1 + w > width_ || row - 1 + h > height_)
    {
      delete e;
      std::cout << "[ERROR] Enclosure does not fit!\n";
      return;
    }

    for (int r = row - 1; r < row - 1 + h; ++r)
    {

      for (int c = col - 1; c < col - 1 + w; ++c)
      {

        if (enclosures_[r][c]->getType() != EnclosureType::Empty)
        {
          delete e;
          std::cout << "[ERROR] Enclosure does not fit!\n";
          return;
        }
      }
    }

    decreaseMoney(total);
    addEnclosure(e);

    if (map_active_)
    {
      std::cout << "\n";
      printMap();
    }
  }
  else if (name == "buy")
  {
    if (command.getArgumentCount() != 3)
    {
      return;
    }

    std::string animal_name = command.getArgument(0);
    int col, row;

    Animal *a = shop_.getAnimal(animal_name);

    if (!a)
    {
      std::cout << "[ERROR] No animal with given name in the shop!\n";
      return;
    }

    if (!Utils::decimalStringToInt(command.getArgument(1), col) ||
        !Utils::decimalStringToInt(command.getArgument(2), row) ||
        col < 1 || col > width_ || row < 1 || row > height_)
    {
      std::cout << "[ERROR] Invalid field position!\n";
      return;
    }

    int price = a->getPrice();

    if (money_ < price)
    {
      std::cout << "[ERROR] There is not enough money!\n";
      return;
    }

    Enclosure *e = getEnclosureAt(col - 1, row - 1);

    if (!e)
    {
      std::cout << "[ERROR] Field is not part of an enclosure!\n";
      return;
    }

      if (!e->hasRoom())
      {
        std::cout << "[ERROR] There is not enough space in this enclosure!\n";
        return;
      }

    if (!e->isAnimalAllowed(a->getType()))
    {
      std::cout << "[ERROR] This animal is not allowed here!\n";
      return;
    }

    decreaseMoney(price);
    shop_.buy(a);
    e->addAnimal(a);

    if (map_active_)
    {
      std::cout << "\n";
      printMap();
    }
    return;
  }
  else if (name == "rate")
  {
    if (command.getArgumentCount() != 0)
    {
      return;
    }

    std::vector<Enclosure *> unique;

    for (int r = 0; r < height_; ++r)
    {
      for (int c = 0; c < width_; ++c)
      {
        Enclosure *e = enclosures_[r][c];

        if (e && e->getType() != EnclosureType::Empty &&
          std::find(unique.begin(), unique.end(), e) == unique.end())
        {
          unique.push_back(e);
        }
      }
    }

    if (unique.empty())
    {
      std::cout << "Individual ratings of enclosures:\n";
      std::cout << "Your zoo has an overall rating of 0!\n";

      if (map_active_)
      {
        std::cout << "\n";
        printMap();
      }
      return;
    }

    int sum = 0;
    std::cout << "Individual ratings of enclosures:\n";

    for (Enclosure *e : unique)
    {
      int r = e->calculateRating(*this);
      sum += r;
      std::cout << "- " << e->getDisplayString();
      std::cout << " (" << e->getBaseColumn() + 1;
      std::cout << "/" << e->getBaseRow() + 1 << "): ";
      std::cout << r << "\n";
    }

    std::cout << "Your zoo has an overall rating of " << sum << "!\n";

    if (map_active_)
    {
      std::cout << "\n";
      printMap();
    }
  }
}