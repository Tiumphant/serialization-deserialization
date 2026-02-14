# Data Serialization / Deserialization Module — lora_hal

## Folder Structure

lora_hal/
include/serialization/Serializer.h
src/serialization/Serializer.cpp
tests/test_serializer.cpp
CMakeLists.txt

## Task Objective

Implement a reusable C++ serialization and deserialization module for LoRa HAL that converts structured data into byte streams and reconstructs it back safely.

This is required for packet framing, storage, and network transmission.

## What Is Serialization

Serialization converts structured data (int, string, byte array) into raw byte format.

Example:
uint32 → 4 bytes
string → length + bytes

## What Is Deserialization

Deserialization converts byte stream back into original data type while validating size and format.

## Architecture

Application Layer
↓
LoRa HAL Logic
↓
Serializer Module
↓
Byte Buffer
↓
Radio / Storage

Serializer is stateless and reusable.

## Design Rules

Big-endian encoding used
Length prefix for variable data
Strict size validation
Exception based error handling
Reusable static functions

## Supported Types

Uint32
String (length + data)
Byte vector (length + data)

## Build Steps (WSL Ubuntu)

mkdir build
cd build
cmake ..
make
./test_serializer

## Google Test Coverage

Valid serialization/deserialization
Boundary size checks
Invalid buffer handling
Length mismatch detection

## Expected Bugs and Fixes

Invalid buffer size
Cause: input vector too small
Fix: check size before decode

Length mismatch
Cause: corrupted packet
Fix: validate length prefix vs actual size

Endian confusion
Cause: wrong byte order
Fix: enforce big-endian consistently

Overflow errors
Cause: shifting signed values
Fix: use uint32_t types only

Test link error “undefined reference to main”
Cause: gtest_main not linked
Fix: link gtest_main in CMake

## Why This Module Matters

LoRaWAN frames are binary encoded.
Keys, counters, MAC payloads must be serialized correctly.
Prevents packet corruption and decoding errors.

## Result

Deterministic encoding
Safe decoding
Fully unit tested
Reusable across LoRa modules
