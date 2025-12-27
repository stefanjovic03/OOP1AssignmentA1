#include "Gorilla.hpp"
#include <iostream>
#include <cmath>
#include <iomanip>

Gorilla::Gorilla(std::string name, int age, float weight) : Animal(std::move(name),  age), weight_{weight} {}

AnimalType Gorilla::getType() const
{
  return AnimalType::Gorilla;
}

std::string Gorilla::getDisplayString() const
{
  return "Gorilla";
}

void Gorilla::printInformation() const
{
  std::cout << "- Gorilla \"" << getName() << "\" of age " << getAge() << ": Weight is " << std::fixed << std::setprecision(2) << getWeight() << " kg!\n";
}

int Gorilla::getPrice() const
{
  return static_cast<int>(std::floor(2000 - std::abs(150 - weight_)));
}

float Gorilla::getWeight() const
{
  return weight_;
}
