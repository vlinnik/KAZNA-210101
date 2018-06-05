#!/bin/sh

#generate normal animation
animation_writer `ls *.png | xargs` -o ../$1-open.png
animation_writer `ls -r *.png | xargs` -o ../$1-close.png

#generate small animation
for x in *.png
do
  convert -adaptive-resize 75% $x $x
done
animation_writer `ls *.png | xargs` -o ../$1-open-s.png
animation_writer `ls -r *.png | xargs` -o ../$1-close-s.png

#generate xsmall animation
for x in *.png
do
  convert -adaptive-resize 75% $x $x
done
animation_writer `ls *.png | xargs` -o ../$1-open-xs.png
animation_writer `ls -r *.png | xargs` -o ../$1-close-xs.png
