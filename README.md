# Tutor_cpp



==============================================================
|                   Highway Tutor Simulator                  |
==============================================================

--------------------------------------------------------------
|                        Introduction                        |
--------------------------------------------------------------


How to set up the system to compile the project with CMake:

1 - open the terminal in the project root
2 - run the command: "cmake -S . -B build"
3 - run the command: "cmake --build build"

Now there will be 2 executables called "simulator" and 
"tutor" in the build folder.

"simulator" 
This executable generates Data/Runs.txt and Data/Passages.txt. 

"tutor"
Shows the infractions and statistics of the simulated highway.

To change the highway.txt file you need to enter in Data\ and 
and change the "Highway.txt" file, or add a new file in the
same directory and change the "Highway.txt" with the name of 
the new file in simulator_main.cpp at line 14.

--------------------------------------------------------------
|                       Documentation                        |
--------------------------------------------------------------

After we wrote the code and comments, we adapted the basic 
comments into tagged comments so that we could build HTML 
documentation. This is more readable than comments in
source code and also make the project look more professional.

To open the documentation you just need to go to docs/html/ 
and open the index.html file.

We used Doxygen version 1.16.0 to generate the documentation.

--------------------------------------------------------------
|                      Responsibilities                      |
--------------------------------------------------------------


Files listed by the author:

Semenzato Giulio

 - src/Simulator.cpp
 - src/simulator_main.cpp
 - include/Simulator.h
 - docs/mainpage.md
 - README.txt
 - Doxyfile


Sacchetto Giulio

 - src/Highway.cpp
 - include/Highway.h
 - include/Car.h
 - CMakeLists.txt


Fraccaro Jacopo

 - src/Tutor.cpp
 - src/Violation.cpp
 - src/Gate.cpp
 - src/tutor_main.cpp
 - include/Tutor.h
 - include/Violation.h
 - include/Gate.h
