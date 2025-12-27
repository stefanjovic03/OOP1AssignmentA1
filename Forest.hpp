#ifndef FOREST_HPP
#define FOREST_HPP

#include "Enclosure.hpp"

class Forest : public Enclosure
{
  public:
  Forest(int base_column, int base_row, int width, int height);
  Forest(const Forest& other) = delete;
  ~Forest() override = default;

  EnclosureType getType() const override;
  std::string getDisplayString() const override;
  bool isAnimalAllowed(AnimalType animal) const override;
  int calculateRating(const Zoo& zoo) const override;
};

#endif
