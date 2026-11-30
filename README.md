# CS-19300-project
A command line program written in C for keeping track of the books you own and read.

## The Problem

Keeping track of a book collection in your head or in a notes file gets messy. The goal of this project is a small program that runs in the terminal and lets you:

- add books (title, author, year)
- mark each one as unread, reading, or finished
- give a rating from 1 to 5 and write a short review
- search by title or author
- save everything to a file so it's still there next time

It was also a way to practice structs, pointers, linked lists, and file I/O in C.

## How It Works

The program shows a menu and keeps asking for a choice until you quit. Your books are stored in memory as a linked list, where each book has a pointer to the next one. When you save, the list is written to a text file called `library.dat`. When the program starts, it loads that file back in.

The code is split into three parts:

- `main.c` shows the menu and reads what you type
- `library.c` has the linked list code (add, remove, search, status, rating, stats)
- `storage.c` saves and loads the file

The `Book` struct and the other types are in the `include/` folder.

## Tech Stack

- Language: C (C11)
- Libraries: just the C standard library (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`)
- Tools: gcc, make, git and GitHub
- Data storage: a plain text file, `library.dat`

## Setup

You need `gcc` and `make`. To check, run:

```
gcc --version
make --version
```

If one is missing:

- Ubuntu, WSL, or Codespaces: `sudo apt update && sudo apt install build-essential`
- Mac: `xcode-select --install`

Then clone the repo and run it:

```
git clone https://github.com/<your-username>/CS-19300-project.git
cd CS-19300-project
make test
make
./booklib
```

`make test` runs the tests and should end with `All tests passed.` Running `make clean` deletes the compiled files and `library.dat`.

At the menu, type a number and press Enter:

```
1) Add book              6) Rate / review a book
2) Show all books        7) Save
3) Remove book           8) Load
4) Search                9) Reading statistics
5) Set reading status    0) Quit
```

Reading status is 0 for unread, 1 for reading, and 2 for finished.

### Example

This is a short run. After each prompt, whatever comes after the `:` or `>` is what I typed. The menu prints before every `>` but I only left it out here to save space.

```
> 1
Title: Dune
Author: Frank Herbert
Year (0-9999): 1965
Added "Dune" (id 1).
> 1
Title: The Hobbit
Author: J.R.R. Tolkien
Year (0-9999): 1937
Added "The Hobbit" (id 2).
> 5
Book ID: 1
Status (0=Unread, 1=Reading, 2=Finished): 2
Status updated.
> 6
Book ID: 1
Rating (1-5): 5
Review (optional): Loved it.
Saved your rating.
> 2
ID   Title                          Author               Year  Status    Rate
---- ------------------------------ -------------------- ----- --------- -----
1    Dune                           Frank Herbert        1965  Finished  5/5
       review: Loved it.
2    The Hobbit                     J.R.R. Tolkien       1937  Unread    -
(2 books)
> 9

--- Reading statistics ---
Total books : 2
Unread      : 1
Reading     : 0
Finished    : 1 (50%)
Rated       : 1, average 5.00/5
Top rated   : "Dune" by Frank Herbert (5/5)
> 7
Saved to library.dat.
> 0
Goodbye!
```

If you run `./booklib` again it says `Loaded 2 book(s) from library.dat.` and the books are still there.

## Roadmap

All planned milestones are finished.

- [x] Project structure and book struct
- [x] Add books
- [x] Display the collection
- [x] Remove books
- [x] Search by title or author
- [x] Reading status
- [x] Ratings and reviews
- [x] Save and load files
- [x] Reading statistics
- [x] Tests (`make test`)
- [x] README and demo video

Ideas for later (not part of this project):

- Sort the list by title, author, or year
- Edit a book that's already added
- Filter by status or rating
- Track the date a book was finished

## Demo

Video walkthrough:
