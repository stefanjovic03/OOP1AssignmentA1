#ifndef SAVANNA_HPP
#define SAVANNA_HPP

#include "Enclosure.hpp"

class Savanna : public Enclosure
{
  public:
  Savanna(int base_column, int base_row, int width, int height);
  Savanna(const Savanna& other) = delete;
  ~Savanna() override = default;

  EnclosureType getType() const override;
  std::string getDisplayString() const override;
  bool isAnimalAllowed(AnimalType animal) const override;
  int calculateRating(const Zoo& zoo) const override;
};

#endif