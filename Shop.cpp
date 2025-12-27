#include "Shop.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include "Lion.hpp"
#include "Giraffe.hpp"
#include "Gorilla.hpp"
#include "Dolphin.hpp"


Shop::Shop() : name_{}, available_animals_{} {}

Shop::~Shop()
{
  for (Animal* animal : available_animals_)
  {
    delete animal;
  }
}

bool Shop::tryLoadConfig(const std::string& path)
{
  std::ifstream file(path);
  if (!file.is_open())
  {
    return false;
  }

  std::string line;

  if (!std::getline(file, line) || line != "OOP")
  {
    return false;
  }

  if (!std::getline(file, name_))
  {
    return false;
  }

  while (std::getline(file, line))
  {
    std::stringstream ss(line);
    std::string name, type, age_str, trait_str;

    std::getline(ss, name, ';');
    std::getline(ss, type, ';');
    std::getline(ss, age_str, ';');
    std::getline(ss, trait_str);

    int age = std::stoi(age_str);

    if (type == "Lion")
    {
      int mane = std::stoi(trait_str);
      available_animals_.push_back(new Lion(name, age, mane));
    }
    else if (type == "Giraffe")
    {
      float neck = std::stof(trait_str);
      available_animals_.push_back(new Giraffe(name, age, neck));
    }
    else if (type == "Gorilla")
    {
      float weight = std::stof(trait_str);
      available_animals_.push_back(new Gorilla(name, age, weight));
    }
    else if (type == "Dolphin")
    {
      int fish = std::stoi(trait_str);
      available_animals_.push_back(new Dolphin(name, age, fish));
    }
  }

  return true;
}

void Shop::buy(Animal* animal)
{
  auto it = std::find(available_animals_.begin(), available_animals_.end(), animal);
  if (it != available_animals_.end())
  {
    available_animals_.erase(it);
  }
}

Animal* Shop::getAnimal(const std::string& name)
{
  for (Animal* a : available_animals_)
  {
    std::string aName = a->getName();
    if (aName.size() == name.size())
    {
      bool equal = true;
      for (size_t i = 0; i < name.size(); i++)
      {
        if (std::tolower(aName[i]) != std::tolower(name[i]))
        {
          equal = false;
          break;
        }
      }
      if (equal)
      {
        return a;
      }
    }
  }
  return nullptr;
}

void Shop::printInfo() const
{
  std::cout << "Welcome to the \"" << name_ << "\"!\n\n";

  std::cout << "The following are our prices for the given enclosure types per field:\n";
  std::cout << "- Savanna:   1000 coins\n";
  std::cout << "- Forest:    3000 coins\n";
  std::cout << "- Aquarium: 10000 coins\n\n";

  std::cout <<"We have the following animals for sale:\n";

  if (!available_animals_.empty())
  {
    for (Animal* a : available_animals_)
    {
      std::cout << "- " << a->getDisplayString() << " \"" << a->getName() << "\": " << a->getPrice() << " coins\n";
    }
  }
}

const std::vector<Animal*>& Shop::getAvailableAnimals() const
{
  return available_animals_;
}