# Football Club Manager

*[Shqip](README.sq.md)*

A console program in C++ for a small football club. You add players, matches and a coach, and it works out the season summary. The data is saved to text files, so it's still there the next time you open it.

I made it for my Object-Oriented Programming course at South East European University, April to June 2026. In December 2026 I went back and fixed the problems listed below.

The menu and the code comments are in Albanian.

## What it does

- Adds players with age, number, position, goals, assists and matches played
- Adds match results
- Sets the club's coach
- Shows total goals and assists, and the wins, draws and losses

## How it's built

| Class | What it's for |
| --- | --- |
| `Personi` | Abstract base class with a name and an age |
| `Lojtari`, `Trajneri` | Player and coach, both inherit from `Personi` and override `printo()` |
| `Statistika` | Goals, assists and matches, kept inside each player |
| `Ndeshja` | One match, printed with an overloaded `<<` |
| `Klubi` | Holds everything in vectors, and saves and loads the files |

## Run it

You need a compiler with C++11 or newer.

```
g++ -std=c++11 main.cpp Klubi.cpp -o klubi
```

Then start `klubi.exe` on Windows, or `./klubi` on Linux and macOS.

## What I fixed later

- **Full names broke it.** The first version read names with `cin >>`, which stops at a space. Typing "Arta Krasniqi" sent the menu into an endless loop and filled the file with junk. It now reads the whole line.
- **Letters instead of numbers** caused the same loop. Now it asks again.
- **The files used spaces between values**, so a name with a space couldn't be read back. They use `;` now.
- **The coach was fixed in the code.** Now you can change it from the menu, and it gets saved.

## What's missing

You can't edit or delete a player yet, and it only handles one club.
