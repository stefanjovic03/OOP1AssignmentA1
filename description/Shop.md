# Shop

In this part of the description, you can find the details about the `Shop` class.
It reads all available animals from the config file and stores them until they are bought by the zoo.

## `Shop.hpp` / `Shop.cpp`

### Class `Shop`

#### Data Members (Member Variables)

- `name_`
  - stores the name of the shop as `std::string`
- `available_animals_`
    - stores all available animals from the config as `std::vector<Animal*>`

#### Constructor / Copy Constructor / Destructor

- `Shop()`
    - constructor of the class
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `bool tryLoadConfig(std::string path)`
    - Parses the config file with the given path and creates the animals in the order as they appear in the file.
    - Initialises the data members of the Shop accordingly
    - Returns true on success and false otherwise
- `void buy(Animal* animal)`
    - Removes the given animal from the available animals in the shop
- `Animal* getAnimal(std::string name)`
    - Returns pointer to the animal in the shop with the given name (case-insensitive) or `nullptr` if no such animal
      could be found ([README.md -> Assignment Description](../README.md#assignment-description) -> Starting the Program -> Parsing the Shop Config File)
- `void printInfo()`
    - Prints the shop info as described in the Command `shop` ([README.md -> Assignment Description](../README.md#assignment-description) -> Program Loop -> Command shop)
- getter / setter / further methods as needed
