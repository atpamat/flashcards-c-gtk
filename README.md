Flashcards
==========
This program aids learning process through use of digital flashcards.
It allows grouping them in thematic categories. User is provided with
feedback on how much knowledge he's retained on specific flashcards.

Building from Source
--------------------
### Dependencies
+ GTK3+
+ sqlite3

### Steps
1. Install necessary dependencies
1. run `$ make`
1. `flashcards` will install to `bin/` directory

Documentation
-------------
Documentation for each of modules can be found in it's corresponding
header file.

Usage
-----
Upon opening application user is first presented with Group List view
### Group List view
+ `+` button creates new theme gorup
+ `X` button closes application and saves the data
+ opening theme group switches to Group View
### Group view
+ `X` returns to Group List view
+ `+` button creates new flashcard
+ `Take Quiz` switches to Quiz view
+ `Import` presents dialog for choosing file from which flashcards will
    be imported to group (import file format will be explained further)
+ changes applied to flashcards must be confirmed by pressing `Save Changes`
### Quiz view
+ presents user 5 flashcards
### Format of import file
+ first line contains number of flashcards in file (0-10).
    Each flashcard is represented as follows (in separate lines)
+ n - number of lines for obverse side of flashcard (0-10)
+ m - number of lines for reverse side of flashcard (0-10)
+ n lines of text
+ m lines of text
### Notes
This application is prone to SQL injections
