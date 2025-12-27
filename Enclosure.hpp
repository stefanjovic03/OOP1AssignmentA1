#ifndef ENCLOSURE_HPP
#define ENCLOSURE_HPP

#include <vector>
#include <string>
#include "Animal.hpp"

enum class EnclosureType
{
  Savanna,
  Forest,
  Aquarium,
  Empty
};

class Zoo;

class Enclosure
{
  private:
  int base_column_;
  int base_row_;
  int width_;
  int height_;
  std::vector<Animal*> animals_;

  public:
  Enclosure(int base_column, int base_row, int width, int height);
  Enclosure(const Enclosure& other) = delete;
  virtual ~Enclosure();

  virtual EnclosureType getType() const = 0;
  virtual std::string getDisplayString() const = 0;
  virtual bool isAnimalAllowed(AnimalType animal) const = 0;
  virtual int calculateRating(const Zoo& zoo) const = 0;

  std::string getFieldString(int column, int row) const;
  bool hasRoom() const;
  void addAnimal(Animal* animal);
  static Enclosure* createEmpty(int base_column, int base_row);

  int getBaseColumn() const;
  int getBaseRow() const;
  int getWidth() const;
  int getHeight() const;
  const std::vector<Animal*>& getAnimals() const;
};

#endif
