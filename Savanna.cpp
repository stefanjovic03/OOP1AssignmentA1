#include "Savanna.hpp"
#include "Zoo.hpp"

Savanna::Savanna(int base_column, int base_row, int width, int height) : Enclosure(base_column, base_row, width, height) {}

EnclosureType Savanna::getType() const
{
  return EnclosureType::Savanna;
}

std::string Savanna::getDisplayString() const
{
  return "Savanna";
}

bool Savanna::isAnimalAllowed(AnimalType animal) const
{
  if (animal != AnimalType::Lion && animal != AnimalType::Giraffe)
  {
    return false;
  }

  if (getAnimals().empty())
  {
    return true;
  }

  return getAnimals().front()->getType() == animal;
}

int Savanna::calculateRating(const Zoo& zoo) const
{
  int area = getWidth() * getHeight();
  int giraffe_count = 0;
  int lion_count = 0;

  for (Animal* a :getAnimals())
  {
    if (a->getType() == AnimalType::Giraffe)
    {
      ++giraffe_count;
    }
    else if (a->getType() == AnimalType::Lion)
    {
      ++lion_count;
    }
  }

  int rating = 0;
  rating += area * 2;
  rating += giraffe_count * 3;

  if (lion_count > area / 2)
  {
    rating += lion_count * 2;
  }
  else
  {
    rating += lion_count * 4;
  }

  int zoo_area = zoo.getWidth() * zoo.getHeight();
  if (area > zoo_area / 2)
  {
    rating *= 2;
  }

  return rating;
}