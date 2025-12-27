#include "Aquarium.hpp"
#include "Zoo.hpp"

Aquarium::Aquarium(int base_column, int base_row, int width, int height) : Enclosure(base_column, base_row, width, height) {}

EnclosureType Aquarium::getType() const
{
  return EnclosureType::Aquarium;
}

std::string Aquarium::getDisplayString() const
{
  return "Aquarium";
}

bool Aquarium::isAnimalAllowed(AnimalType animal) const
{
  return animal == AnimalType::Dolphin;
}

int Aquarium::calculateRating(const Zoo& zoo) const
{
  int dolphin_count = 0;
  for (Animal* a : getAnimals())
  {
    if (a->getType() == AnimalType::Dolphin)
    {
      ++dolphin_count;
    }
  }

  int base_rating = (getWidth() * getHeight()) * 3 + dolphin_count * 4;

  int neighboring_forests = zoo.countNeighboringForests(*this);
  return base_rating / (1 + neighboring_forests);
}
