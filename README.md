# Steganography Project

## Description
This project is a C project that implements **steganography**: hiding text data inside BMP image files and retrieving it.  
It supports **encoding** a secret text file into an image and **decoding** it back.

## Features
- Encode secret messages into BMP images.
- Decode hidden messages from BMP images.
- Command-line interface for easy usage.
- Supports error handling for invalid inputs.

## Usage

### Encoding
```bash
./a.out -e <input.bmp> <secret.txt> <stego.bmp>
