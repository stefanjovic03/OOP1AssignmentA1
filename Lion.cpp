#include "Lion.hpp"
#include <iostream>

Lion::Lion(std::string name, int age, int mane_length) : Animal(std::move(name), age), mane_length_{mane_length} {}

AnimalType Lion::getType() const
{
  return AnimalType::Lion;
}

std::string Lion::getDisplayString() const
{
  return "Lion";
}

void Lion::printInformation() const
{
  std::cout << "- Lion \"" << getName() << "\" of age " << getAge() << ": Mane length is " << mane_length_ << " cm!\n";
}

int Lion::getPrice() const
{
  return 5000 + mane_length_ * 100;
}

int Lion::getManeLength() const
{
  return mane_length_;
}
