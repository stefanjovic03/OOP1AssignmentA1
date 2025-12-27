#ifndef AQUARIUM_HPP
#define AQUARIUM_HPP

#include "Enclosure.hpp"

class Aquarium : public Enclosure
{
  public:
  Aquarium(int base_column, int base_row, int width, int height);
  Aquarium(const Aquarium& other) = delete;
  ~Aquarium() override = default;

  EnclosureType getType() const override;
  std::string getDisplayString() const override;
  bool isAnimalAllowed(AnimalType animal) const override;
  int calculateRating(const Zoo& zoo) const override;

};

#endif