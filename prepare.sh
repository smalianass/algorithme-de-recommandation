#!/bin/sh
for file in *.sujet; do
    if [ -f "$file" ]; then
        new_name="${file%.sujet}"
        mv "$file" "$new_name"
        echo "Renamed $file to $new_name"
    fi
done
