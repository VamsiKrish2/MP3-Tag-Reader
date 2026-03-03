🎵 MP3 Tag Reader – C Project
📌 Overview

MP3 Tag Reader is a C-based application that extracts and displays metadata from MP3 files. The program reads ID3 tags such as Title, Artist, Album, Year, Genre, and Comments from the MP3 file header.

This project demonstrates binary file handling, file parsing, and system-level programming concepts in C.

🎯 Project Objective

Read metadata from MP3 files

Understand ID3 tag structure (ID3v1 / ID3v2)

Implement binary file operations

Practice string manipulation and structures in C

✨ Features

✅ Reads MP3 metadata

✅ Displays Title, Artist, Album

✅ Shows Year and Genre

✅ Extracts Comment section

✅ Validates MP3 file format

✅ Error handling for invalid inputs

🧠 Concepts Used

File Handling (fopen, fread, fseek)

Binary File Processing

Structures in C

Command Line Arguments

String Operations

Memory Management

🗂️ Project Structure
MP3_Tag_Reader/
│
├── main.c              # Entry point
├── tag_reader.c        # Metadata extraction logic
├── tag_reader.h        # Header file
├── Makefile
└── README.md
⚙️ Technologies Used

Language: C

Platform: Linux / Ubuntu

Compiler: GCC

🚀 Compilation & Execution
🔹 Compile
gcc main.c tag_reader.c -o mp3reader

OR (if Makefile is provided):

make
🔹 Run
./mp3reader sample.mp3
💻 Sample Output
MP3 Tag Information
-------------------
Title   : Believer
Artist  : Imagine Dragons
Album   : Evolve
Year    : 2017
Genre   : Rock
Comment : Demo file
🔄 How It Works

Open MP3 file in binary mode

Check for ID3 header

Read metadata frames

Extract frame size and content

Display tag information

📘 Learning Outcomes

Practical understanding of binary file formats

Knowledge of MP3 ID3 metadata structure

Improved file parsing skills

Real-world system programming experience

🔮 Future Enhancements

Edit existing MP3 tags

Add new metadata fields

Batch file processing

GUI version

Support for multiple audio formats

👨‍💻 Author

Vamshi Krishna
ECE Student | Linux & System Programming | Embedded Systems Enthusiast
