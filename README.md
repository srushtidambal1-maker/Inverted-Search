# Inverted Search

A command-line **Inverted Search** engine built using **Data Structures** (Hash Tables and Linked Lists) to index words across multiple text files for fast keyword lookup and frequency tracking.

## Features
- **Create Database:** Parses and validates input `.txt` files to build an inverted index mapping each unique word to the files it appears in along with occurrence counts.
- **Display Database:** Prints all indexed words, file counts, file names, and word frequencies in a structured tabular format.
- **Search Word:** Performs fast lookup using hash indexing to display which files contain a target word and how many times it occurs.
- **Save Database:** Exports the indexed data into a backup file for persistent storage.
- **Update Database:** Reloads and updates the index from a previously saved backup file without duplicating existing records.

## Data Structures Used
- **Hash Table (27 buckets):** Indexes words by their starting character (`a–z` and non-alphabetic characters).
- **Main Node Linked List:** Stores each unique word, the number of files containing it, and pointers to sub-nodes.
- **Sub Node Linked List:** Stores each file name and the occurrence count of the word in that file.

## Build & Run
Compile using `gcc` on Linux/WSL:

```bash
gcc *.c -o inverted_search
./inverted_search file1.txt file2.txt
