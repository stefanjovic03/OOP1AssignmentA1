#include "Empty.hpp"
#include "Zoo.hpp"

Empty::Empty(int base_column, int base_row, int width, int height) : Enclosure(base_column, base_row, width, height) {}

EnclosureType Empty::getType() const
{
  return EnclosureType::Empty;
}

std::string Empty::getDisplayString() const
{
  return "   ";
}

bool Empty::isAnimalAllowed(AnimalType) const
{
  return false;
}

int Empty::calculateRating(const Zoo&) const
{
  return 0;
}
