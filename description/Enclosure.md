# Enclosure

In this part of the description, you can find the details about the `Enclosure` class, which is the base class for all
enclosures, as well as information about all enclosure subclasses.

Each enclosure stores a list of animals currently in it. The maximum number of animals is limited by the enclosure size
with the formula `max_animals = width * height`. Individual animals are not placed on a specific position in an
enclosure, but are instead just added to the enclosure in general.

## `Enclosure.hpp` / `Enclosure.cpp`

### Enum (class) `EnclosureType`

This enum (class) collects all enclosure types.
Those are `Savanna`, `Forest`, and `Aquarium`.

> **Hint:** It is preferable to use strongly typed enum classes instead of ordinary enums.

### Class `Enclosure`

#### Data Members (Member Variables)

- `base_column_`
    - stores the column of the top left field of this enclosure as `int`
- `base_row_`
    - stores the row of the top left field of this enclosure as `int`
- `width_`
    - stores the width of this enclosure as `int`
- `height_`
    - stores the height of this enclosure as `int`
- `animals_`
    - stores the inhabitants of this enclosure as `std::vector<Animal*>`

#### Constructor / Copy Constructor / Destructor

- `Enclosure(int base_column, int base_row, int width, int height)`
    - constructor of the class
    - initialises all data members accordingly
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- pure `virtual EnclosureType getType()`
    - overridden by every subclass, returns the type of the enclosure
- pure `virtual std::string getDisplayString()`
    - overridden by every subclass, returns the string representation of the enclosure
- pure `virtual bool isAnimalAllowed(AnimalType animal)`
    - overridden by every subclass, returns if the specified animal type is allowed in this enclosure
- pure `virtual int calculateRating(const Zoo& zoo)`
    - overridden by every subclass, returns the rating for this enclosure
- `std::string getFieldString(int column, int row)`
    - returns the string representation of this enclosure on the specified column and row of the map. For formatting
      details see [README.md -> Assignment Description](../README.md#assignment-description) -> Map.
- `bool hasRoom()`
    - returns true if the enclosure still has space for more animals
- `void addAnimal(Animal* animal)`
    - adds a new animal to this enclosure
- getter / setter / further methods as needed

# Savanna

In this part of the description, you can find the details about the `Savanna` class, which is a subclass of the
`Enclosure` class.

## `Savanna.hpp` / `Savanna.cpp`

### Class `Savanna` extends `Enclosure`

#### Constructor / Copy Constructor / Destructor

- `Savanna(int base_column, int base_row, int width, int height)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `EnclosureType getType() override`
    - returns `EnclosureType::Savanna`
- `std::string getDisplayString() override`
    - returns the string `Savanna`
- `bool isAnimalAllowed(AnimalType animal) override`
    - returns true if all the following statements are true
        - the animal is either a lion or a giraffe
        - there is no different animal type than the one being added already in this enclosure
- `int calculateRating(const Zoo& zoo) override`
    - returns the rating of this savanna enclosure
        - every field in this enclosure gives 2 points
        - every giraffe in this enclosure gives 3 points
        - every lion in this enclosure gives 4 points
            - Since lions need more room than giraffes there is a penalty for having too many lions in the same 
              enclosure. If there are more lions than half the capacity of this enclosure can hold, all lions only 
              give 2 points for this enclosure instead of 4 points each.
        - If the area of this enclosure is bigger than half of the zoo's area, the resulting rating points of this
          enclosure are multiplied by 2.
- getter / setter / further methods as needed

# Aquarium

In this part of the description, you can find the details about the `Aquarium` class, which is a subclass of the
`Enclosure` class.

## `Aquarium.hpp` / `Aquarium.cpp`

### Class `Aquarium` extends `Enclosure`

#### Constructor / Copy Constructor / Destructor

- `Aquarium(int base_column, int base_row, int width, int height)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `EnclosureType getType() override`
    - returns `EnclosureType::Aquarium`
- `std::string getDisplayString() override`
    - returns the string `Aquarium`
- `bool isAnimalAllowed(AnimalType animal) override`
    - returns true if the animal is a dolphin
- `int calculateRating(const Zoo& zoo) override`
    - returns the rating of this aquarium enclosure
        - every field in this enclosure gives 3 points
        - every dolphin in this enclosure gives 4 points
        - Since one cannot easily see the dolphins in dark aquariums, the enclosure gets a penalty for each neighboring
          forest enclosure blocking the sunlight. The resulting rating points of this enclosure are divided by one plus the amount of neighboring forest enclosures (distinct forest enclosures, not forest fields) to this aquarium. An integer division should be used
          (the result of the division is rounded down to the next integer). Neighboring enclosures are all enclosures that share at least one fence post, so diagonally built enclosures are also neighbors.

- getter / setter / further methods as needed

# Forest

In this part of the description, you can find the details about the `Forest` class, which is a subclass of the
`Enclosure` class.

## `Forest.hpp` / `Forest.cpp`

### Class `Forest` extends `Enclosure`

#### Constructor / Copy Constructor / Destructor

- `Forest(int base_column, int base_row, int width, int height)`
    - constructor of the class
    - initialises all data members accordingly (and calls the base class constructor)
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `EnclosureType getType() override`
    - returns `EnclosureType::Forest`
- `std::string getDisplayString() override`
    - returns the string `Forest`
- `bool isAnimalAllowed(AnimalType animal) override`
    - returns true if the animal is a gorilla
- `int calculateRating(const Zoo& zoo) override`
    - returns the rating of this forest enclosure
        - every field in this enclosure gives 1 point
        - every gorilla in this enclosure gives 2 points
        - A forest can protect the zoo from bad weather, so if the enclosure shares at least one border with the 
          edge of the zoo, the resulting rating points of this enclosure are multiplied by 2.
- getter / setter / further methods as needed
