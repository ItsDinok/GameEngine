# Style Guide

This is a practice that may seem outdated and pretentious to some, but I dislike opening my codebase to others, so for both of our sakes I figured a style guide was in order.

### Variables
* Variables are in `snake_case`. I am just learning to use it, so you may see `pascalCase`, if so please inform me so I can correct it.
* Private attributes of a class are preceeded by an underscore for better scope clarity. For example: `_renderer`.
* Shadowing is a sign of poor naming decisions, which should be refactored out, or overly dense logic, which can be simplified. If you find yourself using `::var` consider looking for a mistake.
* Constants are in all capitals.

### Classes
* Class names begin with a capital.
* To maintain modularity prefer getters and setters for convenient endpoints
* Modules communicate through the engine, direct communication is impossible to follow

### Includes
* You may include whatever you like as long as it is necessary and relatively optimal. For example you would __not__ use `std::sort` as it is very suboptimal

### Naming
* `verbose_and_explicit` always over implicit. `scnmngr` is illegible, whereas `scene_manager` is good code

### Code structures
* Loops and branches are not the enemy, do not be afraid to use them when necessary
* { goes on a new line
* If you need to put a condition on multiple lines it can be condensed
* Used range-based iteration over numerical iteration where possible
* Inline if statements are only to be used for simple conditions
* Tabs > spaces

### Comments
* Every function needs to have two comments in the .cpp: 
    1. An overview of its purpose (one line)
    2. What it returns
```
// This function sorts a vector
// It has no return, but it modifies the vector inplace
void sort(std::vector<int>& demovec)
```
* Code should be self-commenting. Still comment.
* TODO is for minor things
* NOTE is for developers
* FIXME is terrible practice for a non-time critical task

### Advice
* Don't work on something you don't feel comfortable breaking
* Use neovim, it will change your life

### Build environment
* SDL2 and G++ are so finnicky this only works with a very specific cmakelists and mingw g++ in the linux mode on unix makefiles. Good luck.
