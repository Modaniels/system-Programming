#!/bin/bash

# ICS 2305 - Systems Programming
# Name: Daniel Okinda
# Reg No: SCT211-0272/2024
#
# Question 2:
# Write a shell script that converts all .bmp files in a given
# directory into .png files. The user should be prompted to enter
# the file path. The output should give us the number of images converted.
#
# This script uses the 'convert' command from ImageMagick to do
# the actual image conversion. It loops through every .bmp file
# in the directory the user provides and converts each one to .png.

# prompt user for the directory path
echo "BMP to PNG Converter"
echo "--------------------"
read -p "Enter the directory path: " dirpath

# check if the user actually entered something
if [ -z "$dirpath" ]; then
    echo "Error: No path entered."
    exit 1
fi

# check if the path exists and is a directory
if [ ! -d "$dirpath" ]; then
    echo "Error: '$dirpath' is not a valid directory."
    exit 1
fi

# counter to track how many files we convert
count=0

# loop through all .bmp files in the given directory
for bmpfile in "$dirpath"/*.bmp; do

    # if no .bmp files exist, the glob pattern returns the literal string
    # "*.bmp" so we check if the file actually exists
    if [ ! -f "$bmpfile" ]; then
        echo "No .bmp files found in '$dirpath'."
        exit 0
    fi

    # get the filename without the .bmp extension
    # basename strips the directory path, and we remove .bmp from the end
    filename=$(basename "$bmpfile" .bmp)

    # build the output path: same directory, same name, but .png extension
    pngfile="$dirpath/$filename.png"

    # convert the bmp file to png using ImageMagick's convert command
    convert "$bmpfile" "$pngfile"

    # check if the conversion was successful
    if [ $? -eq 0 ]; then
        echo "Converted: $bmpfile -> $pngfile"
        count=$((count + 1))
    else
        echo "Failed to convert: $bmpfile"
    fi

done

# print the total number of images converted
echo "--------------------"
echo "Total images converted: $count"
