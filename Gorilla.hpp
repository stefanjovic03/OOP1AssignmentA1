#ifndef GORILLA_HPP
#define GORILLA_HPP

#include "Animal.hpp"

class Gorilla : public Animal
{
  private:
  float weight_;

  public:
  Gorilla(std::string name, int age, float weight);
  Gorilla(const Gorilla& other) = delete;
  ~Gorilla() override = default;

  AnimalType getType() const override;
  std::string getDisplayString() const override;
  void printInformation() const override;
  int getPrice() const override;

  float getWeight() const;
};

#endif