#!/bin/bash
# Create main folders
mkdir src include data build

# Create files inside src/
touch src/main.cpp
touch src/inventory.cpp
touch src/billing.cpp
touch src/utils.cpp

# Create files inside include/
touch include/product.h
touch include/inventory.h
touch include/billing.h
touch include/utils.h

# Data & config files
touch data/inventory.txt
touch CMakeLists.txt
touch .gitignore
touch README.md