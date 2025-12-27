# Zoo

In this part of the description, you can find the details about the `Zoo` class, which is the main class in this
assignment. It stores all the enclosures and handles the user commands.

## `Zoo.hpp` / `Zoo.cpp`

### Class `Zoo`

#### Data Members (Member Variables)

- `name_`
    - stores the name as `std::string`
- `shop_`
    - stores the shop as `Shop&`
- `money_`
    - stores the current money amount as `int`
- `width_`
    - stores the width of the zoo as `int`
- `height_`
    - stores the height of the zoo as `int`
- `map_active_`
    - stores if the map output is active as `bool`
- `enclosures_`
    - stores the enclosures as a 2D map as `std::vector<std::vector<Enclosure*>>`
    - If an enclosure spans multiple fields, the map should contain a pointer to this exact enclosure object on all 
      fields that are part of the enclosure.

#### Constructor / Copy Constructor / Destructor

- `Zoo(std::string name, Shop& shop, int money, int width, int height)`
    - constructor of the class
    - initialises all data members accordingly
    - prints the welcome message
- The copy constructor should be deleted explicitly.
- A suitable destructor should be implemented. If the default destructor is used, this should be done explicitly.

#### Methods

- `void processCommand(Command command)`
    - handles the passed command
- getter / setter / further methods as needed

