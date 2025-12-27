#ifndef LION_HPP
#define LION_HPP

#include "Animal.hpp"

class Lion : public Animal
{
  private:
  int mane_length_;

  public:
  Lion(std::string name, int age, int mane_length_);
  Lion(const Lion& other) = delete;
  ~Lion() override = default;

  AnimalType getType() const override;
  std::string getDisplayString() const override;
  void printInformation() const override;
  int getPrice() const override;

  int getManeLength() const;
};

#endif