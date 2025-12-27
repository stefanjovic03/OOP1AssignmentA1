#ifndef EMPTY_HPP
#define EMPTY_HPP

#include "Enclosure.hpp"

class Empty : public Enclosure
{
  public:
  Empty(int base_column, int base_row, int width, int height);
  Empty(const Empty& other) = delete;
  ~Empty() override = default;

  EnclosureType getType() const override;
  std::string getDisplayString() const override;
  bool isAnimalAllowed(AnimalType animal) const override;
  int calculateRating(const Zoo& zoo) const override;

};

#endif
