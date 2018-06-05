#!/bin/sh

#generate normal animation
animation_writer `ls *.png | xargs` -o ../$1-on.png
cp 0001.png ../$1-off.png

#generate small animation
for x in *.png
do
  convert -adaptive-resize 75% $x $x
done
animation_writer `ls *.png | xargs` -o ../$1-on-s.png
cp 0001.png ../$1-off-s.png

#generate xsmall animation
for x in *.png
do
  convert -adaptive-resize 75% $x $x
done
animation_writer `ls *.png | xargs` -o ../$1-on-xs.png
cp 0001.png ../$1-off-xs.png

