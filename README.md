# Embedded Sensor Data Parser (C)

## 📌 Overview
This project demonstrates a lightweight embedded-style data parser written in C.  
It parses framed ASCII sensor packets, validates input, extracts key–value pairs, and stores data in structured form.

## 🧾 Sample Input
*/_$Temp:45;Hum:76;Sal:68;Depth:1800#_/*

## ⚙️ Features
- Frame validation using start($)/end markers(#)
- Safe buffer-based input handling
- Field and key–value parsing
- Structured data storage using `struct`
- Graceful error handling for malformed fields
- Embedded-friendly design (no dynamic memory)

## 🧠 Concepts Covered
- C buffers and memory safety
- Structs, enums, pointers
- Function prototypes & compilation order
- Error handling strategies
- Embedded parsing patterns

## 🛠️ Build & Run

gcc Data_Parser.c -o Data_Parser
./Data_Parser

## 🎯 Learning Outcome
This project was built as part of an embedded systems learning journey, focusing on real-world firmware-style parsing logic rather than library-heavy solutions.

## 📈 Future Improvements
- Float value support
- UART stream-based parsing
- Enum-based error reporting
- Unit tests
