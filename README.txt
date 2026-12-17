testing the lbph algorithm

files
  test.c      loads the photos and tests the algorithm
  att_faces/  orl face database, 40 people x 10 photos (92x112 grayscale)
              credit: at&t laboratories cambridge

run (in the same folder as lbph.c)
  gcc -O2 -o test test.c lbph.c -lm
  ./test att_faces

tests
  split test: train on photos 1-5 of each person, test on 6-10
  cross validation: 10 rounds, each round tests a different photo of
  every person and trains on the other 9
  settings: radius 1, 8x8 grid

results
  split test        187/200 = 93.5%
  cross validation  396/400 = 99.0%
  random guessing   2.5%
