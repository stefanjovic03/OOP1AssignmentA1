#ifndef ZOO_HPP
#define ZOO_HPP

#include <string>
#include <vector>
#include "Enclosure.hpp"
#include "Shop.hpp"
#include "Command.hpp"

class Zoo
{
  private:
  std::string name_;
  Shop& shop_;
  int money_;
  int width_;
  int height_;
  bool map_active_;
  std::vector<std::vector<Enclosure*>> enclosures_;
  Enclosure * empty = Enclosure::createEmpty(0, 0);
  public:
  Zoo(std::string name, Shop& shop, int money, int width, int height);
  Zoo(const Zoo& other) = delete;
  ~Zoo();

  void processCommand(const Command& command);
  
  std::string getName() const;
  int getMoney() const;
  int getWidth() const;
  int getHeight() const;
  bool isMapActive() const;

  void toggleMap();
  void printMap() const;

  void addEnclosure(Enclosure* enclosure);
  Enclosure* getEnclosureAt(int column, int row) const;

  void decreaseMoney(int amount);
  void increaseMoney(int amount);

  int countNeighboringForests(const Enclosure& enclosure) const;
};

#endif
