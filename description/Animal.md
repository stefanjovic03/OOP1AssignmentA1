# Animal

In this part of the description, you can find the details about the `Animal` class, which is the base class for all
animals, as well as information about all Animal subclasses.

## `Animal.hpp` / `Animal.cpp`

### Enum (class) `AnimalType`

This enum (class) collects all animal types.
Those are `Lion`, `Giraffe`, `Gorilla` , and `Dolphin`.

> **Hint:** It is preferable to use strongly typed enum classes instead of ordinary enums.

### Class `Animal`

#### Data Members (Member Variables)

- `name_`
    - stores the name as `std::string`
- `age_`
    - stores the age as `int`

#### Constructor / Copy Constructor / Destructor

- `Animal(std::string name, int age)`
    - constructor of the class
    - initialises all data members accordingly
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- pure `virtual AnimalType getType()`
    - overridden by every subclass, returns the type of the animal
- pure `virtual std::string getDisplayString()`
    - overridden by every subclass, returns the string representation of the animal type
- pure `virtual void printInformation()`
    - overridden by every subclass, prints the animal information
- pure `virtual int getPrice()`
    - overridden by every subclass, calculates the price of this animal and returns it
- getter / setter / further methods as needed

# Lion

In this part of the description, you can find the details about the `Lion` class, which is a subclass of the `Animal`
class.

## `Lion.hpp` / `Lion.cpp`

### Class `Lion` extends `Animal`

#### Data Members (Member Variables)

- `mane_length_`
    - stores the length of the lion's mane in centimeters as `int`

#### Constructor / Copy Constructor / Destructor

- `Lion(std::string name, int age, int mane_length)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `AnimalType getType() override`
    - returns `AnimalType::Lion`
- `std::string getDisplayString() override`
    - returns the string `Lion`
- `void printInformation() override`
    - prints information about this lion in the format `Lion "<NAME>" of age <AGE>: Mane length is <MANE_LENGTH> cm!\n`
- `int getPrice() override`
    - calculates the price of a lion using the formula `5000 + <MANE_LENGTH> * 100` and returns the result
- getter / setter / further methods as needed

# Giraffe

In this part of the description, you can find the details about the `Giraffe` class, which is a subclass of the `Animal`
class.

## `Giraffe.hpp` / `Giraffe.cpp`

### Class `Giraffe` extends `Animal`

#### Data Members (Member Variables)

- `neck_height_`
    - stores the height of the giraffe's neck in meters as `float`

#### Constructor / Copy Constructor / Destructor

- `Giraffe(std::string name, int age, float neck_height)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `AnimalType getType() override`
    - returns `AnimalType::Giraffe`
- `std::string getDisplayString() override`
    - returns the string `Giraffe`
- `void printInformation() override`
    - prints information about this giraffe in the format
      `Giraffe "<NAME>" of age <AGE>: Neck height is <NECK_HEIGHT> m!\n`
    - the `<NECK_HEIGHT>`should be displayed with two decimal places.
- `int getPrice() override`
    - calculates the price of a giraffe using the formula `4000 + <NECK_HEIGHT> * 1000` and returns the result rounded
      down to an integer
- getter / setter / further methods as needed

# Gorilla

In this part of the description, you can find the details about the `Gorilla` class, which is a subclass of the `Animal`
class.

## `Gorilla.hpp` / `Gorilla.cpp`

### Class `Gorilla` extends `Animal`

#### Data Members (Member Variables)

- `weight_`
    - stores the weight of the gorilla in kilogram as `float`

#### Constructor / Copy Constructor / Destructor

- `Gorilla(std::string name, int age, float weight)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `AnimalType getType() override`
    - returns `AnimalType::Gorilla`
- `std::string getDisplayString() override`
    - returns the string `Gorilla`
- `void printInformation() override`
    - prints information about this gorilla in the format `Gorilla "<NAME>" of age <AGE>: Weight is <WEIGHT> kg!\n`
    - `<WEIGHT>`should be displayed with two decimal places.
- `int getPrice() override`
    - calculates the price of a gorilla using the formula `2000 - |150 - <WEIGHT>|` and returns the result rounded down
      to an integer
- getter / setter / further methods as needed

# Dolphin

In this part of the description, you can find the details about the `Dolphin` class, which is a subclass of the `Animal`
class.

## `Dolphin.hpp` / `Dolphin.cpp`

### Class `Dolphin` extends `Animal`

#### Data Members (Member Variables)

- `fish_eaten_per_day_`
    - stores the amount of fish the dolphin eats per day as `int`

#### Constructor / Copy Constructor / Destructor

- `Dolphin(std::string name, int age, int fish_eaten_per_day)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `AnimalType getType() override`
    - returns `AnimalType::Dolphin`
- `std::string getDisplayString() override`
    - returns the string `Dolphin`
- `void printInformation() override`
    - prints information about this dolphin in the format
      `Dolphin "<NAME>" of age <AGE>: <FISH_EATEN_PER_DAY> fish eaten per day!\n`
- `int getPrice() override`
    - calculates the price of a dolphin using the formula `10000 - <FISH_EATEN_PER_DAY> * 10` and returns the result
- getter / setter / further methods as needed
