#ifndef SHOP_HPP
#define SHOP_HPP

#include <string>
#include <vector>
#include "Animal.hpp"

class Shop 
{
  private:
  std::string name_;
  std::vector<Animal*> available_animals_;

  public:
  Shop();
  Shop(const Shop& other) = delete;
  ~Shop();

  bool tryLoadConfig(const std::string& path);
  void buy(Animal* animal);
  Animal* getAnimal(const std::string& name);
  void printInfo() const;

  std::string getName() const
  {
    return name_;
  }
  const std::vector<Animal*>& getAvailableAnimals() const;
};

#endif