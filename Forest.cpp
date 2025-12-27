#include "Forest.hpp"
#include "Zoo.hpp"

Forest::Forest(int base_column, int base_row, int width, int height) : Enclosure(base_column, base_row, width, height) {}

EnclosureType Forest::getType() const
{
  return EnclosureType::Forest;
}

std::string Forest::getDisplayString() const
{
  return "Forest";
}

bool Forest::isAnimalAllowed(AnimalType animal) const
{
  return animal == AnimalType::Gorilla;
}

int Forest::calculateRating(const Zoo& zoo) const
{
  int rating = 0;
  int gorilla_count = 0;

  for (Animal* a : getAnimals())
  {
    if (a->getType() == AnimalType::Gorilla)
    {
      ++gorilla_count;
    }
  }

  rating += getWidth() * getHeight();
  rating += gorilla_count * 2;

  if (getBaseRow() == 0 || getBaseColumn() == 0 ||
      getBaseRow() + getHeight() == zoo.getHeight() ||
      getBaseColumn() + getWidth() == zoo.getWidth())
  {
    rating *= 2;
  }

  return rating;
}