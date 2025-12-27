#ifndef DOLPHIN_HPP
#define DOLPHIN_HPP

#include "Animal.hpp"

class Dolphin : public Animal
{
  private:
  int fish_eaten_per_day_;

  public:
  Dolphin(std::string name, int age, int fish_eaten_per_day);
  Dolphin(const Dolphin& other) = delete;
  ~Dolphin() override = default;

  AnimalType getType() const override;
  std::string getDisplayString() const override;
  void printInformation() const override;
  int getPrice() const override;

  int getFishEatenPerDay() const;
};

#endif