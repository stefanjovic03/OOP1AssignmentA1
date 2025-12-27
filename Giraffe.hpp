#ifndef GIRAFFE_HPP
#define GIRAFFE_HPP

#include "Animal.hpp"


class Giraffe : public Animal
{
  private:
  float neck_height_;

  public:
  Giraffe(std::string name, int age, float neck_height);
  Giraffe(const Giraffe& other) = delete;
  ~Giraffe() override = default;

  AnimalType getType() const override;
  std::string getDisplayString() const override;
  void printInformation() const override;
  int getPrice() const override;

  float getNeckHeight() const;
};

#endif