#include "Enclosure.hpp"
#include "Empty.hpp"
#include "Zoo.hpp"
#include <sstream>
#include <iomanip>

Enclosure::Enclosure(int base_column, int base_row, int width, int height) : base_column_{base_column}, base_row_{base_row}, width_{width}, height_{height} {}

Enclosure::~Enclosure()
{ 
  for (Animal* animal : animals_)
  {
    delete animal;
  }
}

bool Enclosure::hasRoom() const
{
  return static_cast<int>(animals_.size()) < width_ * height_;
}

void Enclosure::addAnimal(Animal* animal)
{
  if (hasRoom())
  {
    animals_.push_back(animal);
  }
}

Enclosure* Enclosure::createEmpty(int row, int col)
{
  return new Empty(row, col, 1, 1);
}

std::string Enclosure::getFieldString(int column, int row) const
{
  if (column < base_column_ || column >= base_column_ + width_ || row < base_row_ || row >= base_row_ + height_)
  {
    return "   ";
  }

  int field_index = (row - base_row_) * width_ + (column - base_column_);
  std::string enclosure_letter;
  
  switch (getType())
  {
    case EnclosureType::Savanna: enclosure_letter = "S"; break;
    case EnclosureType::Forest: enclosure_letter = "F"; break;
    case EnclosureType::Aquarium:enclosure_letter = "A"; break;
    case EnclosureType::Empty:enclosure_letter = " "; break;
  }

  if (field_index < static_cast<int>(animals_.size()))
  {
    Animal* a = animals_[field_index];
    std::string display = a->getDisplayString().substr(0, 2);
    return enclosure_letter + display;
  }
  else
  {
    return enclosure_letter + "  ";
  }
}

int Enclosure::getBaseColumn() const
{
  return base_column_;
}

int Enclosure::getBaseRow() const
{
  return base_row_;
}

int Enclosure::getWidth() const
{
  return width_;
}

int Enclosure::getHeight() const
{
  return height_;
}

const std::vector<Animal*>& Enclosure::getAnimals() const
{
  return animals_;
}