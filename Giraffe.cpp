#include "Giraffe.hpp"
#include <iostream>
#include <cmath>
#include <iomanip>

Giraffe::Giraffe(std::string name, int age, float neck_height) : Animal(std::move(name), age), neck_height_{neck_height} {}

AnimalType Giraffe::getType() const
{
  return AnimalType::Giraffe;
}

std::string Giraffe::getDisplayString() const
{
  return "Giraffe";
}

void Giraffe::printInformation() const
{
  std::cout << "- Giraffe \"" << getName() << "\" of age " << getAge() << ": Neck height is " << std::fixed << std::setprecision(2) << neck_height_ << " m!\n";
}

int Giraffe::getPrice() const
{
  return static_cast<int>(std::floor(4000 + neck_height_ * 1000));
}

float Giraffe::getNeckHeight() const
{
  return neck_height_;
}