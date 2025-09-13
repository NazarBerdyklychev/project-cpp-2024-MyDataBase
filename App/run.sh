#!/bin/bash 

sudo apt install cmake g++ libncurses5-dev

mkdir build
cd build

cmake ..
make

sudo mv MyDataBase /usr/local/bin

cd ..
rm -rf build